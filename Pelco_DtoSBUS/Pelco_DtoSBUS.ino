#include <PTZProtocolHandler.h>
#include "sbus.h"

#define CH_TILT 1
#define CH_PAN 0
#define CH_ROLL 3
#define CH_SPEED 6

#define SBUS_MID 1000
#define SBUS_MAX 1800
#define SBUS_MIN 580

#define SBUS_SERIAL Serial2
#define PTZ_SERIAL Serial1
#define PTZ_BAUD 115200

bfs::SbusTx sbus_tx(&SBUS_SERIAL);
bfs::SbusData data;

PTZProtocolHandler ptz(&PTZ_SERIAL);


void setup() {
  Serial.begin(115200);

  ptz.begin();
  SBUS_SERIAL.setInvertTX(true);
  PTZ_SERIAL.begin(PTZ_BAUD, SERIAL_8N1);

  sbus_tx.Begin();

  setChannelsToDefault();
}

void loop() {

  PTZCommand command;

  if (ptz.parseCommand(command)) {
    if (command.valid) {
      decodePelco(command.command, command.action, command.data1, command.data2);
      //debugPelco();
    }
  }

  delay(10);
  //debugChannels();
  sbus_tx.data(data);
  sbus_tx.Write();
}

void debugChannels() {
  Serial.print("\t");
  for (int8_t i = 0; i < data.NUM_CH; i++) {
    Serial.print(data.ch[i]);
    Serial.print("\t");
  }
  Serial.print("\n");
}

void decodePelco(uint8_t command, uint8_t action, uint8_t data1, uint8_t data2) {
  uint32_t speed;

  if (command == 0x00) {
    switch (action) {
      case 64:
        data.ch[CH_ROLL] = SBUS_MIN;
        break;
      case 32:
        data.ch[CH_ROLL] = SBUS_MAX;
        break;
      case 8:  // tilt D
        //speed = map(data2, 0, 64, SUSB_MIN, SBUS_MID);
        data.ch[CH_TILT] = SBUS_MIN;
        break;
      case 16:  // tilt U
        speed = map(data2, 0, 64, SBUS_MID, SBUS_MAX);
        data.ch[CH_TILT] = speed;
        break;
      case 2:  // pan R
        //speed = map(data1, 0, 255, SUSB_MIN, SBUS_MID);
        data.ch[CH_PAN] = SBUS_MAX;
        break;
      case 4:  // pan L
        //speed = map(data1, 0, 255, SBUS_MID, SBUS_MAX);
        data.ch[CH_PAN] = SBUS_MIN;
        break;
      case 0:  // stop
        setChannelsToDefault();
        break;
    }
  }
}

void setChannelsToDefault() {
  for (int8_t i = 0; i < data.NUM_CH; i++) {
    data.ch[i] = SBUS_MID;
  }
}

void debugPelco() {
  Serial.print("Packet size: ");
  Serial.println(sizeof(command.packet));
  Serial.print("Packet: ");
  for (int i = 0; i < sizeof(command.packet); i++) {
    Serial.print(command.packet[i], HEX);
    Serial.print(" ");
  }
  Serial.println();
  Serial.print("Protocol: ");
  Serial.println(command.protocol);
  Serial.print("Address: ");
  Serial.println(command.addr);
  Serial.print("Command: ");
  Serial.println(command.command);
  Serial.print("Action: ");
  Serial.println(command.action);
  Serial.print("Data1: ");
  Serial.println(command.data1);
  Serial.print("Data2: ");
  Serial.println(command.data2);
}
