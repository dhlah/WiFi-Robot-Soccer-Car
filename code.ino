#include <WiFi.h>

/* ================= WIFI AP ================= */
const char* ssid = "SOCCER-CAR-B";
const char* pass = "12345678";

/* ================= TARGET SERVER ================= */
IPAddress serverIP(192,168,4,2);
uint16_t port = 3141;

WiFiClient client;

/* ================= PIN ================= */
#define PWM_FL 13
#define DIR_FL 15
#define PWM_FR 12
#define DIR_FR 14
#define LAMP_PIN 4
#define BUZZER_PIN 5

/* LED fallback jika board tidak punya LED_BUILTIN */
#ifndef LED_BUILTIN
#define LED_BUILTIN 2
#endif
#define LED_PIN LED_BUILTIN

/* ================= STATE ================= */
bool lastConnState=false;
unsigned long blinkTimer=0;
bool ledState=false;

#define SPEED 230
bool lampState=false;

/* ================= BUZZER ================= */
void buzzerStartup(){
  tone(BUZZER_PIN,800,120);
  delay(150);
  tone(BUZZER_PIN,1200,150);
}

void buzzerConnect(){
  tone(BUZZER_PIN,1500,120);
  delay(150);
  tone(BUZZER_PIN,2000,180);
}

void buzzerDisconnect(){
  tone(BUZZER_PIN,500,150);
  delay(180);
  tone(BUZZER_PIN,300,200);
}

/* ================= MOTOR ================= */
void Stop(){
  analogWrite(PWM_FL,0);
  analogWrite(PWM_FR,0);
}

void Forward(){
  digitalWrite(DIR_FL,HIGH);
  digitalWrite(DIR_FR,HIGH);
  analogWrite(PWM_FL,SPEED);
  analogWrite(PWM_FR,SPEED);
}

void Backward(){
  digitalWrite(DIR_FL,LOW);
  digitalWrite(DIR_FR,LOW);
  analogWrite(PWM_FL,SPEED);
  analogWrite(PWM_FR,SPEED);
}

void Left(){
  digitalWrite(DIR_FL,LOW);
  digitalWrite(DIR_FR,HIGH);
  analogWrite(PWM_FL,SPEED);
  analogWrite(PWM_FR,SPEED);
}

void Right(){
  digitalWrite(DIR_FL,HIGH);
  digitalWrite(DIR_FR,LOW);
  analogWrite(PWM_FL,SPEED);
  analogWrite(PWM_FR,SPEED);
}

/* ================= CONNECT SERVER ================= */
void connectServer(){

  Serial.println("Connecting to controller...");

  while(!client.connected()){
    client.connect(serverIP,port);
    delay(800);
  }

  Serial.println("Connected!");
}

/* ================= SETUP ================= */
void setup(){
  Serial.begin(115200);

  pinMode(PWM_FL,OUTPUT);
  pinMode(DIR_FL,OUTPUT);
  pinMode(PWM_FR,OUTPUT);
  pinMode(DIR_FR,OUTPUT);
  pinMode(LAMP_PIN,OUTPUT);
  pinMode(BUZZER_PIN,OUTPUT);
  pinMode(LED_PIN,OUTPUT);

  Stop();
  buzzerStartup();

  /* AP MODE */
  WiFi.softAP(ssid,pass);
  Serial.print("AP IP: ");
  Serial.println(WiFi.softAPIP());

  connectServer();
}

/* ================= LOOP ================= */
void loop(){

  bool connected = client.connected();

  /* ===== DETECT CONNECT EVENT ===== */
  if(connected != lastConnState){
    lastConnState = connected;

    if(connected){
      buzzerConnect();
      digitalWrite(LED_PIN,HIGH);
    }else{
      buzzerDisconnect();
    }
  }

  /* ===== BLINK LED IF NOT CONNECTED ===== */
  if(!connected){
    if(millis()-blinkTimer>400){
      blinkTimer=millis();
      ledState=!ledState;
      digitalWrite(LED_PIN,ledState);
    }
  }

  /* ===== RECONNECT ===== */
  if(!connected){
    connectServer();
    return;
  }

  /* ===== READ COMMAND ===== */
  if(client.available()){
    char cmd = client.read();

    switch(cmd){

      case 'F': Forward(); break;
      case 'G': Backward(); break;
      case 'L': Left(); break;
      case 'R': Right(); break;
      case 'S': Stop(); break;

      case 'M': tone(BUZZER_PIN,900); break;
      case 'Q': noTone(BUZZER_PIN); break;

      case 'O':
        lampState=!lampState;
        digitalWrite(LAMP_PIN,lampState);
        break;
    }
  }
}
