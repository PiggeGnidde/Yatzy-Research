"""Finite-menu identifiability check with known parameters. No personal data."""
import io
import itertools
from pathlib import Path
import subprocess
import tempfile
import numpy as np


def main():
    grid = np.array([[p, m, l, 110, 0, d, .5]
                     for p, m, l, d in itertools.product(
                         [200, 100], [100, 150], [50, 100], [.05, 0])])
    stream = io.StringIO()
    np.savetxt(stream, grid, fmt="%g")
    with tempfile.TemporaryDirectory() as work:
        data = Path(work) / "scores.bin"
        cards = Path(work) / "cards.txt"
        pars = stream.getvalue().encode()
        subprocess.run(["./prim3", "136", data, "231"], input=pars, check=True)
        x = np.fromfile(data, np.uint8).reshape(16, 136, 16)
        np.savetxt(cards, x[0, :, :15], fmt="%d")
        out = subprocess.check_output(["./recover3", cards], input=pars)
    ll = np.log(np.loadtxt(io.BytesIO(out))[:, 1:])
    assert np.isfinite(ll).all()
    print("True", grid[0], "ML on 136", grid[ll.sum(1).argmax()])
    print("eight disjoint groups", ll.reshape(16, 8, 17).sum(2).argmax(0))
    rng = np.random.default_rng(413)
    for n in (17, 68, 136):
        draws = rng.multinomial(n, np.ones(136)/136, size=10000)
        best = grid[(draws @ ll.T).argmax(1)]
        print(n, "match per coordinate", (best == grid[0]).mean(0),
              "joint", (best == grid[0]).all(1).mean())


if __name__ == "__main__":
    main()
