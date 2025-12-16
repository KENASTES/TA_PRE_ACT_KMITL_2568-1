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
  Serial.begin(115200);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { // Address 0x3D for 128x64
    Serial.println(F("SSD1306 allocation failed"));
    for (;;); // Don't proceed, loop forever
  }
  delay(1000);

  display.clearDisplay();
  display.setTextSize(1);             // Normal 1:1 pixel scale
  display.setTextColor(SSD1306_WHITE);        // Draw white text
  display.setCursor(0, 0);            // Start at top-left corner

  display.println(F("Hello, Haruhi!"));
  display.println(F("initializing..."));

  Serial2.begin(9600, SERIAL_8N1, 16, 17);

  pinMode(SW1_PIN, INPUT_PULLUP);
  pinMode(SW2_PIN, INPUT_PULLUP);
  pinMode(SW3_PIN, INPUT_PULLUP);

  pinMode(OPTO_PIN, INPUT);

  pinMode(POT_PIN, INPUT);
  pinMode(LDR_PIN, INPUT);

  pinMode(RELAY1_PIN, OUTPUT);
  digitalWrite(RELAY1_PIN, LOW);
  pinMode(RELAY2_PIN, OUTPUT);
  digitalWrite(RELAY2_PIN, LOW);
  pinMode(LED_PIN, OUTPUT);

  pinMode(MAX_DIR_PIN, OUTPUT);
  digitalWrite(MAX_DIR_PIN, LOW);

  pinMode(BUZZER_PIN, OUTPUT);

  pixels.begin();
  pixels.clear();

  ledcAttachPin(BUZZER_PIN, 1);
  ledcSetup(1, buzzer_freq, 8);
  ledcWrite(1, 0);

  ledcAttachPin(MOTOR_1A_PIN, 2);
  ledcSetup(2, motor_freq, 8);
  ledcWrite(2, 0);

  ledcAttachPin(MOTOR_1B_PIN, 3);
  ledcSetup(3, motor_freq, 8);
  ledcWrite(3, 0);

  ledcAttachPin(MOTOR_2A_PIN, 4);
  ledcSetup(4, motor_freq, 8);
  ledcWrite(4, 0);

  ledcAttachPin(MOTOR_2B_PIN, 5);
  ledcSetup(5, motor_freq, 8);
  ledcWrite(5, 0);

  dht.begin();

  pixels.setPixelColor(0, pixels.Color(0, 0, 0));
  pixels.setPixelColor(1, pixels.Color(0, 0, 0));
  pixels.show();
  pixels.show();

  display.display();
  delay(2000);
  but_1_last_state = but_1_state;
  but_2_last_state = but_2_state;
  but_3_last_state = but_3_state;

}

