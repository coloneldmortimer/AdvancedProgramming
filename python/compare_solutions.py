import numpy as np
from scipy.sparse import lil_matrix
from scipy.sparse.linalg import spsolve
import time

import solar_panel_py


def compare_solutions(
    source,
    nx,
    ny,
    tolerance,
    max_iterations,
    T_cpp,
    residual_cpp,
    config
):
    """
    Compare the C++ solution with the SciPy sparse solution.

    Parameters
    ----------
    source : str
        Heat source model: uniform, hotspot or manufactured.

    nx, ny : int
        Number of grid points along x and y.

    tolerance : float
        Solver tolerance used by the C++ solver.

    max_iterations : int
        Maximum number of iterations used by the C++ solver.

    T_cpp : numpy.ndarray
        Temperature matrix returned by the C++ binding.

    residual_cpp : float
        Relative residual returned by the C++ solver.

    config : dict
        Physical parameters returned by the C++ binding.
    """

    # --------------------------------------------------
    # Physical parameters
    # --------------------------------------------------

    Lx = config["Lx"]
    Ly = config["Ly"]
    K = config["K"]
    H = config["H"]
    T_amb = config["T_amb"]

    # --------------------------------------------------
    # Validate inputs
    # --------------------------------------------------

    if source not in ("uniform", "hotspot", "manufactured"):
        raise ValueError(f"Unknown heat source: {source}")

    if nx < 3 or ny < 3:
        raise ValueError("Grid dimensions must be at least 3.")

    if T_cpp.shape != (ny, nx):
        raise ValueError(
            f"Unexpected C++ temperature shape: {T_cpp.shape}. "
            f"Expected {(ny, nx)}."
        )

    if not np.all(np.isfinite(T_cpp)):
        raise ValueError("C++ solution contains non-finite values.")

    # --------------------------------------------------
    # Grid and matrix coefficients
    # --------------------------------------------------

    dx = Lx / (nx - 1)
    dy = Ly / (ny - 1)

    ax = K / dx**2
    ay = K / dy**2

    diagonal = 2.0 * (ax + ay) + H

    nix = nx - 2
    niy = ny - 2
    N = nix * niy

    # --------------------------------------------------
    # Heat source models
    # --------------------------------------------------

    def create_heat_source(source_type):

        if source_type == "uniform":
            return solar_panel_py.UniformSource(600.0)

        elif source_type == "hotspot":
            return solar_panel_py.HotSpotSource()

        elif source_type == "manufactured":
            return solar_panel_py.ManufacturedSource()

        else:
            raise ValueError(f"Unknown source: {source_type}")


    # --------------------------------------------------
    # Interior index mapping
    # --------------------------------------------------

    def index(i, j):
        return (j - 1) * nix + (i - 1)

    # --------------------------------------------------
    # C++ solution: extract interior temperatures
    # --------------------------------------------------

    t_cpp = T_cpp[1:-1, 1:-1].ravel()

    # --------------------------------------------------
    # Assemble the discrete system with SciPy
    # --------------------------------------------------

    assembly_start = time.perf_counter()

    thermal_problem = solar_panel_py.ThermalProblem()
    cpp_source = create_heat_source(source)

    A = lil_matrix((N, N), dtype=float)
    b = np.zeros(N)

    # Build the sparse matrix
    for j in range(1, ny - 1):
        for i in range(1, nx - 1):

            row = index(i, j)

            x = i * dx
            y = j * dy

            q = cpp_source.value(x, y, thermal_problem)

            A[row, row] = diagonal
            b[row] = q + H * T_amb

            # Left neighbour
            if i > 1:
                A[row, index(i - 1, j)] = -ax
            else:
                b[row] += ax * T_amb

            # Right neighbour
            if i < nx - 2:
                A[row, index(i + 1, j)] = -ax
            else:
                b[row] += ax * T_amb

            # Bottom neighbour
            if j > 1:
                A[row, index(i, j - 1)] = -ay
            else:
                b[row] += ay * T_amb

            # Top neighbour
            if j < ny - 2:
                A[row, index(i, j + 1)] = -ay
            else:
                b[row] += ay * T_amb

    # Convert A to csr used by spsolve()
    A = A.tocsr()

    assembly_end = time.perf_counter()

    scipy_assembly_time_ms = (
        assembly_end - assembly_start
    ) * 1000

    # --------------------------------------------------
    # SciPy solution
    # --------------------------------------------------

    solver_start = time.perf_counter()

    t_scipy = spsolve(A, b)

    solver_end = time.perf_counter()

    scipy_solver_time_ms = (
        solver_end - solver_start
    ) * 1000

    scipy_total_time_ms = (
        scipy_assembly_time_ms + scipy_solver_time_ms
    )

    if not np.all(np.isfinite(t_scipy)):
        raise RuntimeError("SciPy solver returned non-finite values.")

    # --------------------------------------------------
    # Comparison metrics
    # --------------------------------------------------

    difference = t_cpp - t_scipy

    norm_scipy = np.linalg.norm(t_scipy, 2)
    norm_b = np.linalg.norm(b, 2)

    relative_solution_difference = (
        np.linalg.norm(difference, 2) / norm_scipy
        if norm_scipy != 0.0
        else np.linalg.norm(difference, 2)
    )

    maximum_absolute_difference = np.max(np.abs(difference))

    scipy_residual_norm = np.linalg.norm(A @ t_scipy - b, 2)

    relative_residual_scipy = (
        scipy_residual_norm / norm_b
        if norm_b != 0.0
        else scipy_residual_norm
    )

    # --------------------------------------------------
    # Results
    # --------------------------------------------------

    results = {
        "grid_size": (nx, ny),
        "interior_unknowns": N,
        "matrix_nonzeros": A.nnz,
        "relative_solution_difference": relative_solution_difference,
        "maximum_absolute_difference": maximum_absolute_difference,
        "cpp_relative_residual": residual_cpp,
        "scipy_relative_residual": relative_residual_scipy,
        "tolerance": tolerance,
        "max_iterations": max_iterations,
        "scipy_assembly_time_ms": scipy_assembly_time_ms,
        "scipy_solver_time_ms": scipy_solver_time_ms,
        "scipy_total_time_ms": scipy_total_time_ms,
    }

    print("\n==========================================")
    print("       C++ / SciPy solution comparison")
    print("==========================================")

    print(f"Source: {source}")
    print(f"Grid size: {nx} x {ny}")
    print(f"Interior unknowns: {N}")
    print(f"Matrix nonzeros: {A.nnz}")

    print("\nComparison metrics:")
    print("-" * 58)
    print(f"{'Metric':<38} {'Value':>18}")
    print("-" * 58)

    print(
        f"{'Relative solution difference (drel)':<38} "
        f"{relative_solution_difference:>18.10e}"
    )

    print(
        f"{'Maximum absolute difference [K]':<38} "
        f"{maximum_absolute_difference:>18.10e}"
    )

    print(
        f"{'C++ relative residual':<38} "
        f"{residual_cpp:>18.10e}"
    )

    print(
        f"{'SciPy relative residual':<38} "
        f"{relative_residual_scipy:>18.10e}"
    )

    print("-" * 58)

    # --------------------------------------------------
    # Investigate discrepancies
    # --------------------------------------------------

    threshold = 1e-8

    if relative_solution_difference > threshold:

        print("\nWARNING: drel exceeds the threshold 1e-8.")

        print("Possible causes to investigate:")
        print("- Different boundary conditions")
        print("- Different source term")
        print("- Different matrix coefficients")
        print("- Different ordering of unknowns")
        print("- Different residual definitions")

    else:
        print("\nComparison successful: drel <= 1e-8.")

    return results
