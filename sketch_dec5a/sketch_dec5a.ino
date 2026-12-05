#include <DHT.h>
#include <Wire.h>
#include <hd44780.h>
#include <hd44780ioClass/hd44780_I2Cexp.h>

hd44780_I2Cexp lcd;

DHT sensor(2, DHT11);

const byte LED_PIN = 7;
bool temperatureAlarm = false;
bool humidityAlarm = false;


void setup()
{
    Serial.begin(9600);
    sensor.begin();
    lcd.begin(16, 2);
    pinMode(LED_PIN, OUTPUT);
}

void loop()
{
    delay(2500);

    float temperature = sensor.readTemperature();
    float humidity = sensor.readHumidity();

    if (isnan(temperature) || isnan(humidity))
{
    Serial.println("Read error");
    lcd.setCursor(0, 0);
    lcd.print("Read error      ");
    lcd.setCursor(0, 1);
    lcd.print("Check DHT11     ");
    return;
}

if (temperature > 35)
{
    temperatureAlarm = true;
}
else if (temperature < 29)
{
    temperatureAlarm = false;
}

if (humidity > 100)
{
    humidityAlarm = true;
}
else if (humidity < 65)
{
    humidityAlarm = false;
}

bool alarmActive = temperatureAlarm || humidityAlarm;

if (alarmActive)
{
    digitalWrite(LED_PIN, HIGH);
    tone(8, 2000, 500);     // Buzzer chirps for half a second
}
else
{
    digitalWrite(LED_PIN, LOW);
}

lcd.setCursor(0, 0);
lcd.print("Temp: ");
lcd.print(temperature, 1);
lcd.print(" C   ");

lcd.setCursor(0, 1);
lcd.print("RH:   ");
lcd.print(humidity, 1);
lcd.print(" %   ");

    Serial.print("Temperature: ");
    Serial.print(temperature, 1);
    Serial.print(" C | Humidity: ");
    Serial.print(humidity, 1);
    Serial.println(" %");
}