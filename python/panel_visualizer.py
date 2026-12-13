import numpy as np
import matplotlib.pyplot as plt


def plot_temperature(
    temperatures,
    Lx,
    Ly,
    T_max,
    x_max,
    y_max,
    title="Solar Panel Temperature",
    save_path="output/temperature_distribution.png"
):
    """
    Plot the 2D temperature distribution of the solar panel.

    Parameters
    ----------
    temperatures : numpy.ndarray
        Temperature matrix with shape (ny, nx).

    Lx, Ly : float
        Physical dimensions of the panel [m].

    T_max : float
        Maximum temperature [K].

    x_max, y_max : float
        Coordinates of the maximum temperature [m].

    title : str
        Plot title.

    save_path : str or None
        Optional path to save the figure.
    """

    # --------------------------------------------------
    # Validate input
    # --------------------------------------------------

    temperatures = np.asarray(temperatures, dtype=float)

    if temperatures.ndim != 2:
        raise ValueError("Temperature data must be a 2D array.")

    if not np.all(np.isfinite(temperatures)):
        raise ValueError("Temperature matrix contains non-finite values.")

    if Lx <= 0 or Ly <= 0:
        raise ValueError("Panel dimensions must be positive.")

    if not all(np.isfinite(v) for v in (T_max, x_max, y_max)):
        raise ValueError("Maximum temperature information must be finite.")

    if not (0 <= x_max <= Lx and 0 <= y_max <= Ly):
        raise ValueError("Maximum temperature coordinates are outside the panel.")

    ny, nx = temperatures.shape

    if nx < 2 or ny < 2:
        raise ValueError("Grid must contain at least 2 points per dimension.")

    # --------------------------------------------------
    # Grid coordinates
    # --------------------------------------------------

    x = np.linspace(0.0, Lx, nx)
    y = np.linspace(0.0, Ly, ny)

    X, Y = np.meshgrid(x, y)

    # --------------------------------------------------
    # Temperature plot
    # --------------------------------------------------

    fig, ax = plt.subplots(figsize=(10, 6))

    mesh = ax.pcolormesh(
        X,
        Y,
        temperatures,
        shading="auto",
        cmap="Spectral_r"
    )

    # Colorbar
    colorbar = fig.colorbar(mesh, ax=ax)

    colorbar.set_label("Temperature [K]")

    # Axes
    ax.set_xlabel("x [m]")
    ax.set_ylabel("y [m]")

    ax.set_title(title)

    ax.set_aspect("equal")

    # --------------------------------------------------
    # Additional information
    # --------------------------------------------------

    ax.plot(
        x_max,
        y_max,
        marker="o",
        color="cyan",
        markersize=7,
        label=f"Maximum: {T_max:.3f} K"
    )

    ax.legend(loc="upper right")

    # --------------------------------------------------
    # Save or display
    # --------------------------------------------------

    fig.tight_layout()

    if save_path is not None:
        fig.savefig(save_path, dpi=300, bbox_inches="tight")
        print(f"Temperature plot saved to: {save_path}")

    plt.show()

    return fig, ax
