import argparse
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "scripts"))
from visualiza_coloraciones import _read_instance


def disjoint(e, f):
    a, b = e
    c, d = f
    return len(set(e + f)) == 4 and ((a < c < b) == (a < d < b))


def verify(path, mode, expected=None):
    n, k, t, colorings = _read_instance(path)
    if expected is not None and k != expected:
        raise ValueError(f"Se esperaban {expected} colores; se encontraron {k}.")
    for idx, coloring in enumerate(colorings, 1):
        for e, c in coloring.items():
            neighbors = {d for f, d in coloring.items() if disjoint(e, f)}
            if not set(range(c)).issubset(neighbors):
                raise ValueError(f"Coloración {idx}: la arista {e} no tiene vecinos de todos los colores inferiores.")
            if mode == "grundy" and c in neighbors:
                raise ValueError(f"Coloración {idx}: la arista {e} tiene una vecina del mismo color.")
    return n, k, t


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("path")
    parser.add_argument("--mode", choices=["grundy", "pseudo"], required=True)
    parser.add_argument("--expected", type=int)
    args = parser.parse_args()
    try:
        n, k, t = verify(args.path, args.mode, args.expected)
    except (OSError, ValueError) as exc:
        parser.exit(1, f"Error: {exc}\n")
    print(f"OK: n={n}, k={k}, {t} coloraciones válidas ({args.mode}).")
