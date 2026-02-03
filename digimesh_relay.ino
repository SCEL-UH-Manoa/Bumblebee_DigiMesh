#include <SoftwareSerial.h>
#include <XBee.h>


// Relay XBee (H-Pro-B)


SoftwareSerial mySerial(3, 4);  // RX, TX
XBee xbee = XBee();


void setup() {
  Serial.begin(115200);
  mySerial.begin(9600);
  xbee.setSerial(mySerial);
  Serial.println(F("Relay start, waiting packets..."));
}


void loop() {
  xbee.readPacket();


  if (xbee.getResponse().isAvailable()) {
    // DigiMesh (and Zigbee) use RX_PACKET_RESPONSE (0x90)
    // ^ whoever made this is wrong. Digimesh uses RX_64_RESPONSE
    if (xbee.getResponse().getApiId() == RX_64_RESPONSE) {
      Rx64Response rx = Rx64Response();
      xbee.getResponse().getRx64Response(rx);


      //copy payload
      uint8_t data[rx.getDataLength() + 1];
      memcpy(data, rx.getData(), rx.getDataLength());
      Serial.print(F("Got packet from "));
      // you can print address  
      XBeeAddress64 src = rx.getRemoteAddress64();
      Serial.print(src.getMsb(), HEX);
      Serial.print(F(" : "));
      Serial.println(src.getLsb(), HEX);
      Serial.println();


      Serial.print(F("Payload: "));
      Serial.println((char*)data);


    }
    else {
      // Optional: debug other response types
      Serial.print(F("Got API frame type: "));
      Serial.println(xbee.getResponse().getApiId(), HEX);
    }
  }
}
