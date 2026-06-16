#define RELAY_PIN 7

void setup()
{
  Serial.begin(9600);

  pinMode(RELAY_PIN, OUTPUT);

  digitalWrite(RELAY_PIN, HIGH);
}

void loop()
{
  if (Serial.available())
  {
    char cmd = Serial.read();

    if(cmd == '1')
    {
      digitalWrite(RELAY_PIN, LOW);
    }

    if(cmd == '0')
    {
      digitalWrite(RELAY_PIN, HIGH);
    }
  }
}