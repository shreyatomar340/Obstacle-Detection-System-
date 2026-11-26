# Obstacle Detection System

Team: Shreya Tomar & Shivangi Sharma | MITS Gwalior

## About the Project
This system measures distance using an Ultrasonic Sensor and gives alerts using LEDs and a Buzzer in 4 different zones.

## Zones
- SAFE - More than 50cm - GREEN LED ON
- CAUTION - 20 to 50cm - BLUE LED ON
- WARNING - 10 to 20cm - ORANGE LED ON
- DANGER - 0 to 10cm - RED LED ON + Buzzer ON

## Important Note
Yellow LED was not available in the shop, so Blue LED is used for the CAUTION zone (20-50cm) on Pin 3.

## Components Used
Arduino UNO, HC-SR04 Ultrasonic Sensor, LEDs (Green, Blue, Orange, Red), Buzzer, Breadboard, 9V Battery for Mobile Unit

## Code File
sketch_oct29b.ino - Final Code with FSM (Finite State Machine)
