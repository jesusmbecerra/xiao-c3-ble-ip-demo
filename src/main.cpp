#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>

#define IP_SERVICE_UUID        "4fafc201-1fb5-459e-8fcc-c5c9c331914b"
#define IP_CHARACTERISTIC_UUID "beb5483e-36e1-4688-b7f5-ea07361b26a8"

static const char* BLE_DEVICE_NAME        = "XIAO-C3-IP";
static const char* DEMO_IP_ADDRESS        = "192.168.1.58";
static const unsigned long BLE_WINDOW_MS  = 25000UL;        // 25 s para tu aplicativo
static const unsigned long STATUS_STEP_MS = 5000UL;

BLEAdvertising* gAdvertising = nullptr;
unsigned long gBleStartMs    = 0;
unsigned long gLastStatusMs  = 0;
bool gBleWindowOpen          = false;

void startBleIpWindow(const char* ipAddress) {
  BLEDevice::init(BLE_DEVICE_NAME);

  BLEServer* server = BLEDevice::createServer();
  BLEService* service = server->createService(IP_SERVICE_UUID);

  BLECharacteristic* ipCharacteristic = service->createCharacteristic(
      IP_CHARACTERISTIC_UUID,
      BLECharacteristic::PROPERTY_READ
  );
  ipCharacteristic->setValue(ipAddress);

  service->start();

  gAdvertising = BLEDevice::getAdvertising();
  gAdvertising->addServiceUUID(IP_SERVICE_UUID);
  gAdvertising->setScanResponse(true);
  gAdvertising->start();

  gBleStartMs = millis();
  gLastStatusMs = gBleStartMs;
  gBleWindowOpen = true;

  Serial.print("[BLE] Ventana abierta (25s) -> IP: ");
  Serial.println(ipAddress);
}

void closeBleIpWindow() {
  if (!gBleWindowOpen) {
    return;
  }

  if (gAdvertising != nullptr) {
    gAdvertising->stop();
  }

  gBleWindowOpen = false;
  Serial.println("[BLE] Ventana finalizada -> Advertising detenido.");
}

void setup() {
  Serial.begin(115200);
  while (!Serial && millis() < 4000) {
    delay(10);
  }
  delay(800);

  Serial.println("[BOOT] Iniciando XIAO ESP32-C3 BLE IP Window...");
  startBleIpWindow(DEMO_IP_ADDRESS);
}

void loop() {
  unsigned long now = millis();

  if (gBleWindowOpen) {
    if (now - gLastStatusMs >= STATUS_STEP_MS) {
      gLastStatusMs = now;
      unsigned long elapsedSec = (now - gBleStartMs) / 1000UL;
      Serial.print("[BLE] Abierto - transcurridos: ");
      Serial.print(elapsedSec);
      Serial.println(" s");
    }

    if (now - gBleStartMs >= BLE_WINDOW_MS) {
      closeBleIpWindow();
    }
  }
}