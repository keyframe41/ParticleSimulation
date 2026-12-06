import math
from PIL import Image

path = "Flight5.jpg"
window_w = 1140
window_h = 1000

img = Image.open(path).convert("RGB")
img_w, img_h = img.size
pixels = img.load()

coords = []
with open("input.txt", "r") as f:
    lines = f.read().splitlines()
    for line in lines:
        parts = line.split(" ")
        coords.append((float(parts[0]), float(parts[1])))

scale = min(img_w / window_w, img_h / window_h)
sample_w, sample_h = window_w * scale, window_h * scale
offset_x, offset_y = (img_w - sample_w) / 2, (img_h - sample_h) / 2

with open("output.txt", "w") as out:
    for x, y in coords:
        img_x, img_y = offset_x + (x + 0.5) * scale, offset_y + (y + 0.5) * scale
        px = min(max(math.floor(img_x), 0), img_w - 1)
        py = min(max(math.floor(img_y), 0), img_h - 1)
        r, g, b = pixels[px, py]
        out.write(f"{r} {g} {b}\n")

