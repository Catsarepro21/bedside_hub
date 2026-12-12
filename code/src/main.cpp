#include <Arduino.h>
#include <WiFi.h>
#include <time.h>
#include <driver/i2s.h>
#include <LovyanGFX.hpp>
#include <NeoPixelBus.h>
#include <ELECHOUSE_CC1101_SRC_DRV.h>
#include "pins.h"

const char* SSID = "Rehan's Bedroom"
const char* PASS = "drowssap"

class HubDisplay : public lgfx::LGFX_Device {
    lgfx::Panel_ST7789 _p; lgfx::Bus_SPI _b; lgfx::Light_PWM _l;
public:
HubDisplay() {
    auto b = _b.config(); b.spi_host = SPI2_HOST; b.freq_write = 40000000;
    b.pin_sclk = PIN_TFT_SCLK; b.pin_mosi = PIN_TFT_MOSI; b.pin_dc = PIN_TFT_DC;
_b.config(b); _p.setBus(&_b);
    auto p = _p.config(); p.pin_cs = PIN_TFT_CS; p.pin_rst = PIN_TFT_RST;
        p.panel_width = 240; p.panel_height = 320; p.invert = true;
            _p.config(p);
                auto l = _l.config(); l.pin_bl = PIN_TFT_BL; _l.config(l); _p.setLight(&_l);
                    setPanel(&_p);
                      }
                  };

              HubDisplay tft;
              NeoPixelBus<NeoGrbwFeature, NeoEsp32Rmt0Ws2812xMethod> strip(LED_COUNT, PIN_LED_DATA);

              volatile int encDelta = 0;
              uint8_t bright = 60;
              bool haloOn = true, nightMode = false, rfOk = false;

              void IRAM_ATTR onEnc() { encDelta += digitalRead(PIN_ENC_B) ? 1 : -1; }

              void updateLeds() {
                    uint8_t v = (haloOn && !nightMode) ? bright : 0;
                      for (uint16_t i = 0; i < LED_COUNT; i++) strip.SetPixelColor(i, RgbwColor(0, 0, 0, v));
                        strip.Show();
                          tft.setBrightness(nightMode ? 20 : 200);
                          }

                      void setup() {
                            Serial.begin(115200);
                              for (int p : {PIN_ENC_A, PIN_ENC_B, PIN_ENC_SW, PIN_KEY_1, PIN_KEY_2, PIN_KEY_3})
                                  pinMode(p, INPUT_PULLUP);
                                    pinMode(PIN_AMP_SD, OUTPUT); digitalWrite(PIN_AMP_SD, HIGH);
                                      attachInterrupt(digitalPinToInterrupt(PIN_ENC_A), onEnc, RISING);

                                        tft.init(); tft.setRotation(1);
                                          strip.Begin(); updateLeds();

                                            ELECHOUSE_cc1101.setSpiPin(PIN_RF_SCK, PIN_RF_MISO, PIN_RF_MOSI, PIN_RF_CSN);
                                              if ((rfOk = ELECHOUSE_cc1101.getCC1101())) {
                                                      ELECHOUSE_cc1101.Init(); ELECHOUSE_cc1101.setMHZ(433.92);
                                                        }

                                                      i2s_config_t cfg = { (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_TX), 16000,
                                                              I2S_BITS_PER_SAMPLE_16BIT, I2S_CHANNEL_FMT_ONLY_LEFT,
                                                                  I2S_COMM_FORMAT_STAND_I2S, ESP_INTR_FLAG_LEVEL1, 4, 256, false, true };
                                                                    i2s_pin_config_t pins = { PIN_AMP_BCLK, PIN_AMP_LRC, PIN_AMP_DIN, I2S_PIN_NO_CHANGE };
                                                                      i2s_driver_install(I2S_NUM_0, &cfg, 0, nullptr);
                                                                        i2s_set_pin(I2S_NUM_0, &pins);

                                                                          WiFi.begin(SSID, PASS);
                                                                            configTzTime("EST5EDT,M3.2.0,M11.1.0", "pool.ntp.org");
                                                                            }

                                                                        void loop() {
                                                                              static uint32_t lastBtn = 0, lastUi = 0;
                                                                                if (encDelta) {
                                                                                        bright = constrain((int)bright + encDelta * 8, 0, 110);
                                                                                            encDelta = 0; updateLeds();
                                                                                              }
                                                                                            if (millis() - lastBtn > 220) {
                                                                                                    if (!digitalRead(PIN_KEY_1) || !digitalRead(PIN_ENC_SW)) { haloOn = !haloOn; updateLeds(); lastBtn = millis(); }
                                                                                                        else if (!digitalRead(PIN_KEY_2) && rfOk) { byte p[] = {0xAA, 0x55}; ELECHOUSE_cc1101.SendData(p, 2); lastBtn = millis(); }
                                                                                                        else if (!digitalRead(PIN_KEY_3)) { nightMode = !nightMode; updateLeds(); lastBtn = millis(); }
                                                                                                    }
                                                                                                    if(millis() - lastUI >1000) {
                                                                                                        struct tm t; char buf[16] = "--:--";
                                                                                                        if(getLocalTime(&t, 10)) strftime(buf, sizeof(buf), "%I:%M", &t);
                                                                                                        tft.fillScreen(TFT_BLACK; tft.setTextSize(3); tft.setCursor(20,40);
                                                                                                        tft.printf("%s\nHalo:%s %d\nRF::%s". buf, haloOn ? "ON" : "OFF", bright, rfOk ? "OK" : "--");
                                                                                                        lastUi = millis();
                                                                                                    }
                                                                                                }