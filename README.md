# Digital Compass (QMC5883L + OLED)

A digital compass built as a class project. A QMC5883L magnetometer measures the Earth's magnetic field, an Arduino Nano turns the reading into a heading in degrees and a compass direction, and a 128×64 SSD1306 OLED shows the heading, the direction and a dial with a needle that points along the heading.

The magnetometer sits on a GY-271 breakout board. These boards are often listed as HMC5883L, and many of them carry the QMC5883L chip, which uses its own library. The sketches in this repository are written for the QMC5883L.

## How it works

```mermaid
flowchart LR
    A[QMC5883L magnetometer<br/>GY-271 board] -- I2C --> B[Arduino Nano]
    B -- I2C --> C[SSD1306 OLED<br/>128x64]
    B -- USB serial --> D[PC<br/>calibration output]
```

1. The magnetometer reports the magnetic field along its X, Y and Z axes.
2. The sketch applies calibration offsets and scales so that nearby metal and the sensor's own bias do not skew the reading.
3. The library converts the corrected X and Y values into an azimuth, which the sketch wraps into the 0 to 359° range.
4. The azimuth is mapped to one of eight directions (N, NE, E, SE, S, SW, W, NW), each covering a 45° sector centred on its heading.
5. The OLED shows the azimuth and direction on the left and draws a circular dial on the right, with a needle at the measured heading and an N label at the top.

The heading is measured against magnetic north, and no declination correction is applied.

## Repository layout

| Path | Purpose |
|---|---|
| `firmware/compass_calibration/compass_calibration.ino` | Calibration sketch that prints the offsets and scales for your own sensor over serial |
| `firmware/oled_compass/oled_compass.ino` | Main compass sketch that drives the OLED display |

## Hardware

| Part | Notes |
|---|---|
| Arduino Nano | ATmega328P. Any other Arduino-compatible board with I2C also works. |
| GY-271 magnetometer board | QMC5883L chip, I2C address 0x0D |
| SSD1306 OLED, 128×64, I2C | I2C address 0x3C |
| Jumper wires and breadboard | |

## Wiring

Both modules share the same I2C bus, so their SDA lines join together and their SCL lines join together.

| Module pin | Arduino Nano pin |
|---|---|
| GY-271 VCC | 5V |
| GY-271 GND | GND |
| GY-271 SDA | A4 (SDA) |
| GY-271 SCL | A5 (SCL) |
| OLED VCC | 5V |
| OLED GND | GND |
| OLED SDA | A4 (SDA) |
| OLED SCL | A5 (SCL) |

The Uno uses the same pins. On other boards, use that board's default SDA and SCL pins (for example GPIO 21 and 22 on an ESP32, or D2 and D1 on a NodeMCU). The GY-271's DRDY pin is not used.

Keep the magnetometer flat and away from the board's USB socket, batteries, motors and other metal, because they all bend the magnetic field it measures.

## Software setup

1. Install the [Arduino IDE](https://www.arduino.cc/en/software).
2. Install these libraries from the Library Manager:
   - [QMC5883LCompass](https://github.com/mprograms/QMC5883LCompass) by MPrograms
   - [Adafruit SSD1306](https://github.com/adafruit/Adafruit_SSD1306) by Adafruit
   - [Adafruit GFX Library](https://github.com/adafruit/Adafruit-GFX-Library) by Adafruit
3. Under the Tools menu, select **Arduino Nano** as the board, choose your port, and pick the processor that matches your Nano (ATmega328P, or ATmega328P (Old Bootloader) for many clone boards).

## Steps to reproduce

1. **Wire the circuit** as shown in the wiring table.
2. **Calibrate the magnetometer.** Upload `compass_calibration.ino` and open the Serial Monitor at 9600 baud. When it says it is calibrating, slowly turn the sensor through every direction, tilting and rolling it, until it finishes. It then prints two lines that look like this:

   ```
   compass.setCalibrationOffsets(361.00, 310.00, -426.00);
   compass.setCalibrationScales(1.01, 1.18, 0.86);
   ```

3. **Add your calibration values.** Open `oled_compass.ino` and replace the two `setCalibration` lines in `setup()` with the ones your sensor printed. The values already in the sketch belong to the original sensor and will not suit yours.
4. **Upload the compass sketch.** Once `oled_compass.ino` is uploaded, the OLED shows the Adafruit start screen for two seconds and then switches to the live heading.
5. **Check the heading.** Hold the sensor level and compare it with a phone compass. If the reading drifts or jumps, repeat the calibration away from metal objects.

## Notes

- The direction sectors are N 338 to 22°, NE 23 to 67°, E 68 to 112°, SE 113 to 157°, S 158 to 202°, SW 203 to 247°, W 248 to 292° and NW 293 to 337°.
- The display refreshes every 250 ms.
- Hold the sensor level for an accurate heading, since the sketch does not compensate for tilt.

## License

This project is released under the [MIT License](LICENSE).
