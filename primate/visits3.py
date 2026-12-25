"""Model-conditional estimates of bonus-relevant turns, given final cards."""
import io
import subprocess
import sys
import numpy as np


def main():
    grid = np.loadtxt(sys.stdin, ndmin=2)
    if grid.shape != (2, 7):
        raise SystemExit("Supply two seven-parameter rows on stdin")
    params = io.StringIO()
    np.savetxt(params, grid.repeat(8, axis=0), fmt="%g")
    raw = subprocess.check_output(["./visits3", sys.argv[1]], input=params.getvalue().encode())
    data = np.loadtxt(io.BytesIO(raw))[:, 1:]
    for row, p in zip(grid, np.split(data, 2)):
        counts = np.log(p[1:7:2] / p[2:7:2]) / .02
        print(row, "expected turns per regime", counts.sum(1),
              "expected games ever below par while live", (1 - p[7]/p[0]).sum())


if __name__ == "__main__":
    main()
