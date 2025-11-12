#define ENA     5
#define ENB     6
#define IN_1    8
#define IN_2    7
#define IN_3    3
#define IN_4    2

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

String command;
int speedCar = 1023;
int speedCoeff = 3;

const char* ssid = "NodeMCU Car";
const char* password = "123456789";

ESP8266WebServer server(80);

void setup() {
    pinMode(ENA, OUTPUT);
  	pinMode(ENB, OUTPUT);
  	pinMode(IN_1, OUTPUT);
  	pinMode(IN_2, OUTPUT);
  	pinMode(IN_3, OUTPUT);
    pinMode(IN_4, OUTPUT);
    Serial.begin(115200);

    WiFi.mode(WIFI_AP);
	  WiFi.softAP(ssid, password);
	  IPAddress myIP = WiFi.softAPIP();
	  Serial.print(“AP IP address: “);
	  Serial.println(myIP);

    server.on(“/”, HTTP_handleRobot);
	  server.onNotFound(HTTP_handleRobot);
	  server.begin();
}

void goAhead() {
	  digitalWrite(IN_1, HIGH);
    digitalWrite(IN_2, LOW);
    analogWrite(ENA, speedCar);
	  digitalWrite(IN_3, HIGH);
    digitalWrite(IN_4, LOW);
    analogWrite(ENB, speedCar);
}

void goBack() {
    digitalWrite(IN_1, LOW);
    digitalWrite(IN_2, HIGH);
    analogWrite(ENA, speedCar);
  	digitalWrite(IN_3, LOW);
    digitalWrite(IN_4, HIGH);
    analogWrite(ENB, speedCar);
}

void goRight() {
    digitalWrite(IN_1, HIGH);
    digitalWrite(IN_2, LOW);
    analogWrite(ENA, speedCar);
  	digitalWrite(IN_3, LOW);
    digitalWrite(IN_4, HIGH);
    analogWrite(ENB, speedCar);
}

void goLeft() {
    digitalWrite(IN_1, LOW);
    digitalWrite(IN_2, HIGH);
    analogWrite(ENA, speedCar);
    digitalWrite(IN_3, HIGH);
    digitalWrite(IN_4, LOW);
    analogWrite(ENB, speedCar);
}

void goAheadRight() {
    digitalWrite(IN_1, HIGH);
    digitalWrite(IN_2, LOW);
    analogWrite(ENA, speedCar);
  	digitalWrite(IN_3, HIGH);
    digitalWrite(IN_4, LOW); 
    analogWrite(ENB, speedCar/speedCoeff);
}

void goAheadLeft() {
    digitalWrite(IN_1, HIGH);
    digitalWrite(IN_2, LOW);
  	analogWrite(ENA, speedCar/speedCoeff);
  	digitalWrite(IN_3, HIGH);
    digitalWrite(IN_4, LOW);
  	analogWrite(ENB, speedCar);
}

void goBackRight() {
    digitalWrite(IN_1, LOW);
    digitalWrite(IN_2, HIGH);
  	analogWrite(ENA, speedCar);
  	digitalWrite(IN_3, LOW);
    digitalWrite(IN_4, HIGH);
  	analogWrite(ENB, speedCar/speedCoeff);
}

void goBackLeft() {
    digitalWrite(IN_1, LOW); 
    digitalWrite(IN_2, HIGH);
    analogWrite(ENA, speedCar/ speedCoeff);
    digitalWrite(IN_3, LOW);
    digitalWrite(IN_4, HIGH);
    analogWrite(ENB, speedCar);
}

void stopRobot() {
  	digitalWrite(IN_1, LOW);
    digitalWrite(IN_2, LOW);
  	analogWrite(ENA, speedCar);
    digitalWrite(IN_3, LOW);
    digitalWrite(IN_4, LOW);
  	analogWrite(ENB, speedCar);
}

void loop() {
    server.handleClient();
	  command = server.arg(“State”);

    if (command == "F") goAhead();
 	  else if (command == "B") goBack();
 	  else if (command == "L") goLeft();
   	else if (command == "R") goRight();
   	else if (command == "I") goAheadRight();
   	else if (command == "G") goAheadLeft();
   	else if (command == "J") goBackRight();
   	else if (command == "H") goBackLeft();
   	else if (command == "0") speedCar = 400;
  	else if (command == "1") speedCar = 610;
   	else if (command == "2") speedCar = 820;
    else if (command == "3") speedCar = 1023;
   	else if (command == "S") stopRobot();
}

void HTTP_handleRobot() {
   	String html = R”====(
        <!DOCTYPE html>
        <html>
            <head>
                <title>NodeMCU Car</title>
                <style>
                    button {
                        width: 40px;
                        height: 40px;
                        font-size: 20px;
                        margin: 5px;
                    }
                </style>
            </head>
            <body>
                <h2>NodeMCU WiFi Car</h2>
                <button onclick=”sendCommand(“G)”>Ahead L</button>	
                <button onclick=”sendCommand(“F)”>Ahead</button>	
                <button onclick=”sendCommand(“I)”>Ahead R</button>	
                <button onclick=”sendCommand(“L)”>Left</button>	
                <button onclick=”sendCommand(“S)”>Stop</button>	
                <button onclick=”sendCommand(“R)”>Right</button>	
                <button onclick=”sendCommand(“H)”>Back L</button>	
                <button onclick=”sendCommand(“B)”>Back</button>	
                <button onclick=”sendCommand(“J)”>Back R</button>
            </body>
        </html>
    )====”;

    server.send(200, “text/html”, html);
}
