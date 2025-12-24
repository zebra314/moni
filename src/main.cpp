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

#define IMAGE_DIR "images"
#define CHANGE_INTERVAL 900000UL  // 15 minutes
// #define CHANGE_INTERVAL 3000UL     // 3 seconds for testing

unsigned long lastChangeTime = 0;
int currentImageIndex = 0;

Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_RS, TFT_RST);

void displayRawImage(const char* filename, int x0, int y0) {
    File file = SD.open(filename);
    if (!file) {
        Serial.println("Failed to open file");
        return;
    }

    uint16_t buffer[IMG_WIDTH * BLOCK_HEIGHT];

    int rowsRemaining = IMG_HEIGHT;
    int currentY = y0;

    while (rowsRemaining > 0) {
        int rowsToRead = (rowsRemaining > BLOCK_HEIGHT) ? BLOCK_HEIGHT : rowsRemaining;
        int bytesToRead = rowsToRead * IMG_WIDTH * 2;

        int bytesRead = file.read((uint8_t*)buffer, bytesToRead);

        if (bytesRead == 0) break;

        int pixelsRead = bytesRead / 2;
        for (int i = 0; i < pixelsRead; i++) {
            uint16_t val = buffer[i];
            buffer[i] = (val << 8) | (val >> 8);
        }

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

    randomSeed(analogRead(A0));
}

const char* image_list[] = {
    "images/0.raw",
    "images/1.raw",
    "images/2.raw",
    "images/3.raw",
    "images/4.raw",
    "images/5.raw",
    "images/6.raw",
    "images/7.raw",
    "images/8.raw",
    "images/9.raw",
    "images/10.raw",
    "images/11.raw",
    "images/12.raw",
    "images/13.raw",
    "images/14.raw",
    "images/15.raw",
    "images/16.raw",
    "images/17.raw",
    "images/18.raw",
};

const int IMAGE_COUNT = sizeof(image_list) / sizeof(image_list[0]);

void loop() {
    displayRawImage("images/1.raw", 0, 0);
    delay(CHANGE_INTERVAL);

    displayRawImage("images/2.raw", 0, 0);
    delay(CHANGE_INTERVAL);

    displayRawImage("images/3.raw", 0, 0);
    delay(CHANGE_INTERVAL);

    displayRawImage("images/4.raw", 0, 0);
    delay(CHANGE_INTERVAL);

    displayRawImage("images/5.raw", 0, 0);
    delay(CHANGE_INTERVAL);

    displayRawImage("images/6.raw", 0, 0);
    delay(CHANGE_INTERVAL);

    displayRawImage("images/7.raw", 0, 0);
    delay(CHANGE_INTERVAL);

    displayRawImage("images/8.raw", 0, 0);
    delay(CHANGE_INTERVAL);

    displayRawImage("images/9.raw", 0, 0);
    delay(CHANGE_INTERVAL);

    displayRawImage("images/10.raw", 0, 0);
    delay(CHANGE_INTERVAL);

    displayRawImage("images/11.raw", 0, 0);
    delay(CHANGE_INTERVAL);

    displayRawImage("images/12.raw", 0, 0);
    delay(CHANGE_INTERVAL);

    displayRawImage("images/13.raw", 0, 0);
    delay(CHANGE_INTERVAL);

    displayRawImage("images/14.raw", 0, 0);
    delay(CHANGE_INTERVAL);

    displayRawImage("images/15.raw", 0, 0);
    delay(CHANGE_INTERVAL);

    displayRawImage("images/16.raw", 0, 0);
    delay(CHANGE_INTERVAL);

    displayRawImage("images/17.raw", 0, 0);
    delay(CHANGE_INTERVAL);

    displayRawImage("images/18.raw", 0, 0);
    delay(CHANGE_INTERVAL);
}
