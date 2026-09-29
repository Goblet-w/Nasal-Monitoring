#include <Arduino.h>
#include <Wire.h>

// ESP32-S3 wiring. GPIO25 does not exist on ESP32-S3, and GPIO26 is
// commonly reserved for flash/PSRAM, so use unrestricted GPIO17/18.
constexpr int I2C_SCL_PIN = 18;
constexpr int I2C_SDA_PIN = 17;
constexpr uint32_t I2C_FREQUENCY_HZ = 400000;

// ADS1115 ADDR pin: GND=0x48, VDD=0x49, SDA=0x4A, SCL=0x4B.
constexpr uint8_t ADS1115_ADDRESS = 0x48;

constexpr uint8_t PRESSURE_CHANNEL = 0;  // ADS1115 AIN0 / A0
constexpr uint8_t FLOW_CHANNEL = 1;      // ADS1115 AIN1 / A1

constexpr uint32_t SERIAL_BAUD = 115200;
constexpr uint32_t OUTPUT_RATE_HZ = 100;
constexpr uint32_t OUTPUT_INTERVAL_US = 1000000UL / OUTPUT_RATE_HZ;

// ADS1115 PGA = +/-4.096 V, giving 125 uV per count.
// With a 3.3 V supply, never drive an analog input above VDD or below GND.
constexpr float ADS_VOLTS_PER_COUNT = 4.096f / 32768.0f;

// Replace these four values with coefficients from your P/Q calibration.
// Until calibrated, P and Q columns are numerically equal to input voltage.
constexpr float PRESSURE_SCALE = 1.0f;
constexpr float PRESSURE_OFFSET = 0.0f;
constexpr float FLOW_SCALE = 1.0f;
constexpr float FLOW_OFFSET = 0.0f;

constexpr uint8_t ADS_REG_CONVERSION = 0x00;
constexpr uint8_t ADS_REG_CONFIG = 0x01;

bool ads1115Detected() {
  Wire.beginTransmission(ADS1115_ADDRESS);
  return Wire.endTransmission() == 0;
}

bool ads1115WriteRegister(uint8_t registerAddress, uint16_t value) {
  Wire.beginTransmission(ADS1115_ADDRESS);
  Wire.write(registerAddress);
  Wire.write(static_cast<uint8_t>(value >> 8));
  Wire.write(static_cast<uint8_t>(value & 0xFF));
  return Wire.endTransmission() == 0;
}

bool ads1115ReadRegister(uint8_t registerAddress, uint16_t &value) {
  Wire.beginTransmission(ADS1115_ADDRESS);
  Wire.write(registerAddress);
  if (Wire.endTransmission(false) != 0) {
    return false;
  }

  if (Wire.requestFrom(ADS1115_ADDRESS, static_cast<uint8_t>(2), true) != 2) {
    while (Wire.available()) {
      Wire.read();
    }
    return false;
  }

  value = static_cast<uint16_t>(Wire.read()) << 8;
  value |= static_cast<uint8_t>(Wire.read());
  return true;
}

bool ads1115ReadSingleEnded(uint8_t channel, int16_t &raw) {
  if (channel > 3) {
    return false;
  }

  // OS=start, MUX=AINx-GND, PGA=+/-4.096 V, single-shot,
  // 860 samples/s, traditional comparator disabled.
  const uint16_t mux = static_cast<uint16_t>(0x04 + channel) << 12;
  const uint16_t config = 0x8000 | mux | 0x0200 | 0x0100 | 0x00E0 | 0x0003;
  if (!ads1115WriteRegister(ADS_REG_CONFIG, config)) {
    return false;
  }

  const uint32_t startedUs = micros();
  uint16_t status = 0;
  do {
    if (!ads1115ReadRegister(ADS_REG_CONFIG, status)) {
      return false;
    }
    if ((status & 0x8000) != 0) {
      uint16_t conversion = 0;
      if (!ads1115ReadRegister(ADS_REG_CONVERSION, conversion)) {
        return false;
      }
      raw = static_cast<int16_t>(conversion);
      return true;
    }
    delayMicroseconds(100);
  } while (micros() - startedUs < 5000);

  return false;
}

void setup() {
  Serial.begin(SERIAL_BAUD);
  const uint32_t serialWaitStartedMs = millis();
  while (!Serial && millis() - serialWaitStartedMs < 2000) {
    delay(10);
  }

  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN, I2C_FREQUENCY_HZ);
  Wire.setTimeOut(50);

  if (ads1115Detected()) {
    Serial.println("ADS1115_FOUND,address=0x48");
  } else {
    Serial.println("ADS1115_NOT_FOUND,check_SDA_SCL_ADDR_power_and_ground");
  }
  Serial.print("CONFIG,output_rate_hz=");
  Serial.print(OUTPUT_RATE_HZ);
  Serial.print(",ads_rate_sps=860,i2c_hz=");
  Serial.println(I2C_FREQUENCY_HZ);
  Serial.println("P_raw,Q_raw,P_voltage_V,Q_voltage_V,P,Q");
}

void loop() {
  static uint32_t nextOutputUs = micros();
  const uint32_t nowUs = micros();
  if (static_cast<int32_t>(nowUs - nextOutputUs) < 0) {
    return;
  }
  nextOutputUs += OUTPUT_INTERVAL_US;

  int16_t pressureRaw = 0;
  int16_t flowRaw = 0;
  const bool pressureOk = ads1115ReadSingleEnded(PRESSURE_CHANNEL, pressureRaw);
  const bool flowOk = ads1115ReadSingleEnded(FLOW_CHANNEL, flowRaw);

  // Avoid a burst of delayed samples if an I2C or serial operation overruns.
  if (static_cast<int32_t>(micros() - nextOutputUs) >= 0) {
    nextOutputUs = micros() + OUTPUT_INTERVAL_US;
  }

  if (!pressureOk || !flowOk) {
    Serial.print("ADS1115_READ_ERROR,P=");
    Serial.print(pressureOk ? "OK" : "FAIL");
    Serial.print(",Q=");
    Serial.println(flowOk ? "OK" : "FAIL");
    return;
  }

  const float pressureVoltage = pressureRaw * ADS_VOLTS_PER_COUNT;
  const float flowVoltage = flowRaw * ADS_VOLTS_PER_COUNT;
  const float pressure = pressureVoltage * PRESSURE_SCALE + PRESSURE_OFFSET;
  const float flow = flowVoltage * FLOW_SCALE + FLOW_OFFSET;

  Serial.print(pressureRaw);
  Serial.print(',');
  Serial.print(flowRaw);
  Serial.print(',');
  Serial.print(pressureVoltage, 6);
  Serial.print(',');
  Serial.print(flowVoltage, 6);
  Serial.print(',');
  Serial.print(pressure, 6);
  Serial.print(',');
  Serial.println(flow, 6);
}
