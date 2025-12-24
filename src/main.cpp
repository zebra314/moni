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

#define IMAGE_DIR "images/"
#define CHANGE_INTERVAL 900000UL  // 15 minutes

unsigned long lastChangeTime = 0;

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

bool isRawFile(const char* name) {
    int len = strlen(name);
    if (len < 4) return false;
    return strcmp(name + len - 4, ".raw") == 0;
}

bool getRandomImage(char* outPath, size_t outSize) {
    File dir = SD.open(IMAGE_DIR);
    if (!dir) {
        Serial.println("Failed to open images directory");
        return false;
    }

    // First scan: count raw files
    int count = 0;
    File entry;
    while ((entry = dir.openNextFile())) {
        if (!entry.isDirectory() && isRawFile(entry.name())) {
            count++;
        }
        entry.close();
    }

    if (count == 0) {
        Serial.println("No raw images found");
        dir.close();
        return false;
    }

    int target = random(count);

    // Rescan to get the target file
    dir.rewindDirectory();
    int index = 0;
    while ((entry = dir.openNextFile())) {
        if (!entry.isDirectory() && isRawFile(entry.name())) {
            if (index == target) {
                snprintf(outPath, outSize, "%s/%s", IMAGE_DIR, entry.name());
                entry.close();
                dir.close();
                return true;
            }
            index++;
        }
        entry.close();
    }

    dir.close();
    return false;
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

void loop() {
    unsigned long now = millis();

    if (now - lastChangeTime >= CHANGE_INTERVAL || lastChangeTime == 0) {
        lastChangeTime = now;

        char imagePath[40];
        if (getRandomImage(imagePath, sizeof(imagePath))) {
            Serial.print("Displaying: ");
            Serial.println(imagePath);

            displayRawImage(imagePath, 0, 0);
        }
    }
}
