/*  Tilt Arcade Controller
 *  ESP32 DevKit V1 + MPU6050 + two push buttons
 *  Sends one line every 10 ms at 115200 baud:  roll,pitch,a,b
 *
 *  MPU6050  VCC->3V3  GND->GND  SDA->GPIO21  SCL->GPIO22
 *  Button A  GPIO14 -> GND      Button B  GPIO27 -> GND
 */
#include <Wire.h>

const uint8_t MPU     = 0x68;
const uint8_t PIN_A   = 14;
const uint8_t PIN_B   = 27;
const uint8_t PIN_SDA = 21;
const uint8_t PIN_SCL = 22;

float roll = 0, pitch = 0;      // degrees, from the complementary filter
float gxOff = 0, gyOff = 0;     // gyro bias, measured at boot
unsigned long tPrev = 0, tSend = 0;

void mpuWrite(uint8_t reg, uint8_t val) {
  Wire.beginTransmission(MPU);
  Wire.write(reg);
  Wire.write(val);
  Wire.endTransmission();
}

int16_t rd16() {
  int16_t hi = Wire.read();
  return (hi << 8) | Wire.read();
}

void readRaw(int16_t &ax, int16_t &ay, int16_t &az,
             int16_t &gx, int16_t &gy, int16_t &gz) {
  Wire.beginTransmission(MPU);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU, (uint8_t)14, (uint8_t)true);
  ax = rd16(); ay = rd16(); az = rd16();
  rd16();                       // temperature, not used
  gx = rd16(); gy = rd16(); gz = rd16();
}

void calibrate() {              // keep the board still for about 1.5 s
  long sx = 0, sy = 0;
  int16_t ax, ay, az, gx, gy, gz;
  for (int i = 0; i < 400; i++) {
    readRaw(ax, ay, az, gx, gy, gz);
    sx += gx; sy += gy;
    delay(3);
  }
  gxOff = sx / 400.0f;
  gyOff = sy / 400.0f;
}

void setup() {
  Serial.begin(115200);
  Wire.begin(PIN_SDA, PIN_SCL);
  Wire.setClock(400000);

  mpuWrite(0x6B, 0x00);         // wake the sensor
  mpuWrite(0x1B, 0x00);         // gyro range  +/- 250 deg/s
  mpuWrite(0x1C, 0x00);         // accel range +/- 2 g
  mpuWrite(0x1A, 0x03);         // low pass filter, 44 Hz

  pinMode(PIN_A, INPUT_PULLUP);
  pinMode(PIN_B, INPUT_PULLUP);

  delay(150);
  calibrate();
  tPrev = micros();
}

void loop() {
  int16_t ax, ay, az, gx, gy, gz;
  readRaw(ax, ay, az, gx, gy, gz);

  unsigned long now = micros();
  float dt = (now - tPrev) / 1000000.0f;
  tPrev = now;
  if (dt <= 0 || dt > 0.2f) dt = 0.01f;

  // angle from gravity: no drift, but shaky while the hand moves
  float axg = ax / 16384.0f, ayg = ay / 16384.0f, azg = az / 16384.0f;
  float accRoll  = atan2(ayg, sqrt(axg * axg + azg * azg)) * 57.2958f;
  float accPitch = atan2(-axg, sqrt(ayg * ayg + azg * azg)) * 57.2958f;

  // angle from the gyro: smooth, but drifts
  float rateRoll  = (gx - gxOff) / 131.0f;
  float ratePitch = (gy - gyOff) / 131.0f;

  // complementary filter keeps the good half of each
  roll  = 0.96f * (roll  + rateRoll  * dt) + 0.04f * accRoll;
  pitch = 0.96f * (pitch + ratePitch * dt) + 0.04f * accPitch;

  if (millis() - tSend >= 10) {           // 100 Hz
    tSend = millis();
    Serial.print(roll, 1);                Serial.print(',');
    Serial.print(pitch, 1);               Serial.print(',');
    Serial.print(digitalRead(PIN_A) == LOW ? 1 : 0); Serial.print(',');
    Serial.println(digitalRead(PIN_B) == LOW ? 1 : 0);
  }
}
