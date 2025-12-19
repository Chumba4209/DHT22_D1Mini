#include <Arduino.h>

#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

// -------- WiFi --------
const char* ssid = "Robotics Institute of Kenya";
const char* password = "RObOT1C&#357";

// -------- Flask Server --------
String serverURL = "http://192.168.1.56:5000/api/dht22";

// -------- OLED --------
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// -------- DHT22 --------
#define DHTPIN D7      // GPIO13 on D1 Mini
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);

  // I2C for OLED
  Wire.begin(D2, D1); // SDA, SCL

  // WiFi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected");

  // OLED
  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println("OLED init failed!");
    while (1);
  }
  display.clearDisplay();
  display.display();

  // DHT22
  dht.begin();
}

void loop() {

  float humidity = dht.readHumidity();
  float tempC = dht.readTemperature();
  float tempF = dht.readTemperature(true);

  if (isnan(humidity) || isnan(tempC) || isnan(tempF)) {
    Serial.println("DHT22 read error");
    delay(2000);
    return;
  }

  // -------- Serial --------
  Serial.printf(
    "TempC: %.2f C | TempF: %.2f F | Humidity: %.2f %%\n",
    tempC, tempF, humidity
  );

  // -------- OLED --------
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 0);
  display.println("DHT22");

  display.setCursor(0, 18);
  display.printf("TempC: %.2f C", tempC);

  display.setCursor(0, 32);
  display.printf("TempF: %.2f F", tempF);

  display.setCursor(0, 48);
  display.printf("Hum: %.2f %%", humidity);

  display.display();

  // -------- Send to MongoDB --------
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    WiFiClient client;

    http.begin(client, serverURL);
    http.addHeader("Content-Type", "application/json");

    String jsonData = "{"
                      "\"tempC\":" + String(tempC) +
                      ",\"tempF\":" + String(tempF) +
                      ",\"humidity\":" + String(humidity) +
                      "}";

    int httpResponseCode = http.POST(jsonData);

    Serial.print("Server response: ");
    Serial.println(httpResponseCode);

    if (httpResponseCode > 0) {
      Serial.println(http.getString());
    }

    http.end();
  }

  delay(3000);
}
