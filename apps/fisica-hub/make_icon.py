from PIL import Image, ImageDraw
import math

im = Image.new("RGBA", (64, 64), (0, 0, 0, 0))
d = ImageDraw.Draw(im)

# Rounded dark badge with cyan rim
d.rounded_rectangle([2, 2, 61, 61], radius=16, fill=(20, 28, 42, 255), outline=(90, 200, 255, 255), width=2)

# Three tilted atom orbits
cx, cy = 32, 32
def draw_orbit(rx, ry, angle_deg, color):
    rad = math.radians(angle_deg)
    ca, sa = math.cos(rad), math.sin(rad)
    pts = []
    for i in range(0, 361, 10):
        t = math.radians(i)
        x = rx * math.cos(t)
        y = ry * math.sin(t)
        px = cx + x * ca - y * sa
        py = cy + x * sa + y * ca
        pts.append((px, py))
    d.line(pts, fill=color, width=2)

draw_orbit(20, 8, 0, (90, 200, 255, 255))
draw_orbit(20, 8, 60, (120, 225, 195, 255))
draw_orbit(20, 8, -60, (255, 200, 95, 255))

# Nucleus
d.ellipse([27, 27, 37, 37], fill=(255, 130, 85, 255), outline=(245, 250, 255, 255), width=1)

out = r"C:\Users\caiok\.gemini\antigravity\scratch\fit3-fisica-hub\icon.png"
im.save(out)
print("Saved icon:", out, im.size)
