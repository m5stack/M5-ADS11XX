#include "M5_ADS11XX.h"

#include <Wire.h>

namespace {
bool writeConfiguration(uint8_t address, uint8_t config) {
    Wire.beginTransmission(address);
    Wire.write(config);
    return Wire.endTransmission() == 0;
}

bool readResult(uint8_t address, int16_t& result) {
    if (Wire.requestFrom(address, static_cast<uint8_t>(2)) != 2) {
        return false;
    }
    if (Wire.available() < 2) {
        return false;
    }
    const uint16_t value =
        (static_cast<uint16_t>(Wire.read()) << 8) | static_cast<uint8_t>(Wire.read());
    result = static_cast<int16_t>(value);
    return true;
}
}  // namespace

ADS11XX::ADS11XX()
    : ads_i2cAddress(ADS1100_DEFAULT_ADDRESS),
      ads_conversionDelay(ADS1100_CONVERSIONDELAY),
      ads_chip(ADS_CHIP_ADS1100),
      ads_osmode(OSMODE_SINGLE),
      ads_mode(MODE_CONTIN),
      ads_rate(RATE_8),
      ads_gain(GAIN_ONE),
      ads_last_error(ADS1100_OK) {}

void ADS11XX::getAddr_ADS11XX(uint8_t i2cAddress) {
    ads_i2cAddress = i2cAddress;
}

bool ADS11XX::begin(void) {
    return Wire.begin();
}

bool ADS11XX::begin(int sda, int scl, uint32_t frequency) {
    return Wire.begin(sda, scl, frequency);
}

bool ADS11XX::isConnected(void) const {
    Wire.beginTransmission(ads_i2cAddress);
    return Wire.endTransmission() == 0;
}

void ADS11XX::setChip(adsChip_t chip) {
    ads_chip = (chip == ADS_CHIP_ADS1110) ? ADS_CHIP_ADS1110 : ADS_CHIP_ADS1100;
    updateConversionDelay();
}

adsChip_t ADS11XX::getChip(void) const {
    return ads_chip;
}

float ADS11XX::getNominalReferenceVoltage(void) const {
    // ADS1100 is ratiometric to VDD; these products use a nominal 3.3 V rail.
    return (ads_chip == ADS_CHIP_ADS1110) ? 2.048f : 3.300f;
}

uint16_t ADS11XX::getSampleRate(void) const {
    const uint8_t rate = ads_rate & ADS1100_REG_CONFIG_DR_MASK;
    if (ads_chip == ADS_CHIP_ADS1110) {
        switch (rate) {
            case ADS1110_REG_CONFIG_DR_240SPS: return 240;
            case ADS1110_REG_CONFIG_DR_60SPS: return 60;
            case ADS1110_REG_CONFIG_DR_30SPS: return 30;
            default: return 15;
        }
    }
    switch (rate) {
        case ADS1100_REG_CONFIG_DR_128SPS: return 128;
        case ADS1100_REG_CONFIG_DR_32SPS: return 32;
        case ADS1100_REG_CONFIG_DR_16SPS: return 16;
        default: return 8;
    }
}

uint8_t ADS11XX::getResolutionBits(void) const {
    // Both devices share the same DR bit encoding, and the effective
    // resolution depends on the data rate rather than on the chip:
    //   00 -> 12 bits (ADS1100 128 SPS / ADS1110 240 SPS)
    //   01 -> 14 bits (ADS1100 32 SPS  / ADS1110 60 SPS)
    //   10 -> 15 bits (ADS1100 16 SPS  / ADS1110 30 SPS)
    //   11 -> 16 bits (ADS1100 8 SPS   / ADS1110 15 SPS)
    switch (ads_rate & ADS1100_REG_CONFIG_DR_MASK) {
        case ADS1100_REG_CONFIG_DR_128SPS: return 12;
        case ADS1100_REG_CONFIG_DR_32SPS: return 14;
        case ADS1100_REG_CONFIG_DR_16SPS: return 15;
        default: return 16;
    }
}

void ADS11XX::updateConversionDelay(void) {
    const uint8_t rate = ads_rate & ADS1100_REG_CONFIG_DR_MASK;
    if (ads_chip == ADS_CHIP_ADS1110) {
        switch (rate) {
            case ADS1110_REG_CONFIG_DR_240SPS: ads_conversionDelay = 10; break;
            case ADS1110_REG_CONFIG_DR_60SPS: ads_conversionDelay = 25; break;
            case ADS1110_REG_CONFIG_DR_30SPS: ads_conversionDelay = 50; break;
            default: ads_conversionDelay = ADS1110_CONVERSIONDELAY; break;
        }
        return;
    }
    switch (rate) {
        case ADS1100_REG_CONFIG_DR_128SPS: ads_conversionDelay = 20; break;
        case ADS1100_REG_CONFIG_DR_32SPS: ads_conversionDelay = 50; break;
        case ADS1100_REG_CONFIG_DR_16SPS: ads_conversionDelay = 100; break;
        default: ads_conversionDelay = ADS1100_CONVERSIONDELAY; break;
    }
}

void ADS11XX::setOSMode(adsOSMode_t osmode) {
    ads_osmode = osmode;
}

adsOSMode_t ADS11XX::getOSMode(void) const {
    return ads_osmode;
}

void ADS11XX::setMode(adsMode_t mode) {
    ads_mode = mode;
}

adsMode_t ADS11XX::getMode(void) const {
    return ads_mode;
}

void ADS11XX::setRate(adsRate_t rate) {
    ads_rate = rate;
    updateConversionDelay();
}

adsRate_t ADS11XX::getRate(void) const {
    return ads_rate;
}

void ADS11XX::setGain(adsGain_t gain) {
    ads_gain = gain;
}

adsGain_t ADS11XX::getGain(void) const {
    return ads_gain;
}

bool ADS11XX::measureDifferential(int16_t& result) {
    result = 0;
    const uint8_t config = static_cast<uint8_t>(ads_osmode) |
                           static_cast<uint8_t>(ads_mode) |
                           static_cast<uint8_t>(ads_rate) |
                           static_cast<uint8_t>(ads_gain);

    if (!writeConfiguration(ads_i2cAddress, config)) {
        ads_last_error = ADS1100_ERROR_I2C_WRITE;
        return false;
    }

    delay(ads_conversionDelay);

    if (!readResult(ads_i2cAddress, result)) {
        ads_last_error = ADS1100_ERROR_I2C_READ;
        return false;
    }

    ads_last_error = ADS1100_OK;
    return true;
}

int16_t ADS11XX::Measure_Differential(void) {
    int16_t result = 0;
    return measureDifferential(result) ? result : 0;
}

adsError_t ADS11XX::getLastError(void) const {
    return ads_last_error;
}
