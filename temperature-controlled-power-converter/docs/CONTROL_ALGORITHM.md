# Control Algorithm

## 1. Temperature measurement

The LM35 output is sampled on A0 and averaged. With a 5 V ADC reference:

```text
Vlm35 = ADC × 5.0 / 1023
Temperature(°C) = Vlm35 × 100
```

## 2. Thermal control

A small hysteresis band reduces relay chatter.

```text
if T < setpoint - 0.5°C:
    heater = ON
    cooler = OFF
else if T > setpoint + 0.5°C:
    heater = OFF
    cooler = ON
else:
    heater = OFF
    cooler = OFF
```

## 3. Output-voltage measurement

The converter output is scaled by a 30 kΩ / 10 kΩ divider before A1.

```text
Vadc = ADC × 5.0 / 1023
Vout = Vadc × 4
```

## 4. Voltage PI loop

```text
error = targetVoltage - outputVoltage
integral += error × dt
correction = Kp × error + Ki × integral
pwmDuty = clamp(pwmDuty + correction)
```

The integral term is clamped to reduce windup.

## 5. PWM generation

Timer1 is configured for 8-bit Fast PWM, no prescaler:

```text
PWM frequency ≈ 16 MHz / 256 = 62.5 kHz
```

The duty command is written to `OCR1A` on Arduino Uno/Nano pin D9.

## 6. Important topology note

The controller assumes that increasing duty cycle increases converter output. This is true for common buck and boost operating regions, but a real non-inverting buck-boost design can require multiple coordinated gate signals and mode-dependent control. The external power-stage design must determine the final gate-drive strategy.
