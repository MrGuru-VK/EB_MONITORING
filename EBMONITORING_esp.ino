#define BLYNK_TEMPLATE_ID "TMPL3VDg_Q6fh"
#define BLYNK_TEMPLATE_NAME "EB MONITORING"
#define BLYNK_AUTH_TOKEN "2u3fRt1AMImfvq-6jDRGqfS7wlgDWo3o"
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <SoftwareSerial.h>

char ssid[] = "Asura";
char pass[] = "idontknow";

// RX, TX
SoftwareSerial arduinoSerial(D6, D7);

String voltage = "0";
String current = "0";
String power = "0";

void setup()
{
  Serial.begin(9600);
  arduinoSerial.begin(9600);
  Serial.print("STARTED");
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}

void loop()
{
  Blynk.run();


  if (arduinoSerial.available())
  {
    String data = arduinoSerial.readStringUntil('\n');
    Serial.println("Received:");
    Serial.println(data);
    int first = data.indexOf(',');
    int second = data.indexOf(',', first + 1);

    voltage = data.substring(0, first);
    current = data.substring(first + 1, second);
    power = data.substring(second + 1);

    Blynk.virtualWrite(V0, voltage.toFloat());
    Blynk.virtualWrite(V1, current.toFloat());
    Blynk.virtualWrite(V2, power.toFloat());

    if(current.toFloat() > 5.0)
    {
      Blynk.logEvent("fault_alert", "⚠️ Earth Overflow Detected!");
    }
  }
}
