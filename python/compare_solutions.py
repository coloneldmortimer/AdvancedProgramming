import sys
from pathlib import Path

import numpy as np
from scipy.sparse import lil_matrix
from scipy.sparse.linalg import spsolve


# --------------------------------------------------
# Project configuration
# --------------------------------------------------

PROJECT_DIR = Path(__file__).resolve().parent.parent
BUILD_DIR = PROJECT_DIR / "build"

sys.path.insert(0, str(BUILD_DIR))

import solar_panel_py


# --------------------------------------------------
# Physical parameters and grid
# --------------------------------------------------

nx, ny = 33, 21

Lx = 1.6
Ly = 1.0
K = 0.45
H = 10.0
T_amb = 298.15

tolerance = 1e-10
max_iterations = 100000

dx = Lx / (nx - 1)
dy = Ly / (ny - 1)

ax = K / dx**2
ay = K / dy**2

diagonal = 2.0 * (ax + ay) + H

nix = nx - 2
niy = ny - 2
N = nix * niy


# --------------------------------------------------
# Manufactured source
# --------------------------------------------------

def manufactured_source(x, y):
    factor = K * (
        np.pi**2 / Lx**2 +
        np.pi**2 / Ly**2
    ) + H

    return (
        factor
        * 20.0
        * np.sin(np.pi * x / Lx)
        * np.sin(np.pi * y / Ly)
    )


# --------------------------------------------------
# Index mapping
# Same ordering used by the C++ grid:
# first x, then y
# --------------------------------------------------

def index(i, j):
    return (j - 1) * nix + (i - 1)


# --------------------------------------------------
# C++ solution
# --------------------------------------------------

T_cpp, residual_cpp = solar_panel_py.solve(
    source="manufactured",
    nx=nx,
    ny=ny,
    tolerance=tolerance,
    max_iterations=max_iterations
)

# Extract interior temperatures as a 1D vector
t_cpp = T_cpp[1:-1, 1:-1].ravel()


# --------------------------------------------------
# Assemble the discrete system with SciPy
# --------------------------------------------------

A = lil_matrix((N, N), dtype=float)
b = np.zeros(N)

for j in range(1, ny - 1):
    for i in range(1, nx - 1):

        row = index(i, j)

        x = i * dx
        y = j * dy

        q = manufactured_source(x, y)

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


A = A.tocsr()


# --------------------------------------------------
# SciPy solution
# --------------------------------------------------

t_scipy = spsolve(A, b)


# --------------------------------------------------
# Comparison metrics
# --------------------------------------------------

difference = t_cpp - t_scipy

relative_solution_difference = (
    np.linalg.norm(difference, 2)
    / np.linalg.norm(t_scipy, 2)
)

maximum_absolute_difference = np.max(np.abs(difference))

relative_residual_scipy = (
    np.linalg.norm(A @ t_scipy - b, 2)
    / np.linalg.norm(b, 2)
)


# --------------------------------------------------
# Results
# --------------------------------------------------

print("\n==========================================")
print("       C++ / SciPy solution comparison")
print("==========================================")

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
