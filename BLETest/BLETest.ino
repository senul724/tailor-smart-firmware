#include <BLEServer.h>
#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLE2902.h>

#define SERVICE_ID "19b10000-e8f2-537e-4f6c-d104768a1214"
#define CHAR_ID "19b10001-e8f2-537e-4f6c-d104768a1214"

#define CLK_PIN 25 

#define DT_PIN  26 

BLEServer *server = NULL;
BLECharacteristic *characteristic = NULL;

bool deviceConnected = false;
bool starting = false;

int counter = 0;
int clk_prev;

class ServerCallback: public BLEServerCallbacks {
  void onConnect(BLEServer* pServer) {
    Serial.println("Device Connected");
    deviceConnected = true;
    starting = false;
  };

  void onDisconnect(BLEServer* pServer) {
    deviceConnected = false;
  }
};

void setup() {
  Serial.begin(115200);

  pinMode(CLK_PIN, INPUT);
  pinMode(DT_PIN, INPUT);

  clk_prev = digitalRead(CLK_PIN);

  BLEDevice::init("TailorSmart");

  server = BLEDevice::createServer();
  server-> setCallbacks(new ServerCallback());

  BLEService *service = server->createService(SERVICE_ID);
  
  characteristic = service->createCharacteristic(
    CHAR_ID,
    BLECharacteristic::PROPERTY_NOTIFY |
    BLECharacteristic::PROPERTY_INDICATE  
  );
  characteristic->addDescriptor(new BLE2902());

  // Start the service
  service->start();

  // Start advertising
  BLEAdvertising *advertise = BLEDevice::getAdvertising();
  advertise->addServiceUUID(SERVICE_ID);
  advertise->setScanResponse(false);
  advertise->setMinPreferred(0x0); 
  BLEDevice::startAdvertising();
  Serial.println("Waiting a client connection to notify...");
}


void loop() {
  int clk = digitalRead(CLK_PIN);
  int dt = digitalRead(DT_PIN);

  if(clk != clk_prev){
    clk_prev = clk;
    if(clk == dt){
        counter --;
      } else{
        counter ++;
    }

    float measurement = counter * 0.125;

    Serial.print("measurement: ");
    Serial.print(measurement);
    Serial.println(" inches");

    if (deviceConnected) {
      characteristic->setValue(String(measurement).c_str());
      characteristic->notify();
      Serial.println("New value notified: ");
    }
  }

  // disconnecting
  if (!deviceConnected && !starting) {
    Serial.println("Device disconnected.");
    delay(500); // give the bluetooth stack the chance to get things ready
    server->startAdvertising(); // restart advertising
    Serial.println("Start advertising");
    starting = true;
  }
}
