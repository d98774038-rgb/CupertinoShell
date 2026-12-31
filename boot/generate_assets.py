import cairo, math, os

os.makedirs("out", exist_ok=True)

# 1. Generate 4 Era Boot Logos (128x128)
for era in range(4):
    surf = cairo.ImageSurface(cairo.FORMAT_ARGB32, 128, 128)
    cr = cairo.Context(surf)
    # Era 0 (OS X Classic) uses dark slate on light silver background; Eras 1-3 use crisp white on black
    if era == 0:
        cr.set_source_rgb(0.24, 0.26, 0.30)
    else:
        cr.set_source_rgb(0.96, 0.96, 0.98)

    cr.set_line_width(9.0)
    cr.set_line_cap(cairo.LINE_CAP_ROUND)
    r, c1, c2 = 16, 42, 86
    cr.move_to(c1, c2)
    cr.line_to(c2, c2)
    cr.arc(c2, c2 + r, r, -math.pi/2, math.pi)
    cr.line_to(c2 - r, c1 - r)
    cr.arc(c2, c1 - r, r, math.pi, math.pi/2)
    cr.line_to(c1 + r, c1)
    cr.arc(c1, c1 - r, r, math.pi/2, 0)
    cr.line_to(c1 + r, c2 + r)
    cr.arc(c1, c2 + r, r, 0, -math.pi/2)
    cr.stroke()
    surf.write_to_png(f"out/logo_era_{era}.png")

# 2. Generate Progress Bar Track & Fill Textures (220x6)
for name, bg in [("track_dark", (0.22, 0.22, 0.24)), ("fill_dark", (0.95, 0.95, 0.97)),
                 ("track_light", (0.72, 0.74, 0.78)), ("fill_light", (0.22, 0.24, 0.28))]:
    surf = cairo.ImageSurface(cairo.FORMAT_ARGB32, 220, 6)
    cr = cairo.Context(surf)
    cr.set_source_rgb(*bg)
    cr.rectangle(0, 0, 220, 6)
    cr.fill()
    surf.write_to_png(f"out/{name}.png")

print("Boot assets generated successfully.")
