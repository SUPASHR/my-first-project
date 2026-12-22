# Smart Water Management System

Arduino-based water tank monitoring and automatic pump control using an ultrasonic sensor, relay module, and 16x2 I2C LCD.

## Pin Connections
- **Ultrasonic Trig:** Pin 9
- **Ultrasonic Echo:** Pin 10
- **Relay (Pump):** Pin 7
- **I2C LCD (16x2):** Address `0x27`

## Calibration
- **Empty distance:** 30.0 cm
- **Full distance:** 5.0 cm

## Required Libraries
- `Wire` (built-in)
- `LiquidCrystal_I2C`
-
