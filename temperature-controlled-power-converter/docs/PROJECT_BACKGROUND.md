# Project Background

This repository combines ideas from the final two projects in the Design Lab report.

## Project 1 — Temperature-Controlled Fan

The documented system used:

- LM35 temperature sensor
- LM393 comparator
- 10 kΩ potentiometer/reference divider
- L293D motor driver
- 5 V logic supply
- 12 V motor supply
- DC motor/fan

The LM35 produced a temperature-dependent analog voltage, the comparator detected a threshold, and the L293D drove the motor when cooling was required. The report also identified PWM-based motor-speed control as future scope.

## Project 2 — Temperature Controlled Airflow System

The documented Arduino system used:

- Arduino Uno R3
- DHT11 temperature sensor
- 2-channel relay module
- 12 V fan and heating element
- UP/DOWN push buttons
- I2C LCD
- Bounce2 button debouncing

It implemented closed-loop ON/OFF thermal control: temperature was compared with a user-adjustable setpoint; the fan was activated above the setpoint and the heater below it.

## Repository extension

The current firmware intentionally takes the analog LM35 sensor concept from Project 1 and the Arduino/UI/closed-loop architecture from Project 2, then extends them with:

- high-frequency PWM output
- external MOSFET-driver interface
- resistor-divider ADC output-voltage sensing
- PI voltage regulation

This extension is suitable for demonstrating embedded control architecture, but physical buck/boost validation requires a specific converter topology and hardware test data.
