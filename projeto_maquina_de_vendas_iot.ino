#include <WiFi.h>
#include <ESP32Servo.h>
#include <IOXhop_FirebaseESP32.h>
#include <ArduinoJson.h>

// Credenciais
const char* ssid = "";
const char* password = "";

#define FIREBASE_HOST ""
#define FIREBASE_AUTH ""

int LED_1 = 2;
int LED_2 = 18;
int LED_3 = 21;

WiFiServer server(80);

Servo miServo;

#define servoPin 26

void setup() {

  Serial.begin(115200);

  pinMode(LED_1, OUTPUT);
  pinMode(LED_2, OUTPUT);
  pinMode(LED_3, OUTPUT);

  Serial.print("Conectando-se à rede ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("Local IP: ");
  Serial.println(WiFi.localIP());

  server.begin();

  miServo.attach(servoPin);
  miServo.write(0);
  
  Firebase.begin(FIREBASE_HOST, FIREBASE_AUTH);
}

void loop() {

  WiFiClient client = server.available();
  if (client) {
    Serial.println("Cliente conectado");
    String currentLine = "";
    while (client.connected()) {
      if (client.available()) {
        char c = client.read();
        Serial.write(c);
        if (c == '\n') {
          if (currentLine.length() == 0) {
            client.println("HTTP/1.1 200 OK");
            client.println("Content-type:text/html");
            client.println("<html>");
            client.println("<head><meta content=\"width=device-width, initial-scale=1\">");
            client.println("<style>html { margin: 0px auto; text-align: center;}</style></head>");
            client.println("<body><br><br><br><br><h1>Maquina de Vendas IoT</h1>");
            client.print("<p>click <a href=\"/A\"><button>ON</button></a> turn the LED</p><br>");
            client.print("<p>click <a href=\"/B\"><button>OFF</button></a> turn the LED</p><br>");
            client.print("<p>click <a href=\"/C\"><button>ON</button></a> turn the LED</p><br>");
            client.print("<p>click <a href=\"/D\"><button>OFF</button></a> turn the LED</p><br>");
            client.print("<p>click <a href=\"/E\"><button>ON</button></a> turn the LED</p><br>");
            client.print("<p>click <a href=\"/F\"><button>OFF</button></a> turn the LED</p><br>");
            client.println("</body></html>");
            break;
          } else {
            currentLine = "";
          }
        } else if (c != '\r') {
          currentLine += c;
        }
        if (currentLine.endsWith("GET /A")) {
          digitalWrite(LED_1, HIGH);
        }
        if (currentLine.endsWith("GET /B")) {
          digitalWrite(LED_1, LOW);
        }
		    if (currentLine.endsWith("GET /C")) {
          digitalWrite(LED_2, HIGH);
        }
        if (currentLine.endsWith("GET /D")) {
          digitalWrite(LED_2, LOW);
        }
		    if (currentLine.endsWith("GET /E")) {
          digitalWrite(LED_3, HIGH);
        }
        if (currentLine.endsWith("GET /F")) {
          digitalWrite(LED_3, LOW);
        }

        if (currentLine.endsWith("GET /S")) {

          Serial.println();
          Serial.print("Dono do quarto: ");
          Serial.print(Firebase.getString("/TCC_MV_IoT_test_app/quarto/dono"));
          Serial.println();
          delay(3000);

          delay(2000);
          miServo.write(90);

          delay(2000);
          miServo.write(180);

          delay(2000);
          miServo.write(90);

          delay(2000);
          miServo.write(0);
        }
      }
    }
    client.stop();
    Serial.println("Cliente desconectado");
  }
}