#include <WiFi.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHTesp.h>   

const char* ssid = "DESKTOP-1GQ0MNO 1520";
const char* password = "0v6863C*";


#define LCD_SDA 32
#define LCD_SCL 33
LiquidCrystal_I2C lcd(0x27, 16, 2);

WiFiServer server(80);


#define DHTPIN 15  
#define DHTTYPE DHT22
DHTesp dht;


#define LEDPIN 14  

void setup() {
  Serial.begin(115200);

  Wire.begin(LCD_SDA, LCD_SCL);

  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Connecting...");


  WiFi.begin(ssid, password);
  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED) {
    delay(400);
    Serial.print(".");
  }

  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("WiFi Connected");
  lcd.setCursor(0,1);
  lcd.print(WiFi.localIP());

  server.begin();
  Serial.println("Server started");

  dht.setup(DHTPIN, DHTesp::DHT22);


  pinMode(LEDPIN, OUTPUT);
  digitalWrite(LEDPIN, LOW);
}

void loop() {
  WiFiClient client = server.available();
  if (!client) return;

  Serial.println("Client Connected");
  String request = "";

  while (client.connected()) {
    if (client.available()) {
      char c = client.read();
      request += c;
      if (c == '\n') {
   
        float temperature = dht.getTemperature();
        float humidity = dht.getHumidity();

        client.println("HTTP/1.1 200 OK");
        client.println("Content-Type: text/html");
        client.println("Connection: close");
        client.println();
        client.println("<!DOCTYPE html>");
        client.println("<html>");
        client.println("<head>");
        client.println("<title>ESP32 DHT22</title>");
        client.println("<meta http-equiv='refresh' content='5'>"); 
        client.println("<style>");
        client.println("body { font-family: Arial, sans-serif; background-color: #e0f7fa; text-align: center; }");
        client.println("h1 { color: #00796b; }");
        client.println("p { font-size: 20px; }");
        client.println("a { text-decoration: none; background-color: #2196F3; color: white; padding: 10px 20px; border-radius: 5px; }");
        client.println("a:hover { background-color: #1976d2; }");
        client.println("</style>");
        client.println("</head>");
        client.println("<body>");
        client.println("<h1>DHT22 Sensor Readings</h1>");
        client.print("<p>Temperature: "); client.print(temperature); client.println(" °C</p>");
        client.print("<p>Humidity: "); client.print(humidity); client.println(" %</p>");
        client.println("<p><a href='/'>Refresh</a></p>");
        client.println("</body>");
        client.println("</html>");
        break;
      }
    }
  }

  delay(1);
  client.stop();
  Serial.println("Client Disconnected");
}
