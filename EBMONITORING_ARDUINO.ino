
#define currentPin A0
#define voltagePin A1
#define relayPin 7
#define buzzerPin 8

float sensitivity = 0.100;    
float offsetVoltage = 2.5;     

float current = 0;
float voltage = 0;
float power = 0;

void setup()
{
  Serial.begin(9600);

  pinMode(relayPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  digitalWrite(relayPin, LOW);
  digitalWrite(buzzerPin, LOW);

  Serial.println("EB Monitoring System Started...");
}

void loop()
{
  long sum = 0;

  for(int i = 0; i < 500; i++)
  {
    int raw = analogRead(currentPin);
    float sensorVoltage = raw * (5.0 / 1023.0);
    float instantCurrent = (sensorVoltage - offsetVoltage) / sensitivity;
    sum += instantCurrent * instantCurrent;
  }
  current = sqrt(sum / 500.0);
  int voltageRaw = analogRead(voltagePin);
  float vout = voltageRaw * (5.0 / 1023.0);
  voltage = vout * 5.0;
  power = voltage * current;
  Serial.print("Voltage: ");
  Serial.print(voltage);
  Serial.print(" V  |  ");

  Serial.print("Current: ");
  Serial.print(current);
  Serial.print(" A  |  ");

  Serial.print("Power: ");
  Serial.print(power);
  Serial.println(" W");


  // ----------- SEND TO ESP32 (BLYNK FORMAT) -----------
  Serial.print(voltage);
  Serial.print(",");
  Serial.print(current);
  Serial.print(",");
  Serial.println(power);


  // ----------- FAULT DETECTION -----------
  if(current > 5.0)   // Set your trip limit
  {
    digitalWrite(relayPin, HIGH);
    digitalWrite(buzzerPin, HIGH);
  }
  else
  {
    digitalWrite(relayPin, LOW);
    digitalWrite(buzzerPin, LOW);
  }

  delay(1000);
}