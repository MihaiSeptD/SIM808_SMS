#include <SoftwareSerial.h>
SoftwareSerial sim808(7,8);

//simplistic comunications between serials
void updateSerial()
{
  
  while (Serial.available()) 
  {
    sim808.write(Serial.read());//Forward what Serial received to Software Serial Port
  }
  while(sim808.available()) 
  {
    Serial.write(sim808.read());//Forward what Software Serial received to Serial Port
  }
}

String sendData (String command, const int timeout, boolean debug){
  String response = "";
  sim808.println(command);

  long int time = millis();
  int i = 0;

  while ( (time + timeout ) > millis()){
    while (sim808.available()){
      char c = sim808.read();
      response +=c;
    }
  }
  if (debug) {
    Serial.print(response);
  }
  return response;
}

void sendSMS(char *phone_no, String sms_message){
  sim808.println("AT+CSMP=17,167,0,0");
  delay(400);
  sim808.println("AT+CMGF=1\r");
  delay(400);
  
  String commSMS = "AT+CMGS=\"" + String(phone_no) + "\"";

  sim808.println(commSMS);
  delay(300);

  sim808.print(sms_message);
  sim808.println((char)26);

  delay(1000);
}

void setup() {
  sim808.begin(9600);
  Serial.begin(9600);
  delay(50);
 
  String message = sendData("AT", 100, false);
  Serial.println(message);
  
  message = sendData("AT+CSQ", 100, false);
  Serial.println(message);

  message = sendData("AT+CPIN?", 100, false);
  Serial.println(message);

  char phone_no[] = "your_phone_number";
  sendSMS(phone_no, "message");
  Serial.println("Message send!");
}

void loop() {
  updateSerial();
  delay(300);
}
