#include <SPI.h>
#include <SD.h>
#include <Adafruit_GFX.h>    // Core graphics library
#include <Adafruit_ST7735.h> // Hardware-specific library for ST7735

#define TFT_CS         6
#define TFT_SCK        13
#define TFT_SDA        11
#define TFT_RS         7
#define TFT_RST        5

#define SD_CS          4
#define SD_MOSI        11
#define SD_MISO        12
#define SD_CLK         13

#define IMG_WIDTH  128
#define IMG_HEIGHT 160

#define BLOCK_HEIGHT 2

Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_RS, TFT_RST);

void displayRawImage(const char* filename, int x0, int y0) {
    File file = SD.open(filename);
    if (!file) {
        Serial.println("Failed to open file");
        return;
    }

    // 使用單一緩衝區，大小為 寬度 * 區塊高度 * 2 bytes
    // 這樣比原本的寫法更省記憶體，允許我們一次讀更多行
    uint16_t buffer[IMG_WIDTH * BLOCK_HEIGHT];

    int rowsRemaining = IMG_HEIGHT;
    int currentY = y0;

    while (rowsRemaining > 0) {
        // 計算這次要處理幾行
        int rowsToRead = (rowsRemaining > BLOCK_HEIGHT) ? BLOCK_HEIGHT : rowsRemaining;
        int bytesToRead = rowsToRead * IMG_WIDTH * 2;

        // 直接讀入 buffer (轉型為 uint8_t* 以便讀取 bytes)
        int bytesRead = file.read((uint8_t*)buffer, bytesToRead);

        if (bytesRead == 0) break;

        int pixelsRead = bytesRead / 2;

        // 原地進行高低位元組交換 (Big Endian -> Little Endian)
        // 這是為了適應 ST7735 的顏色格式，同時避免使用額外的 rawBuffer
        for (int i = 0; i < pixelsRead; i++) {
            uint16_t val = buffer[i];
            buffer[i] = (val << 8) | (val >> 8);
        }

        // 一次繪製多行區塊
        tft.drawRGBBitmap(x0, currentY, buffer, IMG_WIDTH, rowsToRead);

        currentY += rowsToRead;
        rowsRemaining -= rowsToRead;
    }

    file.close();
}

void setup() {
    Serial.begin(9600);
    tft.initR(INITR_BLACKTAB);  // TFT 初始化
    tft.fillScreen(ST77XX_RED); delay(1000);
    tft.fillScreen(ST77XX_GREEN); delay(1000);
    tft.fillScreen(ST77XX_BLUE); delay(1000);

    if (!SD.begin(SD_CS)) {
        Serial.println("SD init failed!");
        while (1);
    }
    Serial.println("SD init OK");
}

void loop() {
  unsigned long start = millis();

  // 顯示第一張
  displayRawImage("images/test.raw", 0, 0);

  // 顯示第二張
  displayRawImage("images/test2.raw", 0, 0);

  unsigned long end = millis();
  float fps = 1000.0 / (end - start);  // 一個 loop 的 FPS
  Serial.print("FPS: ");
  Serial.println(fps);

  delay(500); // 可選，讓 Serial 輸出看得清楚
}
