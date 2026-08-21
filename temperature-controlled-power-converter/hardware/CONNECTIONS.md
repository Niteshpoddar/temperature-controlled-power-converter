# Hardware Connections

## LM35

| LM35 pin | Connection |
|---|---|
| +Vs | Arduino 5 V |
| Vout | Arduino A0 |
| GND | Common GND |

The LM35 is used because the earlier temperature-controlled fan project used an analog LM35 sensing path.

## Voltage feedback

```text
Converter VOUT ---- R_TOP 30k ----+---- Arduino A1
                                  |
                              R_BOTTOM 10k
                                  |
                                 GND
```

All grounds must share a valid reference where the design requires it. Do not allow A1 to exceed the MCU ADC input rating.

## PWM / MOSFET interface

```text
Arduino D9 (OC1A PWM)
        |
        v
MOSFET Gate Driver
        |
        v
Power MOSFET(s)
        |
        v
Buck/Boost Power Stage
```

Do not treat the Arduino pin as a high-current gate driver. Gate-drive requirements depend on MOSFET gate charge, switching frequency and converter topology.

## Thermal actuators

- D3 -> heater relay input
- D2 -> fan/cooler relay input
- Use relay modules/transistor drivers with flyback protection as appropriate.

## Buttons

- D7 -> UP button to GND (`INPUT_PULLUP`)
- D8 -> DOWN button to GND (`INPUT_PULLUP`)

## LCD

Typical Arduino Uno I2C connections:

- SDA -> A4
- SCL -> A5
- VCC -> 5 V
- GND -> GND
