# MiniRobot

Robot #1 in my 2026 One Robot per Quarter Challenge

A small robot for your desk.

This project is based on the Mini Mochi Robot by Nick Bild.
https://www.hackster.io/news/this-tiny-robot-wants-to-live-on-your-desk-ed7931a13f5a

## Hardware

The main change from Nick Bild's project is the use of a Seeeduino XIAO ESP32-C6 instead of a Wemos D1 Mini. Main motivations were:

* The ESP32-C6 is a more modern, powerful, and flexible microcontroller than the ESP8266 used in the D1 Mini.
* The XIAO includes battery support, including charging. Alas, it does not generate 5V from the battery, so I included a boost regulator. I also found that the boost regulator interferes with battery charging and replaced the simple on/off switch with two (the best option was a DP3T, which I did not have on hand).
* The XIAO ESP32-C6 includes a chip antenna, while the other XIAO ESP32 models use an external antenna.

The full list of components is:

* XIAO ESP32-C6
* SG90 Servo Motor
* OLED 128x64 display with an SSD1306 controller and I^2^C interface
* Sound Sensor Module
* TTP223 Touch Sensor
* Adjustable ~~XL6009~~ MT3608 Boost Regulator
* Li-ion battery
* A two-pole three-throw (DP3T) switch (or you can use two normal SPDT switches, as I did). 

At first I used a XL6009 boot regulator to convert the battery voltage to 5V. It worked for a time, but later outputted more than 30V, damaging the servo. It was replace by a MT3608 booster regulator. I tried to power the booster from the 3.3V output of the XIAO, but it could not power the servo.

Using the two power switches:

* For normal (battery power) operation, turn both switches on.
* For charging, turn on the main switch, turn off the servo switch, and power the XIAO through the USB connector. 

*The content of the Hardware directory is a guideline for the connections, not a precise schematic.*

Fitizing was originally used to generate the MiniRobo_bb.png. Due to component issues, this image was manually edited later. Some points of notice:

* The XIAO part does not have the connections for the battery.
* The battery part has a very poor choice of connection points.
* The pinout of the display does not match the one I used.

So take the time to check your particular components and adjust the wiring accordingly.

## Software

In the SoundDetector directory is the simple sketch I used to adjust the sound sensor.

The Original directory has the software from the Mini Mochi Robot by Nick Bild.

My adaptation of the original software is in the MiniRobot directory. It includes a "Test Mode" that is activated when the program is started with the touch sensor "pressed".

## Case

I decided to house the parts in a laser-cut MDF box.

The basic case was generated using https://www.makercase.com/basicBox. The resulting svg was edited with Inkscape to add holes.

I hadn't realized I would need a boost regulator and a DP3T switch when I designed the case, so things are a little cramped inside. Also, I designed the case for 2mm MDF, but ended up using 2.5 mm MDF.

I recommend you design your own case a little bigger and with the right material thickness.

## Assembly Notes

I used a combination of hot glue, superglue (Cyanoacrylate), and double-face tape to secure the boards to the box and its parts.

Adjust the regulator and the sound sensor before fixing them.  

I made the interconnections with wires soldered directly to the boards, to make the assembly more compact. When connecting the battery, take care not to short it!

## Ideas for enhancements

*Note: From a programming viewpoint, you can change the XIAO ESP32-C6 for other ESP32 boards.*

The ESP32-C6 support for multiple RF protocols (WiFi, BLE, 802.15.4) suggests some software enhancements:

* Control the robot through a web page hosted in the microcontroller.
* Connect to the Internet and present the current date, time, and weather.
* Detect the presence of smartphones (through BLE) and respond to them.

On the hardware side, we can:

* Monitor the battery voltage (this requires an external voltage divider connected to an analog input, as described in the XIAO documentation).
* Add sound output. This can be as simple as connecting a buzzer (through a transistor) or as sophisticated as connecting an MP3 module using a serial port.

## Final Thoughts

I am not really happy with the XIAO plus 5V booster regulator plus Servo combination. If I ever redo this project, I will try a LIPO Charger/Booster with 5V output with an ESP32-C3 or C6 mini board.

I would also redesign the box to have a little more space and easier access to the inside. Fixing the XIAO and switches with hot glue did not work well. 
