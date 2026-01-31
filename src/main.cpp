#include <Arduino.h>
#include <MTSimpleBroadcast.hpp>

// seeed studio nrf52840 SPI pins
// Not actually needed, already defined by SPI library
// #define PIN_SCK D8
// #define PIN_MOSI D10
// #define PIN_MISO D9

// Chip Select for LoRa module
#define PIN_CS D7

// LoRa
#define PIN_IRQ D6 // DIO1
#define PIN_RST D5
#define PIN_BUSY D4 // Sometimes called GPIO or DIO2

// MediumFast Meshtastic Config
LoraConfig lora_config_mt = {
    /*.frequency = */ 913.125,  // config
    /*.bandwidth = */ 250,      // config
    /*.spreading_factor = */ 9, // config
    /*.coding_rate = */ 5,      // config
    /*.sync_word = */ 0x2B,
    /*.preamble_length = */ 16,
    /*.output_power = */ 22, // config
    /*.tcxo_voltage = */ 1.8,
    /*.use_regulator_ldo = */ false,
}; //

MTSimpleBroadcast mtsb;

void setup() {

    // Serial for debug output
    Serial.begin(115200);
    while (!Serial) {
    }

    Serial.println("Meshtastic Simple Broadcast Test");

    // Initialize SPI
    SPI.begin();

    // Make sure that this pin is unconnected and floating
    randomSeed(analogRead(A0));

    // Initialize Radio
    mtsb.RadioInit(SPI, PIN_CS, PIN_IRQ, PIN_RST, PIN_BUSY, lora_config_mt);
    mtsb.setSendHopLimit(2);

    // Configure Node Info
    uint32_t node_id = 0xABBABAAB;
    std::string short_name = "nrft";
    std::string long_name = "nrf52_test";
    uint8_t hardware_model = 44;
    MTHelpers::NodeInfoBuilder(mtsb.getMyNodeInfo(), node_id, short_name, long_name, hardware_model);

    // Define Channel
    MTSB_ChannelEntry channel("MediumFast", "AQ==");

    // Broadcast Node Info
    Serial.println("Broadcasting Node Info...");
    mtsb.broadcastMyNodeInfo(channel);
    delay(500);

    // Broadcast Text Message
    Serial.println("Broadcasting Text Message...");
    std::string test_msg = "Hello World!";
    mtsb.broadcastTextMessage(test_msg, channel);
    delay(500);

    Serial.println("Entering low power mode...");
    delay(100);
    SPI.end();
    Serial.end();

    sd_power_system_off();
}

void loop() {}