void loop() {
  but_1_state = digitalRead(SW1_PIN);
  Serial.println(SW1_PIN);
  but_2_state = digitalRead(SW2_PIN);
  Serial.println(SW2_PIN);
  but_3_state = digitalRead(SW3_PIN);
  Serial.println(SW3_PIN);


  if (but_1_state != but_1_last_state && but_1_state == LOW) {
    last_press_time = millis();
  }

  if (but_1_state == LOW && (millis() - last_press_time) > 1500) { // HOLD
    last_press_time = millis();
    demo_mode++;
    if (demo_mode > mode_limit) {
      demo_mode = 0;
    }
  }

  if (but_2_state != but_2_last_state && but_2_state == LOW) {
    tmp_counter++;
  }

  if (but_3_state != but_3_last_state && but_3_state == LOW) {
    tmp_counter--;
  }

  // display
  if (demo_mode == 0) { // default
    display.clearDisplay();
    display.setCursor(0, 0); // Start at top-left corner
    display.println(F("IIOTV2 DEV Board EX"));
    display.println(F("Demo 1 : Display"));
    display.print(F("Char(a-z) -> "));
    int num = tmp_counter;
    if (num < 0) num = -num;
    if (num > 26) num = num % 26;
    display.printf("%c" , 'a' + (num % 26));
    display.setCursor(0, 64 - 27);
    display.print(F("HOLD SW1 1 SEC to GO!"));

    display.setCursor(0, 64 - 9);
    display.print(F("SW2:UP SW3:DOWN"));
    display.display();
  }
  else if (demo_mode == 1) { // RGB 1

    // rgb select => rgb1[r] , rgb1[g] , rgb1[b] , rgb2[r] , rgb2[g] , rgb2[b]
    if (but_1_last_state != but_1_state && but_1_state == LOW) {
      rgb_select++;
      if (rgb_select > 5) rgb_select = 0;
    }

    if (last_tmp_counter != tmp_counter) {

      rgb[rgb_select / 3][rgb_select % 3] += (last_tmp_counter - tmp_counter) * 5;
      if (rgb[rgb_select / 3][rgb_select % 3] < 0) rgb[rgb_select / 3][rgb_select % 3] = 0;
      if (rgb[rgb_select / 3][rgb_select % 3] > 255) rgb[rgb_select / 3][rgb_select % 3] = 255;

      // update if value changed
      pixels.setPixelColor(0, pixels.Color(rgb[0][0], rgb[0][1], rgb[0][2]));
      pixels.setPixelColor(1, pixels.Color(rgb[1][0], rgb[1][1], rgb[1][2]));
      pixels.show();
      pixels.show();
    }

    display.clearDisplay();

    display.drawLine( (rgb_select / 3) * 50 , 28 + (rgb_select % 3) * 10 , 38 + (rgb_select / 3) * 50 , 28 + (rgb_select % 3) * 10 , SSD1306_WHITE );

    display.setCursor(0, 0);
    display.println(F("IIOTV2 DEV Board EX"));
    display.println(F("Demo 2 : LED RGB"));
    display.setCursor(0, 20);
    display.print(F("R1 : "));
    display.print(rgb[0][0]);
    display.println("");
    display.setCursor(0, 30);
    display.print(F("G1 : "));
    display.print(rgb[0][1]);
    display.println("");
    display.setCursor(0, 40);
    display.print(F("B1 : "));
    display.print(rgb[0][2]);
    display.println("");

    display.setCursor(50, 20);
    display.print(F("R2 : "));
    display.print(rgb[1][0]);
    display.println("");
    display.setCursor(50, 30);
    display.print(F("G2 : "));
    display.print(rgb[1][1]);
    display.println("");
    display.setCursor(50, 40);
    display.print(F("B2 : "));
    display.print(rgb[1][2]);
    display.println("");

    display.setCursor(0, 64 - 9);
    display.print(F("SW1:Selcet SW2&3:Col"));
    display.display();

  }
  else if (demo_mode == 2) { // Buzzer

    pixels.setPixelColor(0, pixels.Color(0, 0, 0));
    pixels.setPixelColor(1, pixels.Color(0, 0, 0));
    pixels.show();
    pixels.show();

    display.clearDisplay();
    display.setCursor(0, 0);
    display.println(F("IIOTV2 DEV Board EX"));
    display.println(F("Demo 3 : BUZZER"));

    if (last_tmp_counter != tmp_counter) {
      buzzer_freq += (last_tmp_counter - tmp_counter) * 25;
      if (buzzer_freq > 5000) buzzer_freq = 5000;
      if (buzzer_freq < 100) buzzer_freq = 100;
    }

    if (but_1_last_state != but_1_state && but_1_state == LOW) {
      ledcSetup(1, buzzer_freq, 8);
      ledcWrite(1, 128);
    }
    if (but_1_last_state != but_1_state && but_1_state == HIGH) {
      ledcWrite(1, 0);
    }

    tone(BUZZER_PIN, buzzer_freq);
    delay(1000);
    noTone(BUZZER_PIN);

    display.setCursor(0, 20);
    display.print(F("Frequency : "));
    display.print(buzzer_freq);

    display.setCursor(0, 64 - 9);
    display.print(F("SW1:PLAY"));
    display.setCursor(0, 64 - 19);
    display.print(F("SW2:Up  SW3:Down"));
    display.display();
  }
  else if (demo_mode == 3) { // Relay
    ledcWrite(1, 0);

    display.clearDisplay();
    display.setCursor(0, 0);
    display.println(F("IIOTV2 DEV Board EX"));
    display.println(F("Demo 4 : RELAY"));

    if (but_2_last_state != but_2_state && but_2_state == LOW) {
      relay1_state = 1;
    }
    if (but_2_last_state != but_2_state && but_2_state == HIGH) {
      relay1_state = 0;
    }
    if (but_3_last_state != but_3_state && but_3_state == LOW) {
      relay2_state = 1;
    }
    if (but_3_last_state != but_3_state && but_3_state == HIGH) {
      relay2_state = 0;
    }

    display.setCursor(0, 20);
    display.print(F("RELAY1 State:"));
    if (relay1_state == 1) {
      display.print(F("Active"));
      digitalWrite(RELAY1_PIN, HIGH);
    }
    else if (relay1_state == 0) {
      display.print(F("Inactive"));
      digitalWrite(RELAY1_PIN, LOW);
    }

    display.setCursor(0, 30);
    display.print(F("RELAY2 State:"));
    if (relay2_state == 1) {
      display.print(F("Active"));
      digitalWrite(RELAY2_PIN, HIGH);
    }
    else if (relay2_state == 0) {
      display.print(F("Inactive"));
      digitalWrite(RELAY2_PIN, LOW);
    }

    display.setCursor(0, 64 - 9);
    display.print(F("SW2:RELAY1 SW3:RELAY2"));
    display.display();

  }
  else if (demo_mode == 4) { // OPTO
    digitalWrite(RELAY2_PIN, LOW);
    digitalWrite(RELAY1_PIN, LOW);

    display.clearDisplay();
    display.setCursor(0, 0);
    display.println(F("IIOTV2 Board Example"));
    display.println(F("Demo 5 : OPTO"));

    opto_state = digitalRead(OPTO_PIN);

    display.setCursor(0, 20);
    display.print(F("OPTO State : "));
    if (opto_state == LOW) {
      display.print(F("HIGH"));
    }
    else {
      display.print(F("LOW"));
    }

    display.setCursor(0, 64 - 9);
    display.print(F("HOLD SW1:Next"));
    display.display();
  }
  else if (demo_mode == 5) { // LDR & IR & POT
    display.clearDisplay();
    display.setCursor(0, 0);
    display.println(F("IIOTV2 Board Example"));
    display.println(F("Demo 6 : ANALOG"));

    int ldr_value = analogRead(LDR_PIN);
    int pot_value = analogRead(POT_PIN);

    display.setCursor(0, 20);
    display.print(F("LDR  : "));
    display.print(ldr_value);

    pinMode(IR_PIN, OUTPUT); // charge
    digitalWrite(IR_PIN, HIGH);
    delay(1);
    digitalWrite(IR_PIN, LOW);
    pinMode(IR_PIN, INPUT); // charge
    int start_milis = millis();
    while (millis() - start_milis < 100 && digitalRead(IR_PIN) == HIGH);
    int ir_value = millis() - start_milis;

    display.setCursor(0, 30);
    display.print(F("IR  : "));
    display.print(ir_value);

    display.setCursor(0, 40);
    display.print(F("POT  : "));
    display.print(pot_value);

    if (but_1_last_state != but_1_state && but_1_state == LOW) {
      pixels.setPixelColor(1, 100, 0, 0);
      pixels.show();
    }
    if (but_1_last_state != but_1_state && but_1_state == HIGH) {
      pixels.setPixelColor(1, 0, 0, 0);
      pixels.show();
    }

    display.setCursor(0, 64 - 9);
    display.print(F("SW1:Flash"));
    display.display();
  }
  else if (demo_mode == 6) { // DHT
    display.clearDisplay();
    display.setCursor(0, 0);
    display.println(F("IIOTV2 Board Example"));
    display.println(F("Demo 7 : DHT"));

    float h = dht.readHumidity();
    float t = dht.readTemperature();

    display.setCursor(0, 20);
    display.print(F("Humidity: "));
    display.print(h);
    display.print(F(" %"));
    display.setCursor(0, 30);
    display.print(F("Temp: "));
    display.print(t);
    display.print(F(" C "));

    display.setCursor(0, 64 - 9);
    display.print(F("HOLD SW1:Next"));
    display.display();
  }
  else if (demo_mode == 7) { // MOTOR

    if (but_1_last_state != but_1_state && but_1_state == LOW) {
      motor_select++;
      if (motor_select > 1) motor_select = 0;
    }

    if (last_tmp_counter != tmp_counter) {


      if (but_2_last_state != but_2_state && but_2_state == LOW) {
        motor_value[motor_select] -= 5;
      }
      else if (but_3_last_state != but_3_state && but_3_state == LOW) {
        motor_value[motor_select] += 5;
      }
      if (motor_value[motor_select] < -255) motor_value[motor_select] = -255;
      if (motor_value[motor_select] > 255) motor_value[motor_select] = 255;

      // update if value changed
      if (motor_value[0] > 0) { // M1
        ledcWrite(2, motor_value[0]);
        ledcWrite(3, 0);
      }
      else if (motor_value[0] < 0) {
        ledcWrite(2, 0);
        ledcWrite(3, 0 - motor_value[0]);
      }
      else {
        ledcWrite(2, 0);
        ledcWrite(3, 0);
      }

      if (motor_value[1] > 0) { // M2
        ledcWrite(4, motor_value[1]);
        ledcWrite(5, 0);
      }
      else if (motor_value[1] < 0) {
        ledcWrite(4, 0);
        ledcWrite(5, 0 - motor_value[1]);
      }
      else {
        ledcWrite(4, 0);
        ledcWrite(5, 0);
      }
    }

    display.clearDisplay();

    display.drawLine( 0 , 28 + motor_select * 10 , 38 , 28 + motor_select * 10 , SSD1306_WHITE );

    display.setCursor(0, 0);
    display.println(F("IIOTV2 DEV Board EX"));
    display.println(F("Demo 8 : MOTOR DRIVER"));
    display.setCursor(0, 20);
    display.print(F("MOTOR1 : "));
    display.print(motor_value[0]);
    display.println("");
    display.setCursor(0, 30);
    display.print(F("MOTOR2 : "));
    display.print(motor_value[1]);
    display.println("");

    display.setCursor(0, 64 - 9);
    display.print(F("SW1:Selcet SW2&3:PWM"));
    display.display();
  }
  else if (demo_mode == 8) { // MAX485
    display.clearDisplay();
    display.setCursor(0, 0);
    display.println(F("IIOTV2 Board Example"));
    display.println(F("Demo 9 :485 Receiver"));

    digitalWrite(MAX_DIR_PIN, LOW); // Receiver mode

    if (Serial2.available()) {
      last_get_char = Serial2.read();
      //Serial.write(last_get_char);
    }

    display.setCursor(0, 20);
    display.print(F("GET: "));

    display.print(last_get_char);

    display.setCursor(0, 64 - 9);
    display.print(F("HOLD SW1:Next"));
    display.display();
  }
  else if (demo_mode == 9) { // MAX485
    display.clearDisplay();
    display.setCursor(0, 0);
    display.println(F("IIOTV2 Board Example"));
    display.println(F("Demo 10 :485 Sender"));

    digitalWrite(MAX_DIR_PIN, HIGH); // Sender mode

    if (but_2_last_state != but_2_state && but_2_state == LOW) {
      Serial2.write((unsigned char)'A');
    }
    if (but_2_last_state != but_2_state && but_2_state == HIGH) {
      Serial2.write((unsigned char)'a');
    }
    if (but_3_last_state != but_3_state && but_3_state == LOW) {
      Serial2.write((unsigned char)'B');
    }
    if (but_3_last_state != but_3_state && but_3_state == HIGH) {
      Serial2.write((unsigned char)'b');
    }

    display.setCursor(0, 64 - 9);
    display.print(F("SW2:A SW3:B"));
    display.display();
  }

  but_1_last_state = but_1_state;
  but_2_last_state = but_2_state;
  but_3_last_state = but_3_state;
  last_demo_state = demo_mode;
  last_tmp_counter = tmp_counter;
  delay(20);
}

void HSI2RGB(double h, double s, double i, double* r, double* g, double* b)
{
  double x = i * (1 - s);
  if (h < 2 * M_PI / 3)
  {
    double y = i * (1 + (s * cos(h)) / (cos(M_PI / 3 - h)));
    double z = 3 * i - (x + y);
    *b = x; *r = y; *g = z;
  }
  else if (h < 4 * M_PI / 3)
  {
    double y = i * (1 + (s * cos(h - 2 * M_PI / 3)) / (cos(M_PI / 3 - (h  - 2 * M_PI / 3))));
    double z = 3 * i - (x + y);
    *r = x; *g = y; *b = z;
  }
  else
  {
    double y = i * (1 + (s * cos(h - 4 * M_PI / 3)) / (cos(M_PI / 3 - (h  - 4 * M_PI / 3))));
    double z = 3 * i - (x + y);
    *r = z; *g = x; *b = y;
  }
}
