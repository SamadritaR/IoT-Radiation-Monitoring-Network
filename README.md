# IoT Radiation Monitoring Network

A wireless sensor node that watches the environment around a nuclear power plant for the early signs of a radiation leak, so workers can check conditions without walking into the area.

Final year Electronics and Communication Engineering project, R.R. Institute of Technology (VTU).

## The problem

Geiger counters and sodium iodide meters only tell you about radiation when someone stands next to them. Field workers get exposed, and there is no alert when a leak starts. A leak also changes the air around it: temperature, humidity, pressure, sound and gas levels shift. Tracking those parameters continuously gives an early warning from a distance.

## How it works

![Block diagram](images/block_diagram.png)

* **Edge device:** a NodeMCU microcontroller reads 4 sensors: DHT11 (temperature and humidity), BMP280 (pressure), a gas sensor and a sound sensor.
* **Local display:** live readings show on a 16x2 LCD.
* **Alerts:** when a reading crosses its threshold (for example temperature above 30 C, humidity above 60%, gas level above 800), a buzzer sounds and a SIM800 GSM module sends an SMS to the authorized person.
* **Cloud:** sensor data goes to the ThingSpeak IoT platform, where it is stored and only authorized users can log in to view it.
* **Loop:** the firmware repeats the read, check, alert and upload cycle continuously.

![Flowchart](images/flowchart.png)

## Firmware

[`firmware/environment/environment.ino`](firmware/environment/environment.ino) is the NodeMCU sketch written in Embedded C in the Arduino IDE. It uses the Adafruit BMP280, DHT and LiquidCrystal libraries and drives the SIM800 module with AT commands.

The sketch here was transcribed from the project presentation. The alert phone number is a placeholder.

## Prototype and test

![Prototype](images/prototype.png)

The working prototype was tested with live readings and triggered alerts for high air pressure and high humidity on the LCD.

![Execution](images/execution.png)

## Stack

NodeMCU, Embedded C, Arduino IDE, DHT11, BMP280, gas sensor, sound sensor, SIM800 GSM, 16x2 LCD, ThingSpeak
