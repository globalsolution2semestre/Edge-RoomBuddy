#include <WiFi.h>
#include <PubSubClient.h>
#include <Ultrasonic.h>

// === CONFIGURAÇÕES EDITÁVEIS ===
const char* SSID        = "Wokwi-GUEST";        // Nome da rede Wi-Fi
const char* PASSWORD    = "";                   // Senha do Wi-Fi
const char* BROKER_MQTT = "test.mosquitto.org";  // Endereço do Broker MQTT (Ex: "broker.hivemq.com")
const int   BROKER_PORT = 1883;                 // Porta MQTT

// === PINOS DO HARDWARE (Atualizados pelo usuário) ===
#define PIN_POTENTIOMETER 34  // Potenciômetro (AnalogRead) - Simula Sensor de Pressão/Postura
#define PIN_LED_RED       2   // LED Vermelho (Alerta de Má Postura)
#define PIN_TRIG          5   // HC-SR04 Trig
#define PIN_ECHO          18  // HC-SR04 Echo
#define PIN_LDR           35  // LDR (AnalogRead) - Sensor de Luminosidade
#define PIN_LED_WHITE_1   4   // LED Branco 1
#define PIN_LED_WHITE_2   17  // LED Branco 2
#define PIN_LED_WHITE_3   16  // LED Branco 3

// === PARÂMETROS DO SISTEMA ===
const int LIMIAR_PRESSAO_SENTADO   = 1000; // Valor ADC para considerar "sentado" (ajustar)
const int LIMIAR_MA_POSTURA_DIST   = 50; // Distância em cm para "má postura" (ajustar)
const int LIMIAR_LUMINOSIDADE_CLARO = 500; // Valor ADC para considerar "ambiente claro" (ajustar)
const long INTERVALO_CHECK_MS      = 1000; // Intervalo de checagem da lógica (1 segundo)

// === TÓPICOS MQTT ===
const char* TOPICO_POSTURA      = "roombuddy/status/postura"; // Publica status de postura
const char* TOPICO_LUMINOSIDADE = "roombuddy/status/luminosity";   // Publica status de luminosidade
const char* TOPICO_LED_CONTROL  = "roombuddy/control/led"; // Recebe comando ON/OFF para LEDs
const char* ID_MQTT             = "RoomBuddy_ESP32"; // ID do dispositivo MQTT

// === OBJETOS ===
WiFiClient espClient;
PubSubClient MQTT(espClient);
Ultrasonic ultrasonic(PIN_TRIG, PIN_ECHO); // Inicializa o objeto Ultrasonic

// === VARIÁVEIS GLOBAIS ===
bool ledsBrancosAcesos = true;
unsigned long tempoUltimaChecagem = 0;

// === FUNÇÕES DE CONEXÃO ===

