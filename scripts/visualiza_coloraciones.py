import argparse
import math
import os
from dataclasses import dataclass
from typing import Dict, Tuple, List

import numpy as np
import matplotlib.pyplot as plt
import matplotlib.colors as mcolors


@dataclass(frozen=True)
class Edge:
	u: int
	v: int


def _clean_lines(path: str) -> List[str]:
	with open(path, "r", encoding="utf-8-sig") as f:
		raw = f.readlines()
	lines = []
	for s in raw:
		s = s.strip()
		if not s:
			continue
		lines.append(s)
	return lines


def _build_color_map(k: int):
	if k < 0:
		raise ValueError("k debe ser >= 0")
	if k == 0:
		return lambda c: "gray"
	
	if k == 1:
   		return lambda c: "royalblue" if c == 0 else "gray"
	
	cmap = plt.get_cmap("turbo", k)
	norm = mcolors.Normalize(vmin=0, vmax=max(k - 1, 1))

	def color_of(c: int):
		if not (0 <= c < k):
			return (0.4, 0.4, 0.4, 1.0)
		return cmap(norm(c))

	return color_of


def _convex_points(n: int, radius: float = 1.0) -> np.ndarray:
	angles = np.linspace(0, 2 * np.pi, n, endpoint=False)
	xs = radius * np.cos(angles)
	ys = radius * np.sin(angles)
	return np.column_stack([xs, ys])


def _read_instance(path: str):
	lines = _clean_lines(path)
	if len(lines) < 3:
		raise ValueError("El archivo debe tener al menos 3 líneas: n, k, y número de coloraciones.")

	it = iter(lines)
	n = int(next(it))
	k = int(next(it))
	t = int(next(it))

	if n < 1 or t < 1:
		raise ValueError("n y el número de coloraciones deben ser positivos.")
	m = math.comb(n, 2)
	if not (0 <= k <= m) or (m > 0 and k == 0):
		raise ValueError("Cantidad de colores inválida.")
	colorings: List[Dict[Tuple[int, int], int]] = []

	for idx in range(t):
		coloring: Dict[Tuple[int, int], int] = {}
		for _ in range(m):
			try:
				uvc = next(it).split()
			except StopIteration:
				raise ValueError(f"Faltan líneas: se esperaban {m} aristas para la coloración {idx+1}.")
			if len(uvc) != 3:
				raise ValueError(f"Línea inválida (esperaba 'u v c'): {' '.join(uvc)}")
			u, v, c = map(int, uvc)
			if not (0 <= u < n and 0 <= v < n and u != v):
				raise ValueError(f"Arista inválida u={u}, v={v} con n={n}.")
			if not (0 <= c < k):
				raise ValueError(f"Color fuera de rango: {c} (k={k}).")
			a, b = (u, v) if u < v else (v, u)
			coloring[(a, b)] = c

		if len(coloring) != m:
			raise ValueError(
				f"La coloración {idx+1} no tiene exactamente {m} aristas distintas (tiene {len(coloring)})."
			)
		if set(coloring.values()) != set(range(k)):
			raise ValueError(f"La coloración {idx+1} no utiliza exactamente los {k} colores.")
		colorings.append(coloring)

	if next(it, None) is not None:
		raise ValueError("El archivo contiene líneas adicionales.")
	return n, k, t, colorings


def _draw_coloring(n: int, k: int, coloring: Dict[Tuple[int, int], int], out_path: str, title: str):
	pts = _convex_points(n, radius=1.0)
	color_of = _build_color_map(k)

	fig, ax = plt.subplots(figsize=(10, 10), dpi=200)
	ax.set_aspect("equal")
	ax.set_xlim(-1.15, 1.15)
	ax.set_ylim(-1.15, 1.15)
	ax.axis("off")

	for u in range(n):
		for v in range(u + 1, n):
			c = coloring[(u, v)]
			x1, y1 = pts[u]
			x2, y2 = pts[v]

			ax.plot([x1, x2], [y1, y2],
					linewidth=1.2,
					color=color_of(c),
					alpha=0.85,
					zorder=1)

			mx, my = (x1 + x2) / 2.0, (y1 + y2) / 2.0
			dx, dy = x2 - x1, y2 - y1
			norm = math.hypot(dx, dy)
			if norm > 1e-9:
				nx, ny = -dy / norm, dx / norm
			else:
				nx, ny = 0.0, 0.0

			offset = 0.02
			ax.text(mx + offset * nx, my + offset * ny, str(c),
					fontsize=6,
					ha="center", va="center",
					color="black",
					zorder=2,
					bbox=dict(boxstyle="round,pad=0.12", facecolor="white", edgecolor="none", alpha=0.65))

	ax.scatter(pts[:, 0], pts[:, 1], s=120, color="white", edgecolor="black", linewidth=1.2, zorder=3)
	for i, (x, y) in enumerate(pts):
		ax.text(x, y, str(i), fontsize=9, ha="center", va="center", zorder=4)

	ax.set_title(title, fontsize=14)
	fig.tight_layout()
	fig.savefig(out_path, bbox_inches="tight")
	plt.close(fig)


def main():
	parser = argparse.ArgumentParser(description="Visualiza coloraciones de la gráfica completa convexa.")
	parser.add_argument("--input", default="coloracion.txt", help="Archivo de coloraciones (por defecto: coloracion.txt).")
	parser.add_argument("--output", default="salida_coloraciones", help="Directorio de imágenes (por defecto: salida_coloraciones).")
	args = parser.parse_args()
	input_path = args.input
	out_dir = args.output
	if not os.path.isfile(input_path):
		parser.error(f"No se encontró el archivo de coloración: {input_path}")
	try:
		n, k, t, colorings = _read_instance(input_path)
		os.makedirs(out_dir, exist_ok=True)
		if os.listdir(out_dir):
			parser.error(f"El directorio de salida no está vacío: {out_dir}. Usa otro directorio para no sobrescribir resultados.")
	except (OSError, ValueError) as exc:
		parser.error(str(exc))
	print(f"Archivo de coloración: {input_path}")
	print(f"Número de vértices: {n}")
	print(f"Número de colores: {k}")
	print(f"Número de coloraciones: {t}")

	for i, coloring in enumerate(colorings, start=1):
		out_path = os.path.join(out_dir, f"coloracion_{i:03d}.png")
		_draw_coloring(
			n=n,
			k=k,
			coloring=coloring,
			out_path=out_path,
			title=f"Coloración {i}/{t} (n={n}, k={k})"
		)

	print(f"Imágenes guardadas en: {out_dir}")


if __name__ == "__main__":
	main()
