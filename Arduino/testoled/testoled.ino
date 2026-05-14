#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <ESP8266WiFi.h>
#include <NTPClient.h>
#include <WiFiUdp.h>
#include <TimeLib.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClient.h>
#include <ArduinoJson.h>
#define JSON_MEMORY_BUFFER 1024
#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 64 // OLED display height, in pixels

#define OLED_MOSI   D7
#define OLED_CLK   D5
#define OLED_DC    D4
#define OLED_CS    D8
#define OLED_RESET D0

#define flash 0

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT,
  OLED_MOSI, OLED_CLK, OLED_DC, OLED_RESET, OLED_CS);
const char*ssid="Reehan's M34";
const char*psw="1234567890";
const char* API_KEY = "9b8c9be236msh8622cca24033922p110725jsn28b5d66c286e";
const char* API_HOST = "weatherapi-com.p.rapidapi.com";
String days[7]={"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};
WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, "in.pool.ntp.org",19800, 10000); 
float lat = 10.805057877685794 ;
float lon = 76.72893932457488;
float temp=0;
float wind=0;
float humidity=0;
 
// API endpoint.
String weather_url = "https://weatherapi-com.p.rapidapi.com/current.json?q=" + String(lat) + "%2C" + String(lon);


void fetchTemp(){
  WiFiClientSecure client;
  HTTPClient https;
  client.setInsecure();
  https.useHTTP10(true);
  if(https.begin(client, weather_url.c_str())){
    https.addHeader("x-rapidapi-key", API_KEY);
    https.addHeader("x-rapidapi-host", API_HOST);

    int httpCode = https.GET();
    if(httpCode > 0){
      if(httpCode == 200){
        DynamicJsonDocument doc(JSON_MEMORY_BUFFER);
        DeserializationError error = deserializeJson(doc, https.getStream());
        Serial.print(https.getStream());
        if(error){
          Serial.println("deserialization error");
          Serial.println(error.f_str());
          temp = -1;
          wind=-1;
          humidity=-1;
        }else{
          temp = doc["current"]["temp_c"].as<float>();
          wind = doc["current"]["wind_kph"].as<float>();
          humidity = doc["current"]["humidity"].as<float>();
        }
      }
    }
  }
  https.end();
}
void setup() {
  pinMode(flash,INPUT);
  Serial.begin(115200);


  // SSD1306_SWITCHCAPVCC = generate display voltage from 3.3V internally
  if(!display.begin(SSD1306_SWITCHCAPVCC)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;); // Don't proceed, loop forever
  }
  display.display();
  delay(2000); // Pause for 2 seconds

  String load=".";
  
  WiFi.begin(ssid,psw);
  while(WiFi.status() != WL_CONNECTED){  
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(WHITE);
    display.setCursor(0,22);
    display.print(F("Connecting"));
    for (int i=0;i<=3;i++){
      display.print((load));
      display.display();
      delay(1000);
    
    }
    
    
  display.clearDisplay();
  display.setCursor(0,22);
  display.print(F("Connected!"));
  display.display();
  timeClient.begin();
  fetchTemp();
  }

  
}

  

  




void loop() {
  /*if (WiFi.status() != WL_CONNECTED){
    display.clearDisplay();
    display.setCursor(0,22);
    display.print(F("Connection Lost"));
    display.display();
    delay(2000);
  }*/
  
  
  timeClient.update();
  display.clearDisplay();
  display.setCursor(0,0);
  display.println(timeClient.getFormattedTime());
  display.println(days[timeClient.getDay()]);
  display.print(day(timeClient.getEpochTime()));
  display.print("-");
  display.print(month(timeClient.getEpochTime()));
  display.print("-");
  display.println(year(timeClient.getEpochTime()));
  display.print("Temperature: ");
  display.print(temp);
  display.println("C");
  display.print("Wind Speed: ");
  display.print(wind);
  display.println("kph");
  display.print("Humidity: ");
  display.print(humidity);
  display.println("%");
  
  display.display();
  
  delay(1000);
}