void initWiFi() {
  Serial.print("Conectando-se à rede: ");
  Serial.println(SSID);

  WiFi.begin(SSID, PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.print("✅ Wi-Fi conectado! IP: ");
  Serial.println(WiFi.localIP());
}

void initMQTT() {
  MQTT.setServer(BROKER_MQTT, BROKER_PORT);
  MQTT.setCallback(callback);
}

void reconnectMQTT() {
  while (!MQTT.connected()) {
    Serial.print("Tentando conectar ao Broker MQTT: ");
    Serial.println(BROKER_MQTT);

    if (MQTT.connect(ID_MQTT)) {
      Serial.println("✅ Conectado ao Broker MQTT!");

      MQTT.subscribe(TOPICO_LED_CONTROL);
      Serial.print("🛰 Assinado no tópico de controle.");
    } else {
      Serial.print("❌ Falha na conexão. Código de erro: ");
      Serial.println(MQTT.state());
      delay(5000);
    }
  }
}

void verificaConexoes() {
  if (WiFi.status() != WL_CONNECTED) initWiFi();
  if (!MQTT.connected()) reconnectMQTT();
}

// === FUNÇÕES DE CONTROLE DE HARDWARE ===

void setLedsBrancos(bool estado) {
  digitalWrite(PIN_LED_WHITE_1, estado ? HIGH : LOW);
  digitalWrite(PIN_LED_WHITE_2, estado ? HIGH : LOW);
  digitalWrite(PIN_LED_WHITE_3, estado ? HIGH : LOW);
  ledsBrancosAcesos = estado;
}

void setLedVermelho(bool estado) {
  digitalWrite(PIN_LED_RED, estado ? HIGH : LOW);
}

// === FUNÇÕES DE LEITURA DE SENSORES ===

long medirDistanciaCM() {
  return ultrasonic.read();
}

int lerPressao() {
  return analogRead(PIN_POTENTIOMETER);
}

int lerLuminosidade() {
  return analogRead(PIN_LDR);
}

// === CALLBACK (recebimento de comandos MQTT) ===

void callback(char* topic, byte* payload, unsigned int length) {
  String msg;
  for (unsigned int i = 0; i < length; i++) {
    msg += (char)payload[i];
  }
  msg.trim();
  Serial.print("📩 Mensagem recebida no tópico ");
  Serial.print(topic);
  Serial.print(": ");
  Serial.println(msg);

  // Controle de LEDs (Comando do Dashboard)
  if (String(topic) == TOPICO_LED_CONTROL) {
    if (msg.equals("ON")) {
      setLedsBrancos(true);
      Serial.println("💡 LEDs Brancos Ligados por Comando.");
    } else if (msg.equals("OFF")) {
      setLedsBrancos(false);
      Serial.println("⚫ LEDs Brancos Desligados por Comando.");
    }
  }

}

// === LÓGICA PRINCIPAL DO ROOMBUDDY ===

void logicaRoomBuddy() {
  int valorPressao = lerPressao();
  bool estaSentado = valorPressao > LIMIAR_PRESSAO_SENTADO;

  // 1. Lógica de Postura (Se estiver sentado)
  if (estaSentado) {
    long distanciaCM = medirDistanciaCM();
    bool maPostura = distanciaCM > LIMIAR_MA_POSTURA_DIST;

    setLedVermelho(maPostura);

    // Envia status de postura via MQTT
    String statusPostura = maPostura ?
      "MA_POSTURA" : "BOA_POSTURA";

    // Constrói o payload JSON usando concatenação de String
    String payload = "{";
    payload += "\"posture\":\"" + statusPostura + "\",";
    payload += "\"distance\":" + String(distanciaCM) + ",";
    payload += "\"pressure\":" + String(valorPressao);
    payload += "}";

    MQTT.publish(TOPICO_POSTURA, payload.c_str());

    Serial.printf("🧍 Postura: %s | Distância: %ld cm | Pressão: %d\n", statusPostura.c_str(), distanciaCM, valorPressao);
  } else {
    // 2. Lógica de Ausência e Luminosidade (Se não estiver sentado)

    // Publicar o status de AUSENTE para garantir que o dashboard atualize
    setLedVermelho(false);

    int valorLuminosidade = lerLuminosidade();
    bool ambienteClaro = valorLuminosidade > LIMIAR_LUMINOSIDADE_CLARO;

    String acao = "NENHUMA";
    if (ledsBrancosAcesos && ambienteClaro) {
      // Se os LEDs estiverem ligados E o ambiente estiver claro, desliga os LEDs
      setLedsBrancos(false);
      acao = "DESLIGOU_AUTOMATICO";
    }

    // Publica status de AUSENTE no tópico de POSTURA
    String payloadPostura = "{";
    payloadPostura += "\"posture\":\"AUSENTE\",";
    payloadPostura += "\"distance\":0,";
    payloadPostura += "\"pressure\":" + String(valorPressao); // Envia a leitura real (baixa)
    payloadPostura += "}";
    MQTT.publish(TOPICO_POSTURA, payloadPostura.c_str());

    // Envia status de luminosidade via MQTT
    String statusLed = ledsBrancosAcesos ?
      "LIGADO" : "DESLIGADO";

    // Constrói o payload JSON de Luminosidade
    String payloadLuminosidade = "{";
    payloadLuminosidade += "\"luminosity\":" + String(valorLuminosidade) + ",";
    payloadLuminosidade += "\"led_status\":\"" + statusLed + "\",";
    payloadLuminosidade += "\"action\":\"" + acao + "\"";
    payloadLuminosidade += "}";

    MQTT.publish(TOPICO_LUMINOSIDADE, payloadLuminosidade.c_str());

    Serial.printf("🪑 Ausente | Luminosidade: %d | LEDs Brancos: %s | Pressão: %d\n", valorLuminosidade, statusLed.c_str(), valorPressao);
  }
}

// === SETUP ===

void setup() {
  Serial.begin(115200);
  Serial.println("⚙️ Iniciando RoomBuddy...");

  // Configuração dos pinos de saída
  pinMode(PIN_LED_RED, OUTPUT);
  pinMode(PIN_LED_WHITE_1, OUTPUT);
  pinMode(PIN_LED_WHITE_2, OUTPUT);
  pinMode(PIN_LED_WHITE_3, OUTPUT);

  // Estado inicial: LEDs brancos ligados, LED vermelho desligado
  setLedsBrancos(true);
  setLedVermelho(false);

  initWiFi();
  initMQTT();
  reconnectMQTT(); // Conecta inicialmente
}

// === LOOP PRINCIPAL ===

void loop() {
  verificaConexoes();
  MQTT.loop();

  unsigned long agora = millis();

  // Checa a lógica do RoomBuddy no intervalo definido
  if (agora - tempoUltimaChecagem >= INTERVALO_CHECK_MS) {
    tempoUltimaChecagem = agora;
    logicaRoomBuddy();
  }
}