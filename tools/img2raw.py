from PIL import Image

# 讀入原始圖片
im = Image.open("test2.png").convert("RGB")

# 調整尺寸（對應 TFT）
im = im.resize((128, 160))

# 開啟檔案寫入
with open("test2.raw", "wb") as f:
    for y in range(im.height):
        for x in range(im.width):
            r, g, b = im.getpixel((x, y))
            # 轉 RGB565
            rgb565 = ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3)
            f.write(rgb565.to_bytes(2, byteorder='big'))
