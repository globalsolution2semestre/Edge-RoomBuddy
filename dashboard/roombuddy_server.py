import json
import time
import threading
import os
from datetime import datetime

from flask import Flask, render_template, jsonify
from paho.mqtt import client as mqtt_client


# ============================
# CONFIGURAÇÕES MQTT
# Define broker, porta, tópicos usados pelo ESP32 e ID do cliente MQTT.
# ============================
MQTT_BROKER = 'test.mosquitto.org'
MQTT_PORT = 1883
TOPICO_POSTURA = "roombuddy/status/postura"
TOPICO_LUMINOSIDADE = "roombuddy/status/luminosity"
TOPICO_LED_CONTROL = "roombuddy/control/led"
CLIENT_ID = f'flask-mqtt-{time.time()}'


# ============================
# ESTADOS DO SISTEMA
# Guarda últimos dados recebidos e histórico para gráficos.
# ============================
latest_data = {
    "posture": {"posture": "AGUARDANDO DADOS", "distance": 0, "pressure": 0, "timestamp": datetime.now().isoformat()},
    "luminosity": {"luminosity": 0, "led_status": "AGUARDANDO DADOS", "action": "NENHUMA",
                   "timestamp": datetime.now().isoformat()}
}

history_data = {
    "distance": [],
    "pressure": [],
    "luminosity": []
}

MAX_HISTORY = 60
mqtt_client_instance = None
mqtt_conectado = False


# ============================
# INICIALIZAÇÃO DO FLASK
# ============================
app = Flask(__name__)


# ============================
# CALLBACKS MQTT
# Tratam conexão, desconexão e mensagens recebidas.
# ============================
def on_connect(client, userdata, flags, rc):
    global mqtt_conectado
    if rc == 0:
        mqtt_conectado = True
        print("✅ Conectado ao Broker MQTT!")

        # Inscreve nos tópicos usados pelo ESP32
        client.subscribe(TOPICO_POSTURA)
        client.subscribe(TOPICO_LUMINOSIDADE)
    else:
        mqtt_conectado = False
        print(f"❌ Falha ao conectar: {rc}")


def on_disconnect(client, userdata, rc):
    global mqtt_conectado
    mqtt_conectado = False
    print(f"MQTT desconectado. Código: {rc}")


def on_message(client, userdata, msg):
    """Processa mensagens recebidas e atualiza estados."""
    global latest_data, history_data

    try:
        payload = json.loads(msg.payload.decode())
        payload["timestamp"] = datetime.now().isoformat()

        # Dados de postura (distância / pressão)
        if msg.topic == TOPICO_POSTURA:
            latest_data["posture"] = payload

            history_data["distance"].append({"time": datetime.now().strftime("%H:%M:%S"),
                                             "value": payload.get("distance", 0)})
            history_data["pressure"].append({"time": datetime.now().strftime("%H:%M:%S"),
                                             "value": payload.get("pressure", 0)})

        # Dados de luminosidade + status do LED
        elif msg.topic == TOPICO_LUMINOSIDADE:
            latest_data["luminosity"] = payload

            history_data["luminosity"].append({"time": datetime.now().strftime("%H:%M:%S"),
                                               "value": payload.get("luminosity", 0)})

        # Limita tamanho do histórico
        for key in history_data:
            if len(history_data[key]) > MAX_HISTORY:
                history_data[key].pop(0)

    except json.JSONDecodeError:
        print("Erro ao decodificar JSON.")
    except Exception as e:
        print(f"Erro ao processar mensagem: {e}")


# ============================
# PUBLICAÇÃO MQTT
# Envia comandos para o ESP32 (ex: ON/OFF do LED)
# ============================
def publish(client, topic, message):
    if not client or not mqtt_conectado:
        print("❌ MQTT desconectado. Não foi possível publicar.")
        return

    result = client.publish(topic, message)
    if result[0] == 0:
        print(f"📤 Enviado `{message}` para `{topic}`")
    else:
        print(f"❌ Falha ao enviar para `{topic}`")


# ============================
# THREAD DO CLIENTE MQTT
# Mantém o loop MQTT rodando paralelo ao Flask.
# ============================
def mqtt_thread_loop():
    global mqtt_client_instance
    mqtt_client_instance = mqtt_client.Client(client_id=CLIENT_ID)
    mqtt_client_instance.on_connect = on_connect
    mqtt_client_instance.on_disconnect = on_disconnect
    mqtt_client_instance.on_message = on_message

    try:
        print(f"Conectando ao broker MQTT: {MQTT_BROKER}:{MQTT_PORT}")
        mqtt_client_instance.connect(MQTT_BROKER, MQTT_PORT, 60)
        mqtt_client_instance.loop_start()
    except Exception as e:
        print(f"Erro na thread MQTT: {e}")


# ============================
# ROTAS FLASK
# ============================
@app.route('/')
def index():
    """Renderiza o dashboard principal."""
    return render_template('dashboard.html', latest_data=latest_data)


@app.route('/data')
def get_data():
    """Retorna os dados para o dashboard (últimos + histórico)."""
    return jsonify({
        "latest": latest_data,
        "history": history_data,
        "mqtt_conectado": mqtt_conectado
    })


@app.route('/control_led/<action>')
def control_led(action):
    """Controla o LED manualmente pelo dashboard."""
    if mqtt_client_instance and action.upper() in ["ON", "OFF"]:
        publish(mqtt_client_instance, TOPICO_LED_CONTROL, action.upper())

        # Feedback local imediato
        latest_data["luminosity"]["led_status"] = action.upper()
        latest_data["luminosity"]["action"] = "MANUAL"
        latest_data["luminosity"]["timestamp"] = datetime.now().isoformat()

        return jsonify({"status": "success", "message": f"Comando {action.upper()} enviado."})

    return jsonify({"status": "error", "message": "Ação inválida ou MQTT desconectado."})


# ============================
# EXECUÇÃO PRINCIPAL
# ============================
if __name__ == '__main__':
    print("Iniciando thread MQTT...")
    mqtt_thread_loop()

    time.sleep(2)

    print("\n--- COMO EXECUTAR ---")
    print("1. pip install flask paho-mqtt")
    print(f"2. python3 {os.path.basename(__file__)}")
    print("3. Acesse: http://127.0.0.1:5000\n")

    app.run(host='0.0.0.0', port=5000, debug=True, use_reloader=False)
