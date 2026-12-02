#include <Arduino.h>
#include <ArduinoModbus.h>

const byte numCoils = 16;

// Pin definition
const byte relay_pins[numCoils] = {A0, A4, 10, 3, A1, A5, 9, 4, A2, A6, 8, 5, A3, A7, 7, 6};

RS485Class usbTransport(Serial, -1, -1, -1);
ModbusRTUServerClass server(usbTransport);

void flash_led();
void test_coils();

void setup()
{
  for (auto &pin : relay_pins)
  {
    pinMode(pin, OUTPUT);
    digitalWrite(pin, LOW);
  }

  Serial.begin(9600);
  while (!Serial);
  if (!server.begin(1, 9600))
  {
    Serial.println("Failed to start Modbus RTU Server!");
    while (1);
  }
  server.configureCoils(0x00, numCoils);
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH);
}

void loop()
{
  server.poll();
  for(byte coil = 0; coil<numCoils; coil++)
  {
    bool coilValue = (bool)server.coilRead(coil);
    digitalWrite(relay_pins[coil], coilValue);
  }
}

void test_coils()
{
  for(byte i=0; i<4; i++)
  {
    for(byte j = 0; j<4; j++)
    {
      digitalWrite(relay_pins[i*4+j], HIGH);
      delay(200);
    }
    delay(500);
  }
  for(auto &pin : relay_pins)
  {
    digitalWrite(pin, LOW);
  }
}