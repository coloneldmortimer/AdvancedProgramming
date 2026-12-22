import argparse
import sys
from pathlib import Path

# --------------------------------------------------
# Project paths
# --------------------------------------------------

PROJECT_DIR = Path(__file__).resolve().parent.parent
BUILD_DIR = PROJECT_DIR / "build"

sys.path.insert(0, str(BUILD_DIR))

# --------------------------------------------------
# Import C++ binding and Python modules
# --------------------------------------------------

try:
    import solar_panel_py
except ImportError as error:
    raise ImportError(
        "Cannot import solar_panel_py. "
        "Make sure the C++ Python module has been built "
        "and is available in the build directory."
    ) from error

from compare_solutions import compare_solutions
from panel_visualizer import plot_temperature


# --------------------------------------------------
# Command-line arguments
# --------------------------------------------------

def parse_arguments():

    parser = argparse.ArgumentParser(
        description="Solar Panel Thermal Model"
    )

    parser.add_argument(
        "--nx",
        type=int,
        default=33,
        help="Number of grid points along x"
    )

    parser.add_argument(
        "--ny",
        type=int,
        default=21,
        help="Number of grid points along y"
    )

    parser.add_argument(
        "--source",
        choices=["uniform", "hotspot", "manufactured"],
        default="manufactured",
        help="Heat source model"
    )

    parser.add_argument(
        "--tolerance",
        type=float,
        default=1e-10,
        help="Solver convergence tolerance"
    )

    parser.add_argument(
        "--max-iterations",
        type=int,
        default=100000,
        help="Maximum number of solver iterations"
    )

    parser.add_argument(
        "--solver",
        choices=["jacobi", "eigen"],
        default="eigen",
        help="C++ solver to use"
    )

    parser.add_argument(
        "--compare",
        action="store_true",
        help="Compare the C++ solution with SciPy"
    )

    parser.add_argument(
        "--plot",
        action="store_true",
        help="Display the temperature distribution"
    )

    parser.add_argument(
        "--benchmark",
        action="store_true",
        help="Display solver execution times"
    )

    return parser.parse_args()


# --------------------------------------------------
# Main simulation
# --------------------------------------------------

def main():

    args = parse_arguments()

    print("==========================================")
    print("          SOLAR PANEL THERMAL MODEL")
    print("==========================================")

    print(f"Grid: {args.nx} x {args.ny}")
    print(f"Heat source: {args.source}")
    print(f"Solver: {args.solver}")
    if(args.solver == "jacobi"):
        print(f"Tolerance: {args.tolerance}")
        print(f"Maximum iterations: {args.max_iterations}")

    # ----------------------------------------------
    # 1. Solve using C++
    # ----------------------------------------------

    print("\nRunning C++ solver...")

    temperatures, relative_residual, config = solar_panel_py.solve(
        source=args.source,
        nx=args.nx,
        ny=args.ny,
        tolerance=args.tolerance,
        max_iterations=args.max_iterations,
        solver=args.solver
    )

    print("C++ simulation completed.")

    print(f"Relative residual: {relative_residual:.6e}")

    # ----------------------------------------------
    # 2. Compare with SciPy
    # ----------------------------------------------

    if args.compare:

        print("\nComparing C++ and SciPy solutions...")

        comparison_results = compare_solutions(
            source=args.source,
            nx=args.nx,
            ny=args.ny,
            tolerance=args.tolerance,
            max_iterations=args.max_iterations,
            T_cpp=temperatures,
            residual_cpp=relative_residual,
            config=config
        )

        print("\nComparison completed.")

    # ----------------------------------------------
    # 3. Visualize temperature distribution
    # ----------------------------------------------

    if args.plot:

        print("\nGenerating temperature plot...")

        plot_temperature(
            temperatures=temperatures,
            Lx=config["Lx"],
            Ly=config["Ly"],
            T_max=config["T_max"],
            x_max=config["x_max"],
            y_max=config["y_max"],
            title=f"Solar Panel Temperature - {args.source}",
            save_path="output/temperature_distribution.png"
        )

    # ----------------------------------------------
    # 4. Visualize solver benchmark
    # ----------------------------------------------

    if args.benchmark:

        cpp_time = config["solver_time_ms"]
        scipy_total_time = comparison_results["scipy_total_time_ms"]

        print("\n==========================================")
        print("             SOLVER BENCHMARK")
        print("==========================================")

        print("\nSolvers performances:")
        print("-" * 58)
        print(f"{'Solver':<38} {'Time':>18}")
        print("-" * 58)

        print(
            f"{'C++ ' + args.solver:<36} "
            f"{cpp_time:>18.0f} ms"
        )
        
        print(
            f"{'SciPy':<36} "
            f"{scipy_total_time:18.0f} ms"
        )

        print("-" * 58)

    print("\nSimulation finished successfully.")


# --------------------------------------------------
# Entry point
# --------------------------------------------------

if __name__ == "__main__":
    main()
