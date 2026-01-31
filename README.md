# Heltec V3 Mesh Pinger
This is an example project demonstrating how to use the [MTSimpleBroadcast](https://github.com/jrddupont/MTSimpleBroadcast) library to broadcast messages over the Meshtastic network using a Seeed Studio Xiao NRF52480.

## Example Usage
### Environment
Running on a [Xiao NRF52480](https://www.seeedstudio.com/Seeed-XIAO-BLE-nRF52840-p-5201.html) with a [Waveshare Core1262](https://www.amazon.com/dp/B09LV2W64R).  
Make sure you have an antenna connected *before* powering it on, as operating without an antenna can damage the radio.
  
Requires these libraries:
* jgromes/RadioLib
* rweather/Crypto
* densaugeo/base64  

### Wiring
Waveshare Core1262 <-> Xiao NRF52480

Core1262 Pin      | Xiao Pin
------------------|----------------
VCC               | 3V3(OUT)
GND               | GND
MISO              | D9
MOSI              | D10
SCK               | D8
CS                | D7
DIO1 (IRQ)        | D6
RESET             | D5
BUSY              | D4