# animate.py
import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation

def read_xyz(file):
    frames = []
    with open(file) as f:
        lines = f.readlines()
    i = 0
    while i < len(lines):
        n = int(lines[i].strip())
        positions = []
        for j in range(n):
            parts = lines[i + 2 + j].split()
            x, y = float(parts[1]), float(parts[2])
            positions.append((x, y))
        frames.append(positions)
        i += n + 2
    return frames

frames = read_xyz("trajectory.xyz")
fig, ax = plt.subplots()
ax.set_xlim(-1, 11)
ax.set_ylim(-3, 3)
line, = ax.plot([], [], 'o-', lw=2, markersize=6)

def update(frame):
    x, y = zip(*frame)
    line.set_data(x, y)
    ax.set_title(f"Step {frame_idx[0]}")
    frame_idx[0] += 10
    return line,

frame_idx = [0]
ani = FuncAnimation(fig, update, frames=frames, interval=50, blit=True)
plt.grid(True, alpha=0.3)
plt.tight_layout()
plt.show()