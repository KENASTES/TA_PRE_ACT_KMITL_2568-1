#include <Wire.h>
#include <Adafruit_NeoPixel.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "DHT.h"

#define SW1_PIN 35
#define SW2_PIN 2
#define SW3_PIN 0

#define LED_PIN 23
#define LDR_PIN 36
#define POT_PIN 39
#define OPTO_PIN 34
#define BUZZER_PIN 33
#define IR_PIN 25
#define RELAY1_PIN 14
#define RELAY2_PIN 12
#define DHT_PIN 32
#define MAX_DIR_PIN 5
#define MAX_IN_PIN 17
#define MAX_OUT_PIN 16
#define MOTOR_1A_PIN 19
#define MOTOR_1B_PIN 18
#define MOTOR_2A_PIN 27
#define MOTOR_2B_PIN 26

#define mode_limit 9

#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 64 // OLED display height, in pixels

// Declaration for an SSD1306 display connected to I2C (SDA, SCL pins)
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
Adafruit_NeoPixel pixels(3, LED_PIN, NEO_GRB + NEO_KHZ800); // 2 LED
DHT dht(DHT_PIN, DHT11);

unsigned int demo_mode = 0; // 0-> Start // 1->RGB

int but_1_last_state = HIGH;
int but_2_last_state = HIGH;
int but_3_last_state = HIGH;
int but_1_state = HIGH;
int but_2_state = HIGH;
int but_3_state = HIGH;
char last_get_char = '0';

int rgb[3][4] = {{0, 0, 0, 0}, {0, 0, 0, 0}};

int last_demo_state = HIGH;
int color_diff = 0;

int rgb_select = 0;
int buzzer_freq = 2000;
int motor_freq = 800;
int relay1_state = 0;
int relay2_state = 0;
int opto_state = 0;

int motor_select = 0;
int motor_value[2] = {0, 0};

unsigned char tmp_counter = 0;
unsigned char last_tmp_counter = 0;
unsigned long last_press_time = 0;

void setup() {
  // put your setup code here, to run once:

}

void loop() {

  tone(BUZZER_PIN, 4000);
  delay(1000);
  noTone(BUZZER_PIN);
  delay(2000);

}
