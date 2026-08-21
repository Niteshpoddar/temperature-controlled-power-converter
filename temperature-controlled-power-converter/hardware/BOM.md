# Bill of Materials / Reference Components

## Components supported by the original Design Lab projects

| Part | Purpose |
|---|---|
| Arduino Uno R3 | Embedded controller |
| LM35 | Analog temperature sensor |
| Relay module | Heater/fan switching |
| DC fan | Cooling actuator |
| Heating element | Heating actuator |
| I2C LCD | User interface |
| Push buttons | Temperature setpoint adjustment |
| 10 kΩ resistors / potentiometer | Biasing / threshold circuitry |
| 5 V and 12 V supplies | Logic and actuator power |

## Components required for the extended power-converter controller

| Part | Purpose |
|---|---|
| Power MOSFET(s) | High-frequency switching |
| MOSFET gate driver | Fast, safe gate drive |
| Inductor(s) | Energy storage |
| Diode or synchronous MOSFET(s) | Converter current path |
| Output capacitor(s) | Output filtering |
| 30 kΩ + 10 kΩ divider | Output-voltage feedback |
| Current-limiting/protection parts | Hardware safety |

Exact power-stage component values depend on input-voltage range, output voltage, load current, switching frequency and topology. They are intentionally not invented here.
