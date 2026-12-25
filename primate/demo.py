"""Reproducible simulation, grid ML and local information. No player data."""
import io
import subprocess
import sys
import tempfile
from pathlib import Path
import numpy as np


def run(cmd):
    out = subprocess.check_output(cmd, input=Path("grid.txt").read_bytes())
    return np.loadtxt(io.BytesIO(out)) if out else None


def precision(logp, grid):
    delta = (grid[1:11:2] - grid[2:11:2]).diagonal()
    score = (logp[1:11:2] - logp[2:11:2]) / delta[:, None]
    fisher = score @ score.T / score.shape[1]
    widths = np.array([50, 20, 3, .02, .15])
    return np.ceil(1.96**2 * np.linalg.inv(fisher).diagonal() / widths**2)


def main():
    grid = np.loadtxt("grid.txt")
    full = "--fish" in sys.argv
    n = 136 if full else 17
    with tempfile.TemporaryDirectory() as work:
        data = Path(work) / "sim.bin"
        cards = Path(work) / "cards.txt"
        run(["./prim", str(n), data, "123"])
        x = np.fromfile(data, np.uint8).reshape(16, n, 16)
        assert np.all((x[:, :, 15] >= 1) & (x[:, :, 15] <= 15))
        np.savetxt(cards, x[0, :, :15], fmt="%d")
        a = run(["./fish" if full else "./lik", cards])
        assert a.shape == (16, n + 1) and np.all(a[:, 1:] > 0)
        ll = np.log(a[:, 1:])
        assert np.allclose(ll.sum(1), a[:, 0])
        print("Simulated at", grid[0], "grid ML", grid[a[:, 0].argmax()])
        if full:
            print("Approximate games, final cards", precision(ll, grid))
        logs = run(["./track"])
        assert logs.shape == (16, 10000) and np.isfinite(logs).all()
        print("Approximate games, logged actions", precision(logs, grid))


if __name__ == "__main__":
    main()
