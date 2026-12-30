# Automatic Temperature-Based Fan Speed Control (Arduino UNO + Tinkercad)

Minor project for the **Embedded Systems Job Bridge Program (Week 2)** using an Arduino UNO, TMP36 analog temperature sensor, PN2222 NPN low-side PWM driver, 1N4007 flyback diode, and a separate 5 V DC motor supply.

- **Tinkercad Simulation:** https://www.tinkercad.com/things/0Kbrj1VYQoo-automatic-temperature-based-fan-speed-control
- **Source Code:** [src/code.c](src/code.c)

## Control Thresholds & PWM Behavior

| Temperature Range | PWM Value (`analogWrite` on D9) | Fan State |
| :--- | :---: | :--- |
| Below `25 °C` | `0` | OFF |
| `25 °C` to below `35 °C` | `150` | Medium speed |
| `35 °C` and above | `255` | Full speed |

## Circuit & Safety Notes

- **TMP36:** `+Vs` → UNO `5V`, `Vout` → UNO `A0`, `GND` → Common `GND`
- **PWM Drive:** UNO `D9` → `1 kΩ` resistor → PN2222 **Base**
- **Low-Side Switch (PN2222):** **Emitter** → Common `GND`, **Collector** → DC Motor negative
- **Flyback Protection (1N4007):** **Cathode** (banded end) → External `+5V` / Motor positive; **Anode** → Collector / Motor negative
- **Common Ground:** External 5 V supply negative tied to UNO `GND` (never power the motor directly from an Arduino GPIO pin)

## How PWM Controls Motor Speed

Pulse-Width Modulation (PWM) switches digital pin `D9` between `0 V` and `5 V` at a fixed frequency. Changing the duty cycle (`0/255`, `150/255`, `255/255`) varies the average power delivered to the DC motor through the PN2222 transistor, adjusting rotational speed while keeping peak voltage logic-compatible.

## Serial Monitor Verification (9600 baud, 500 ms interval)

| Test Condition | Observed Output | Screenshot |
| :--- | :--- | :--- |
| Low temperature | `temperature = 20.87 C`, `pwm = 0` | ![20.87 C OFF](assets/serial_20C_pwm0.png) |
| Medium temperature | `temperature = 30.16 C`, `pwm = 150` | ![30.16 C Medium](assets/serial_30C_pwm150.png) |
| High temperature | `temperature = 40.91 C`, `pwm = 255` | ![40.91 C Full Speed](assets/serial_40C_pwm255.png) |
