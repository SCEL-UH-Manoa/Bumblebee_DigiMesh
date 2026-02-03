#include <XBee.h>
#include <SoftwareSerial.h>


// DigiMesh sender node
SoftwareSerial SoftSerial(2, 3);  // RX, TX
XBee xbee = XBee();


void setup() {
  Serial.begin(115200);
  SoftSerial.begin(9600);
  xbee.setSerial(SoftSerial);
  Serial.println(F("Starting DigiMesh sender..."));
}


void loop() {
  // Payload with hop=0
  const char payload[] = "hop:0|Solar Irradiance:700W/m2|Temp:83F|Voltage:3.1V";
  XBeeAddress64 dest(0x13A200, 0x425F08D6);  // broadcast or target relay's 64-bit address (Currently sending to Bee China)
  Tx64Request tx = Tx64Request(dest, (uint8_t*)payload, strlen(payload));


  xbee.send(tx);
  Serial.println(F("Packet sent."));
  delay(1000);  // every 10 s
}
