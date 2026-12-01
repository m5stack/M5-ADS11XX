# M5-ADS11XX

## Overview

M5Stack ADC driver for:

- Unit ADC / Hat ADC original: ADS1100
- Unit ADC v1.1 / Hat ADC v1.1: ADS1110

The library reads the raw signed output code (always 16 bits wide). The
effective resolution depends on the selected data rate; `getResolutionBits()`
reports it. Module voltage conversion is application-specific and is therefore
performed by the sketch.

## Model selection

```cpp
ADS11XX adc;
adc.setChip(ADS_CHIP_ADS1110);  // ADS1100 or ADS1110
adc.setGain(GAIN_ONE);
adc.setMode(MODE_CONTIN);
adc.setRate(ADS1110_RATE_15);
adc.setOSMode(OSMODE_SINGLE);
adc.begin();  // or adc.begin(sda, scl, frequency) for custom I2C pins
```

For ADS1100, use `RATE_8`, `RATE_16`, `RATE_32`, or `RATE_128`.
For ADS1110, use `ADS1110_RATE_15`, `ADS1110_RATE_30`,
`ADS1110_RATE_60`, or `ADS1110_RATE_240`.

`ADS1110` uses a fixed internal `2.048 V` reference. `ADS1100` is ratiometric
to its `VDD` supply; `getNominalReferenceVoltage()` returns `3.3 V` for the
M5Stack Unit/Hat ADC modules, but the measured `VDD` should be used when
calibrated conversion is required.

## Read result

```cpp
int16_t raw;
if (adc.measureDifferential(raw)) {
    Serial.println(raw);
} else {
    Serial.println(static_cast<int>(adc.getLastError()));
}
```

## Notes

- Both parts share the same data-rate bit encoding, and the effective
  resolution depends on the data rate: 240/60/30/15 SPS on the ADS1110 and
  128/32/16/8 SPS on the ADS1100 map to 12/14/15/16 bits respectively.
  `getResolutionBits()` reports the active value.
- The input is single-ended with respect to the module GND. Keep the input
  voltage within the module rating and do not reverse the input polarity.

## Examples

The five original board examples have been updated for the dual-model API:

- [ADC_M5StickC](examples/ADC_M5StickC/ADC_M5StickC.ino)
- [ADC_M5StickCPlus](examples/ADC_M5StickCPlus/ADC_M5StickCPlus.ino)
- [Unit_ADC_M5Atom](examples/Unit_ADC_M5Atom/Unit_ADC_M5Atom.ino)
- [Unit_ADC_M5Core](examples/Unit_ADC_M5Core/Unit_ADC_M5Core.ino)
- [Unit_ADC_M5Core2](examples/Unit_ADC_M5Core2/Unit_ADC_M5Core2.ino)

Each example contains a `kUseADS1110` switch. Keep it `false` for the
original ADS1100 product and set it to `true` for ADC v1.1 with ADS1110.

The M5StickC and M5StickCPlus examples also contain a `kUseHat` switch. Keep
it `false` for Unit ADC on the Grove port (SDA=G32, SCL=G33) and set it to
`true` for Hat ADC on the Hat header (SDA=G0, SCL=G26).

## Related links

- [Unit ADC](https://docs.m5stack.com/en/unit/adc)
- [Hat ADC](https://docs.m5stack.com/en/hat/hat-adc)

## License

MIT