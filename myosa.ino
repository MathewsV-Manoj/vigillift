// ======================================================
// VIGILLIFT
// SMART ELEVATOR SAFETY MONITORING SYSTEM
// ESP32 + MPU6050 + BMP280 + OLED + BUZZER
// ======================================================


// ================= LIBRARIES =================

#include <Wire.h>

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

#include <Adafruit_BMP280.h>


// ================= OLED SETTINGS =================

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  OLED_RESET
);


// ================= SENSOR OBJECTS =================

Adafruit_MPU6050 mpu;

Adafruit_BMP280 bmp;


// ================= BUZZER =================

#define BUZZER 19


// ================= VARIABLES =================

float ax, ay, az;

float altitude;

float totalAcc;

String statusText = "NORMAL";


// ======================================================
// SETUP
// ======================================================

void setup() {

  // SERIAL MONITOR
  Serial.begin(115200);

  delay(1000);

  Serial.println();
  Serial.println("================================");
  Serial.println("VIGILLIFT STARTING...");
  Serial.println("================================");


  // BUZZER
  pinMode(BUZZER, OUTPUT);
  digitalWrite(BUZZER, LOW);


  // I2C START
  // SDA = GPIO21
  // SCL = GPIO22

  Wire.begin(21, 22);


  // ======================================================
  // OLED START
  // ======================================================

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {

    Serial.println("OLED NOT DETECTED");

    while (1);
  }

  Serial.println("OLED DETECTED");


  // ======================================================
  // MPU6050 START
  // ======================================================

  if (!mpu.begin(0x69)) {

    Serial.println("MPU6050 NOT DETECTED");

    while (1);
  }

  Serial.println("MPU6050 DETECTED");


  // MPU SETTINGS

  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);

  mpu.setGyroRange(MPU6050_RANGE_500_DEG);

  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);


  // ======================================================
  // BMP280 START
  // ======================================================

  // TRY 0x76 FIRST

  if (!bmp.begin(0x76)) {

    // TRY 0x77

    if (!bmp.begin(0x77)) {

      Serial.println("BMP280 NOT DETECTED");

      while (1);
    }
  }

  Serial.println("BMP280 DETECTED");


  // ======================================================
  // START SCREEN
  // ======================================================

  display.clearDisplay();

  display.setTextColor(WHITE);

  display.setTextSize(2);

  display.setCursor(12, 10);
  display.println("VIGIL");

  display.setCursor(20, 38);
  display.println("LIFT");

  display.display();

  delay(2500);
}


// ======================================================
// LOOP
// ======================================================

void loop() {

  // ======================================================
  // READ MPU6050
  // ======================================================

  sensors_event_t a, g, temp;

  mpu.getEvent(&a, &g, &temp);


  ax = a.acceleration.x;
  ay = a.acceleration.y;
  az = a.acceleration.z;


  // TOTAL ACCELERATION

  totalAcc = sqrt(
               (ax * ax) +
               (ay * ay) +
               (az * az)
             );


  // ======================================================
  // READ BMP280
  // ======================================================

  altitude = bmp.readAltitude(1013.25);


  // ======================================================
  // DETECT CONDITIONS
  // ======================================================

  statusText = "NORMAL";

  digitalWrite(BUZZER, LOW);


  // FREE FALL

  if (totalAcc < 3.0) {

    statusText = "FREE FALL";

    digitalWrite(BUZZER, HIGH);
  }


  // SUDDEN STOP

  else if (totalAcc > 20.0) {

    statusText = "SUDDEN STOP";

    digitalWrite(BUZZER, HIGH);
  }


  // IRREGULAR VIBRATION

  else if (
    abs(ax) > 12 ||
    abs(ay) > 12
  ) {

    statusText = "VIBRATION";

    digitalWrite(BUZZER, HIGH);
  }


  // ======================================================
  // SERIAL MONITOR
  // ======================================================

  Serial.println("================================");

  Serial.print("ACC X : ");
  Serial.println(ax);

  Serial.print("ACC Y : ");
  Serial.println(ay);

  Serial.print("ACC Z : ");
  Serial.println(az);

  Serial.print("TOTAL : ");
  Serial.println(totalAcc);

  Serial.print("ALTITUDE : ");
  Serial.println(altitude);

  Serial.print("STATUS : ");
  Serial.println(statusText);


  // ======================================================
  // OLED DISPLAY
  // ======================================================

  display.clearDisplay();


  // TITLE

  display.setTextSize(1);

  display.setCursor(20, 0);
  display.println("VIGILLIFT");


  // ACC VALUES

  display.setCursor(0, 12);
  display.print("AX:");
  display.print(ax, 1);

  display.setCursor(64, 12);
  display.print("AY:");
  display.print(ay, 1);


  display.setCursor(0, 24);
  display.print("AZ:");
  display.print(az, 1);


  // TOTAL ACC

  display.setCursor(64, 24);
  display.print("T:");
  display.print(totalAcc, 1);


  // ALTITUDE

  display.setCursor(0, 38);
  display.print("ALT:");
  display.print(altitude, 1);
  display.print("m");


  // STATUS

  display.setTextSize(1);

  display.setCursor(0, 52);
  display.print("STATUS:");


  // SHOW STATUS

  display.setCursor(55, 52);
  display.println(statusText);


  display.display();


  delay(300);
}