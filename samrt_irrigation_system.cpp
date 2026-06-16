#define BLYNK_TEMPLATE_ID "TMPL3V5ScUYsj"
#define BLYNK_TEMPLATE_NAME "Smart Irrigation"
#define BLYNK_AUTH_TOKEN "XE9NBg8IC148V9ehqhWRUforbrbj1mEki"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <DHT.h>

char ssid[] = “Nointernet";
char pass[] = "ihvinternet";

#define DHTPIN 4
#define DHTTYPE DHT11

#define SOIL_PIN 34

HardwareSerial NanoSerial(2);

DHT dht(DHTPIN, DHTTYPE);

BlynkTimer timer;

bool manualMode = false;

BLYNK_WRITE(V4)
{
  int state = param.asInt();

  if(state == 1)
  {
    NanoSerial.write('1');
    Blynk.virtualWrite(V3, 1);
    manualMode = true;
  }
  else
  {
    NanoSerial.write('0');
    Blynk.virtualWrite(V3, 0);
    manualMode = false;
  }
}

void sendSensorData()
{
  int soil = analogRead(SOIL_PIN);

  float hum = dht.readHumidity();
  float temp = dht.readTemperature();

  Blynk.virtualWrite(V0, soil);
  Blynk.virtualWrite(V1, temp);
  Blynk.virtualWrite(V2, hum);

  Serial.println("------------");
  Serial.print("Soil = ");
  Serial.println(soil);

  Serial.print("Temp = ");
  Serial.println(temp);

  Serial.print("Humidity = ");
  Serial.println(hum);

  if(!manualMode)
  {
    if(soil > 2500)
    {
      NanoSerial.write('1');
      Blynk.virtualWrite(V3, 1);
    }
    else
    {
      NanoSerial.write('0');
      Blynk.virtualWrite(V3, 0);
    }
  }
}

void setup()
{
  Serial.begin(115200);

  NanoSerial.begin(
    9600,
    SERIAL_8N1,
    16,
    17
  );

  dht.begin();

  Blynk.begin(
    BLYNK_AUTH_TOKEN,
    ssid,
    pass
  );

  timer.setInterval(
    2000L,
    sendSensorData
  );
}

void loop()
{
  Blynk.run();
  timer.run();
}