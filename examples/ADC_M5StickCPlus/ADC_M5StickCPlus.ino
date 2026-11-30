/*
*******************************************************************************
* Copyright (c) 2021 by M5Stack
*                  Equipped with M5StickCPlus sample source code
*                          配套 M5StickCPlus 示例源代码
* Visit for more information: https://docs.m5stack.com/en/unit/adc
* 获取更多资料请访问: https://docs.m5stack.com/zh_CN/unit/adc
*
* Product: ADC. A/D converter
* Date: 2022/7/11
*******************************************************************************
  Supports ADS1100 (original ADC) and ADS1110 (ADC v1.1).
  支持 ADS1100（原版 ADC）和 ADS1110（ADC v1.1）。
*/
#include <M5StickCPlus.h>
#include "M5_ADS11XX.h"

ADS11XX ads;
// Set true for Unit ADC v1.1 / Hat ADC v1.1.
constexpr bool kUseADS1110 = false;
constexpr adsRate_t kAdcRate = kUseADS1110 ? ADS1110_RATE_15 : RATE_8;

void setup(void) {
    M5.begin();
    Serial.begin(115200);
    M5.Lcd.setRotation(3);

    ads.getAddr_ADS11XX(ADS1100_DEFAULT_ADDRESS);
    ads.setChip(kUseADS1110 ? ADS_CHIP_ADS1110 : ADS_CHIP_ADS1100);
    ads.setGain(GAIN_ONE);
    ads.setMode(MODE_CONTIN);
    ads.setRate(kAdcRate);
    ads.setOSMode(OSMODE_SINGLE);
    ads.begin();
}

void loop(void) {
    if (!ads.isConnected()) {
        M5.Lcd.fillScreen(BLACK);
        M5.Lcd.drawString("ADC not found", 20, 100, 2);
        delay(1000);
        return;
    }

    int16_t result = 0;
    if (!ads.measureDifferential(result)) {
        M5.Lcd.fillScreen(BLACK);
        M5.Lcd.drawString("ADC read error", 20, 100, 2);
        Serial.printf("ADC error: %d\n", static_cast<int>(ads.getLastError()));
        delay(1000);
        return;
    }

    M5.Lcd.fillScreen(BLACK);
    char data[20] = {0};
    snprintf(data, sizeof(data), "%d", result);
    M5.Lcd.drawCentreString(data, 120, 100, 4);
    Serial.printf("RAW=%d\n", result);
    delay(1000);
}