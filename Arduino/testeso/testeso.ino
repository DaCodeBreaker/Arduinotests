#include <WiFi.h>
#include <WebServer.h>
#include <ESP32Servo.h>

// ======== Wi-Fi Credentials ========
const char* ssid = "Reehan's M34";       
const char* password = "1234567890"; 
int angle=0;

// ======== Servo Setup ========
Servo myServo;
const int servoPin = 5; // Use any PWM pin like 5, 18, 19, 21, 22, or 23

// ======== Create Web Server on Port 80 ========
WebServer server(80);

// ======== Root Page (http://IP/) ========
void handleRoot() {
  server.send(200, "text/plain", "ESP32 Servo Controller is running!\nUse /servo?angle=90 to move servo.");
}

// ======== Servo Handler ========
void handleServo() {
  // Check if URL contains 'angle' parameter
  if (server.hasArg("angle")) {
    String angleStr = server.arg("angle");   // Read angle value from URL
    int angleinc= angleStr.toInt();            // Convert to integer
    

    // Validate the angle range (0° to 180°)
    if (angle+angleinc < 0 || angle+angleinc > 180) {
      server.send(400, "text/plain", "Error: Angle must be between 0 and 180.");
      return;
    }

    // Move the servo
    angle+=angleinc;
    myServo.write(angle);
    Serial.print("Servo moved to: ");
    Serial.println(angle);

    // Send confirmation to client
    server.send(200, "text/plain", "Servo moved to " + String(angle) + " degrees");
  } 
  else {
    // If 'angle' is missing in URL
    server.send(400, "text/plain", "Error: Missing 'angle' parameter. Use /servo?angle=90");
  }
}
//IPAddress local_IP(192, 168, 43, 200);
//IPAddress gateway(192, 168, 43, 1);
//IPAddress subnet(255, 255, 255, 0);
// ======== Setup Function ========
void setup() {
  Serial.begin(115200);
  myServo.attach(servoPin);
  myServo.write(90); // Start at center position

  // Connect to Wi-Fi
  Serial.print("Connecting to Wi-Fi ");
  Serial.println(ssid);
  //WiFi.config(local_IP, gateway, subnet);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println(" Connected to Wi-Fi!");
  Serial.print("ESP32 IP Address: ");
  Serial.println(WiFi.localIP());

  // Define URL routes
  server.on("/", handleRoot);        // Root page
  server.on("/servo", handleServo);  // Servo control endpoint

  // Start the web server
  server.begin();
  Serial.println(" HTTP Server Started");
  Serial.println(WiFi.localIP());
  Serial.println(WiFi.gatewayIP());
  Serial.println(WiFi.subnetMask());
}

// ======== Main Loop ========
void loop() {
  server.handleClient(); // Listen for client (App/Browser) requests
}
