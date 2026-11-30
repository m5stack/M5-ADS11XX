/*!
 * @brief ADS1100 / ADS1110 ADC driver for M5Stack Unit ADC and Hat ADC.
 * @copyright Copyright (c) 2022-2026 by M5Stack[https://m5stack.com]
 *
 * @Links [Unit ADC](https://docs.m5stack.com/en/unit/adc)
 * @Links [Hat ADC](https://docs.m5stack.com/en/hat/hat-adc)
 * @version V0.1.0
 */
#ifndef _M5_ADS11XX_H_
#define _M5_ADS11XX_H_

#if ARDUINO >= 100
#include "Arduino.h"
#else
#include "WProgram.h"
#endif

#include <Wire.h>

#define ADS1100_DEFAULT_ADDRESS (0x48)

// Conservative conversion delays for the slowest data rate.
#define ADS1100_CONVERSIONDELAY (200)
#define ADS1110_CONVERSIONDELAY (100)

// Configuration register bits shared by ADS1100 and ADS1110.
#define ADS1100_REG_CONFIG_OS_MASK     (0x80)
#define ADS1100_REG_CONFIG_OS_NOEFFECT (0x00)
#define ADS1100_REG_CONFIG_OS_SINGLE   (0x80)
// Read (single-conversion mode): 1 = conversion in progress, 0 = complete.
#define ADS1100_REG_CONFIG_OS_BUSY     (0x80)
#define ADS1100_REG_CONFIG_OS_NOTBUSY  (0x00)

#define ADS1100_REG_CONFIG_MODE_MASK   (0x10)
#define ADS1100_REG_CONFIG_MODE_CONTIN (0x00)
#define ADS1100_REG_CONFIG_MODE_SINGLE (0x10)

#define ADS1100_REG_CONFIG_DR_MASK     (0x0C)
#define ADS1100_REG_CONFIG_DR_128SPS   (0x00)
#define ADS1100_REG_CONFIG_DR_32SPS    (0x04)
#define ADS1100_REG_CONFIG_DR_16SPS    (0x08)
#define ADS1100_REG_CONFIG_DR_8SPS     (0x0C)

#define ADS1110_REG_CONFIG_DR_240SPS   (0x00)
#define ADS1110_REG_CONFIG_DR_60SPS    (0x04)
#define ADS1110_REG_CONFIG_DR_30SPS    (0x08)
#define ADS1110_REG_CONFIG_DR_15SPS    (0x0C)

#define ADS1100_REG_CONFIG_PGA_MASK    (0x03)
#define ADS1100_REG_CONFIG_PGA_1       (0x00)
#define ADS1100_REG_CONFIG_PGA_2       (0x01)
#define ADS1100_REG_CONFIG_PGA_4       (0x02)
#define ADS1100_REG_CONFIG_PGA_8       (0x03)

typedef enum {
    ADS_CHIP_ADS1100 = 0,
    ADS_CHIP_ADS1110 = 1
} adsChip_t;

typedef enum {
    ADS1100_OK = 0,
    ADS1100_ERROR_I2C_WRITE,
    ADS1100_ERROR_I2C_READ
} adsError_t;

typedef enum {
    OSMODE_SINGLE  = ADS1100_REG_CONFIG_OS_SINGLE,
    OSMODE_BUSY    = ADS1100_REG_CONFIG_OS_BUSY,
    OSMODE_NOTBUSY = ADS1100_REG_CONFIG_OS_NOTBUSY
} adsOSMode_t;

typedef enum {
    MODE_CONTIN = ADS1100_REG_CONFIG_MODE_CONTIN,
    MODE_SINGLE = ADS1100_REG_CONFIG_MODE_SINGLE
} adsMode_t;

typedef enum {
    RATE_128      = ADS1100_REG_CONFIG_DR_128SPS,
    RATE_1288     = RATE_128,  // Kept for compatibility with older releases.
    RATE_32       = ADS1100_REG_CONFIG_DR_32SPS,
    RATE_16       = ADS1100_REG_CONFIG_DR_16SPS,
    RATE_8        = ADS1100_REG_CONFIG_DR_8SPS,
    ADS1110_RATE_240 = ADS1110_REG_CONFIG_DR_240SPS,
    ADS1110_RATE_60  = ADS1110_REG_CONFIG_DR_60SPS,
    ADS1110_RATE_30  = ADS1110_REG_CONFIG_DR_30SPS,
    ADS1110_RATE_15  = ADS1110_REG_CONFIG_DR_15SPS
} adsRate_t;

typedef enum {
    GAIN_ONE   = ADS1100_REG_CONFIG_PGA_1,
    GAIN_TWO   = ADS1100_REG_CONFIG_PGA_2,
    GAIN_FOUR  = ADS1100_REG_CONFIG_PGA_4,
    GAIN_EIGHT = ADS1100_REG_CONFIG_PGA_8
} adsGain_t;

class ADS11XX {
   public:
    ADS11XX();

    uint8_t ads_i2cAddress;

    void getAddr_ADS11XX(uint8_t i2cAddress);

    bool begin(void);
    bool begin(int sda, int scl, uint32_t frequency = 100000);
    bool isConnected(void) const;

    void setChip(adsChip_t chip);
    adsChip_t getChip(void) const;
    float getNominalReferenceVoltage(void) const;
    uint16_t getSampleRate(void) const;
    uint8_t getResolutionBits(void) const;

    void setOSMode(adsOSMode_t osmode);
    adsOSMode_t getOSMode(void) const;
    void setMode(adsMode_t mode);
    adsMode_t getMode(void) const;
    void setRate(adsRate_t rate);
    adsRate_t getRate(void) const;
    void setGain(adsGain_t gain);
    adsGain_t getGain(void) const;

    bool measureDifferential(int16_t& result);
    int16_t Measure_Differential(void);
    adsError_t getLastError(void) const;

   protected:
    void updateConversionDelay(void);

    uint8_t ads_conversionDelay;
    adsChip_t ads_chip;
    adsOSMode_t ads_osmode;
    adsMode_t ads_mode;
    adsRate_t ads_rate;
    adsGain_t ads_gain;
    adsError_t ads_last_error;
};

#endif
