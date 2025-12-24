from PIL import Image, ImageOps

for i in range(1, 19):
    im = Image.open(f"{i}.JPG").convert("RGB")

    im = ImageOps.exif_transpose(im)
    im = ImageOps.fit(
        im,
        (128, 160),
        method=Image.Resampling.LANCZOS,
        centering=(0.5, 0.5)
    )

    with open(f"{i}.raw", "wb") as f:
        for y in range(160):
            for x in range(128):
                r, g, b = im.getpixel((x, y))
                rgb565 = ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3)
                f.write(rgb565.to_bytes(2, byteorder="big"))
