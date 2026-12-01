/*
*******************************************************************************
* Copyright (c) 2021 by M5Stack
*                  Equipped with Atom-Lite/Matrix sample source code
*                          配套 Atom-Lite/Matrix 示例源代码
* Visit for more information: https://docs.m5stack.com/en/unit/adc
* 获取更多资料请访问: https://docs.m5stack.com/zh_CN/unit/adc
*
* Product: ADC. A/D converter
* Date: 2021/8/18
*******************************************************************************
  Supports ADS1100 (original ADC) and ADS1110 (ADC v1.1).
  支持 ADS1100（原版 ADC）和 ADS1110（ADC v1.1）。
*/
#include <M5Atom.h>
#include "M5_ADS11XX.h"

ADS11XX ads;
// Set true for Unit ADC v1.1 / Hat ADC v1.1.
constexpr bool kUseADS1110 = false;
constexpr adsRate_t kAdcRate = kUseADS1110 ? ADS1110_RATE_15 : RATE_8;

void setup(void) {
    M5.begin();
    Serial.begin(115200);

    ads.getAddr_ADS11XX(ADS1100_DEFAULT_ADDRESS);
    ads.setChip(kUseADS1110 ? ADS_CHIP_ADS1110 : ADS_CHIP_ADS1100);
    ads.setGain(GAIN_ONE);
    ads.setMode(MODE_CONTIN);
    ads.setRate(kAdcRate);
    ads.setOSMode(OSMODE_SINGLE);
    ads.begin(26, 32, 100000);
}

void loop(void) {
    if (!ads.isConnected()) {
        Serial.println("ADC not found");
        delay(1000);
        return;
    }

    int16_t result = 0;
    if (!ads.measureDifferential(result)) {
        Serial.printf("ADC read error: %d\n",
                      static_cast<int>(ads.getLastError()));
        delay(1000);
        return;
    }

    Serial.printf("%s RAW=%d\n",
                  kUseADS1110 ? "ADS1110" : "ADS1100", result);
    delay(1000);
}