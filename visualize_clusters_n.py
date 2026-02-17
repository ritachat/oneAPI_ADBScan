"""
ADBScan Cluster Visualizer - Drone Flight Edition
--------------------------------------------------
Reads output.txt from ADBScan and plots the LiDAR points
in 3D, color-coded by cluster. Optimized for aerial/drone data.

Usage:
    python3 visualize_clusters.py
    python3 visualize_clusters.py --file output.txt
"""

import numpy as np
import matplotlib.pyplot as plt
from mpl_toolkits.mplot3d import Axes3D
import argparse
import sys

# ── 1. Parse arguments ────────────────────────────────────────────────────────
parser = argparse.ArgumentParser(description="Visualize ADBScan cluster results")
parser.add_argument("--file", default="output.txt", help="Path to output file")
args = parser.parse_args()

# ── 2. Load the results file ──────────────────────────────────────────────────
print(f"Loading: {args.file}")
try:
    data = np.loadtxt(args.file)
except FileNotFoundError:
    print(f"ERROR: Could not find '{args.file}'")
    print("Make sure output.txt is in the same folder, or use --file <path>")
    sys.exit(1)

# Columns: ID, X, Y, Z, Cluster, Type
x        = data[:, 1]
y        = data[:, 2]
z        = data[:, 3]
clusters = data[:, 4].astype(int)

# ── 3. Summarise ──────────────────────────────────────────────────────────────
unique_clusters = sorted(set(clusters))
num_clusters    = sum(1 for c in unique_clusters if c != -1)
num_noise       = int(np.sum(clusters == -1))
print(f"Total points  : {len(x)}")
print(f"Clusters found: {num_clusters}")
print(f"Noise points  : {num_noise}")
print(f"X range: {x.min():.2f} to {x.max():.2f} m")
print(f"Y range: {y.min():.2f} to {y.max():.2f} m")
print(f"Z range: {z.min():.2f} to {z.max():.2f} m")

# ── 4. Assign colours ─────────────────────────────────────────────────────────
if num_clusters <= 20:
    cmap = plt.cm.get_cmap("tab20", max(num_clusters, 1))
else:
    cmap = plt.cm.get_cmap("hsv", max(num_clusters, 1))

color_map = {}
color_idx = 0
for c in unique_clusters:
    if c == -1:
        color_map[c] = (0.6, 0.6, 0.6, 0.2)
    else:
        color_map[c] = cmap(color_idx % max(num_clusters, 1))
        color_idx += 1

# ── 5. Create figure with 3 subplots ─────────────────────────────────────────
fig = plt.figure(figsize=(18, 6))
fig.suptitle(f"ADBScan Drone LiDAR — {num_clusters} Clusters, {len(x)} Points",
             fontsize=14, fontweight="bold")

noise_mask = clusters == -1

# ── 5a. 3D View ───────────────────────────────────────────────────────────────
ax3d = fig.add_subplot(131, projection="3d")
ax3d.set_title("3D View")

if np.any(noise_mask):
    ax3d.scatter(x[noise_mask], y[noise_mask], z[noise_mask],
                 c=[[0.6, 0.6, 0.6]], s=2, alpha=0.15)

for c in unique_clusters:
    if c == -1:
        continue
    mask = clusters == c
    ax3d.scatter(x[mask], y[mask], z[mask],
                 c=[color_map[c]], s=20, alpha=0.85, label=f"C{c}")

ax3d.set_xlabel("X (m)")
ax3d.set_ylabel("Y (m)")
ax3d.set_zlabel("Z (m)")

# ── 5b. Bird's Eye View (Top-Down: X-Y) ──────────────────────────────────────
ax_top = fig.add_subplot(132)
ax_top.set_title("Bird's Eye View (Top-Down)")
ax_top.set_aspect("equal")

if np.any(noise_mask):
    ax_top.scatter(x[noise_mask], y[noise_mask],
                   c=[[0.6, 0.6, 0.6]], s=2, alpha=0.15)

for c in unique_clusters:
    if c == -1:
        continue
    mask = clusters == c
    ax_top.scatter(x[mask], y[mask],
                   c=[color_map[c]], s=20, alpha=0.85)
    cx, cy = np.mean(x[mask]), np.mean(y[mask])
    ax_top.text(cx, cy, str(c), fontsize=7, ha="center", va="center",
                fontweight="bold", color="black",
                bbox=dict(boxstyle="round,pad=0.1", fc="white", alpha=0.5, ec="none"))

ax_top.set_xlabel("X (m)")
ax_top.set_ylabel("Y (m)")
ax_top.grid(True, alpha=0.3)

# ── 5c. Side Elevation View (X-Z) ────────────────────────────────────────────
ax_side = fig.add_subplot(133)
ax_side.set_title("Side Elevation View")

if np.any(noise_mask):
    ax_side.scatter(x[noise_mask], z[noise_mask],
                    c=[[0.6, 0.6, 0.6]], s=2, alpha=0.15)

for c in unique_clusters:
    if c == -1:
        continue
    mask = clusters == c
    ax_side.scatter(x[mask], z[mask],
                    c=[color_map[c]], s=20, alpha=0.85, label=f"C{c}")

ax_side.set_xlabel("X (m)")
ax_side.set_ylabel("Z / Height (m)")
ax_side.grid(True, alpha=0.3)

# ── 6. Legend ─────────────────────────────────────────────────────────────────
if num_clusters <= 30:
    handles, labels = ax_side.get_legend_handles_labels()
    fig.legend(handles, labels, loc="lower center",
               ncol=min(num_clusters, 15), fontsize=7,
               bbox_to_anchor=(0.5, 0.0))

plt.tight_layout(rect=[0, 0.06, 1, 0.95])

# ── 7. Save and show ──────────────────────────────────────────────────────────
output_file = "clusters_plot.png"
plt.savefig(output_file, dpi=150, bbox_inches="tight")
print(f"\nPlot saved as: {output_file}")
plt.show()
