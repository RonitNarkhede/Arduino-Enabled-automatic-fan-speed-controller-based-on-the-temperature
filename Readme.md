# Arduino Temperature-Controlled Fan

An Arduino uses a DHT11 sensor to control a DC fan. It turns the fan on at **25 °C** and increases the output until it reaches **100% at 45 °C**. A 16×2 LCD shows the temperature, relative humidity and fan setting.

![Example connections for an Uno R3. The DHT11 connects to D4, the LCD uses A4 and A5, and D9 controls the fan driver.](docs/connections.svg)

## Fan control

Only temperature sets the fan output. The sketch adjusts pulse-width modulation (PWM) in whole-degree steps. At **32 °C**, for example, it sets D9 to **158** out of 255 and displays **MED 61%**. That percentage is the requested duty cycle rounded down. The sketch does not measure RPM.

| Temperature | LCD mode | PWM value (0–255) | Displayed output |
| --- | :---: | ---: | ---: |
| Below 25 °C | `OFF` | 0 | 0% |
| 25 °C to below 30 °C | `LOW` | 80–120 | 31–47% |
| 30 °C to below 35 °C | `MED` | 130–186 | 50–72% |
| 35 °C to below 45 °C | `HIGH` | 200–249 | 78–97% |
| 45 °C and above | `MAX` | 255 | 100% |

<details>
<summary>View the PWM curve from 20 to 50 °C</summary>

![PWM increases in steps starting at 80 at 25 °C, reaching 130 at 30 °C, 200 at 35 °C and 255 at 45 °C.](docs/pwm-response.svg)

</details>

> **Sensor failure stops the fan.** If either temperature or humidity is invalid, the LCD shows `SENSOR ERROR` and `CHECK PIN 4`. The sketch sets PWM to zero and retries automatically. Use independent protection if cooling is critical.

## Hardware and wiring

This example uses an [Arduino Uno R3](https://docs.arduino.cc/hardware/uno-rev3/), a DHT11, a 5 V I²C LCD, a DC fan, a compatible active-high PWM driver and a supply rated for the fan. You will also need jumper wires and a USB data cable.

Disconnect power before wiring. **D9 is a control signal. Never power a fan from an Arduino I/O pin.**

| Component | Connection on the Uno R3 |
| --- | --- |
| DHT11 | DATA → D4, VCC → 5V, GND → GND |
| 16×2 I²C LCD | SDA → A4, SCL → A5, VCC → 5V, GND → GND |
| Fan driver | PWM input → D9, logic ground → GND |

- If the DHT11 board lacks a pull-up, fit a [10 kΩ resistor between DATA and VCC](https://learn.adafruit.com/dht/connecting-to-a-dhtxx-sensor).
- Use a [driver](https://docs.arduino.cc/learn/electronics/transistor-motor-control/) that accepts 5 V logic and can handle the fan’s starting current. Follow its pinout for power, output and any required flyback protection. For a non-isolated driver, connect the supply negative to Arduino GND.
- Check that your fan supports the driver’s PWM method. A four-wire PC fan may need a different interface.

## Run it in Arduino IDE

1. Open [TemperatureControlledFan.ino](TemperatureControlledFan/TemperatureControlledFan.ino) in [Arduino IDE](https://www.arduino.cc/en/software/). Keep it in the matching `TemperatureControlledFan` folder.
2. In Boards Manager, install **Arduino AVR Boards** for the Uno R3. Select **Arduino Uno** and the connected USB port.
3. In Library Manager, install the libraries below. The board package already supplies `Wire.h`.
4. Click **Verify**, then **Upload**. Open Serial Monitor at **9600 baud**.

| Library Manager name | Author | Version used by the build profile |
| --- | --- | --- |
| [DHT sensor library](https://github.com/adafruit/DHT-sensor-library) | Adafruit | 1.4.6 |
| [Adafruit Unified Sensor](https://github.com/adafruit/Adafruit_Sensor) | Adafruit | 1.1.15 |
| [LiquidCrystal I2C](https://docs.arduino.cc/libraries/liquidcrystal-i2c/) | Frank de Brabander | 1.1.2 |

### First reading

Allow about seven seconds after reset for the first reading. The LCD briefly shows `TEMP MONITOR` and `FAN CONTROLLER`. With valid readings, the display and serial output update roughly every two seconds.

At 32 °C and 55% relative humidity, the Serial Monitor shows this line.

```text
Temp:32.0C | Hum:55.0% | PWM:158 | Fan:MED  61%
```

The sketch averages two temperature calls 500 ms apart. The [DHT library](https://github.com/adafruit/DHT-sensor-library/blob/master/DHT.cpp) can reuse a reading for two seconds, so both calls can return the same sample.

## Adjust the controller

Edit the constants near the top of the sketch, then upload it again.

- **Temperature thresholds** — Keep `TEMP_LOW`, `TEMP_MED`, `TEMP_HIGH` and `TEMP_MAX` in increasing order. The defaults are 25, 30, 35 and 45 °C.
- **Pins** — Change `DHT_PIN` or `FAN_PIN` to match your wiring. Use a PWM-capable fan pin. If you move the sensor, update the fixed `CHECK PIN 4` message too.
- **Display** — Replace `0x27` in `LiquidCrystal_I2C lcd(0x27, 16, 2)` if your LCD backpack uses another address.

## Troubleshooting

| Symptom | What to check |
| --- | --- |
| LCD lights up but stays blank | Adjust the contrast trim, then confirm the I²C address and SDA/SCL connections. |
| Compiler rejects `lcd.init()` | Check which library provides `LiquidCrystal_I2C.h`. Select the version in the table above. |
| Repeated sensor errors | Check D4, sensor power, ground, the DATA pull-up and the selected DHT type. |
| Fan stays still in `LOW` | Check the driver and supply. If the fan starts only at higher duty, raise the lower PWM limit of 80 in the first `map()` call and retest from rest. |

## Compile without a board

With [Arduino CLI](https://docs.arduino.cc/arduino-cli/installation/) installed, run these commands from the repository root.

```sh
arduino-cli core update-index
arduino-cli lib update-index
arduino-cli compile --profile uno TemperatureControlledFan
```

The [Uno profile](TemperatureControlledFan/sketch.yaml) pins the board core and library versions. The first build downloads the dependencies. The [GitHub Actions workflow](.github/workflows/compile.yml) runs the same build when the sketch or workflow changes.
