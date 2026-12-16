#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

//conexão WiFi
const char* ssid = "projetoIntegrador";
const char* senha = "integrador";

//definindo o IP que receberá o protocolo
const char* mqtt_server = "192.168.0.101";
const int mqtt_porta = 1883;


//define o esp32 como cliente
WiFiClient espClient;
PubSubClient client(espClient);


//portas
const int IN1 = 32, IN2 = 33, IN3 = 25, IN4 = 26, ENA = 27, ENB = 14;

//variaveis
int mensagem;

bool estadoIN3;
bool estadoIN4;
bool estadoIN1;
bool estadoIN2;

const int CAR_ID = 5;

int pwmAtual = 0;


void setTras(int alvo) {
  if (alvo > pwmAtual) pwmAtual = min(alvo, pwmAtual + 15);
  else pwmAtual = alvo;
  analogWrite(ENB, pwmAtual);
}


//callback, nele está o que o esp32 mostrará/realizará quando estabelecer a conexão 
void callback(char* topic, byte* payload, unsigned int tamanho) {
  Serial.println("tópico:");
  Serial.print(topic);
  StaticJsonDocument<256> doc;
  DeserializationError erro = deserializeJson(doc, payload, tamanho);
  if (erro) {
    Serial.println(erro.c_str());
    return;
  }

  int car_id = doc["car_id"] | -1;
  Serial.print("car_id recebido: ");
  Serial.println(car_id);
  if (car_id != CAR_ID) return;

  float volante    = doc["volante"]    | 0.0;
  float acelerador = doc["acelerador"] | 0.0;


  // --- motor de trás: só acelera ---
  if (acelerador > 0) {
    digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  } else if (acelerador < 0) {
    digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH);
  } else {
    digitalWrite(IN3, LOW);  digitalWrite(IN4, LOW);
  }
  //analogWrite(ENB, (int)(255 * fabs(acelerador)));
int pwm_tras = 0;
if (acelerador != 0) pwm_tras = map((int)(fabs(acelerador) * 100), 0, 100, 120, 255);
//analogWrite(ENB, pwm_tras);
setTras(pwm_tras);


int vol_PWM = (int)(255 * fabs(volante));
int min_vol_PWM = 150;

if(fabs(volante) <= 0.59) vol_PWM = min_vol_PWM;
else if (fabs(volante) >= 0.0 && fabs(volante) <= 0.08) vol_PWM = 0;



  // --- motor da frente: só vira ---
  if (volante > 0.08) {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
  } else if (volante < -0.08) {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
  } else {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
  }

  analogWrite(ENA, vol_PWM);

  Serial.print("volante: ");
  Serial.print(volante);
  Serial.print(" | acelerador: ");
  Serial.println(acelerador);
}

//definindo a conexão e inscrevendo o esp32 no tópico do broker
void reconnect() {
  while(!client.connected()){
    Serial.print("conectando MQTT");
    digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
    analogWrite(ENA, 0); analogWrite(ENB, 0);
    if(client.connect("claudio")){
      Serial.print("conectado");
      client.subscribe("dados_volante");
    }
    else {
      Serial.print("falhou, codigo: ");
      Serial.print(client.state());
      Serial.println("tentando novamente.......");
      delay(5000);
    }
  }
}

void setup() {
  //monitor serial
  Serial.begin(115200);
  delay(2000);

  //conectando o esp32 à rede WiFi
  WiFi.begin(ssid, senha);
  WiFi.mode(WIFI_STA);

  while(WiFi.status() != WL_CONNECTED){
    delay(500);
    Serial.print(".");
  }

  Serial.println("\n conectado");
  Serial.println("IP do esp:");
  Serial.println(WiFi.localIP());


  //setando o IP e a porta usada para o protocolo assim como definindo o callback
  client.setServer(mqtt_server, mqtt_porta);
  client.setCallback(callback);
 

  //definindo as portas da ponte H como saídas digitais
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  //estado inicial das portas da ponte H
  estadoIN3 = LOW;
  estadoIN4 = LOW;
  estadoIN1 = LOW;
  estadoIN2 = LOW;





}

void loop() {
    if (WiFi.status() != WL_CONNECTED) {
    WiFi.reconnect();
    delay(500);
  }
  if(!client.connected()) reconnect();

  client.loop();

}
