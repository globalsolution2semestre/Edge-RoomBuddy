<h1 align="center">🏡 RoomBuddy: Edge Computing para Bem-Estar e Sustentabilidade no Futuro do Trabalho</h1>

## 📘 Descrição Geral

O **RoomBuddy** é um sistema de monitoramento de **Bem-Estar e Eficiência Energética** baseado em **Edge Computing (ESP32)**, projetado para o cenário do **Futuro do Trabalho** (híbrido e remoto). Ele atua como um assistente inteligente que garante a ergonomia do colaborador e otimiza o consumo de energia do ambiente.

O sistema utiliza um **ESP32** para coletar dados de sensores (postura, presença e luminosidade) e tomar decisões em tempo real, como alertar sobre má postura ou desligar luzes. Os dados são enviados via **MQTT** para um servidor local em **Python/Flask**, que hospeda um **dashboard interativo** e permite o **controle remoto** dos dispositivos (LEDs).

📍 **Tema:** O Futuro do Trabalho (ODS 8 e ODS 9).

---

## 💡 Problema e Solução (Requisito do Professor)

### O Problema

O futuro do trabalho, embora híbrido e tecnológico, gera desafios inéditos de **saúde** e **sustentabilidade**. Colaboradores em *home office* lutam contra o **desconforto ergonômico** (má postura) e o **esgotamento (burnout)**, enquanto a gestão de energia em espaços híbridos é frequentemente **ineficiente**, gerando custos e impactando a sustentabilidade.

A dor do mercado é tripla:
1.  Dificuldade em garantir o bem-estar e a saúde dos colaboradores em ambientes de trabalho dispersos.
2.  Urgência em promover a sustentabilidade e a economia verde, otimizando o consumo de energia.
3.  Falta de feedback ativo e imediato sobre a ergonomia e o bem-estar do colaborador.

### A Solução: RoomBuddy

O **RoomBuddy** é um sistema de monitoramento que ataca diretamente esses problemas:

*   **Monitoramento Ergonômico (Postura):** Utiliza um sensor de pressão (simulado por potenciômetro) e um sensor ultrassônico para detectar se o usuário está sentado e se sua postura está correta. O alerta é dado através de um **LED vermelho**.
*   **Eficiência Energética (Luminosidade):** Usa um LDR para verificar a luminosidade do ambiente e desliga automaticamente os LEDs (simulando luzes) se o ambiente estiver claro e o usuário ausente.
*   **Controle Remoto:** Permite o controle manual dos LEDs através do dashboard web via MQTT.

---

## 👤 Persona

**Ana Lúcia - "A Colaboradora Híbrida Produtiva"**
*   **Perfil:** 35 anos, Analista de Dados Sênior, trabalha 3 dias de casa.
*   **Dores:** Dores nas costas (má postura), dificuldade em fazer pausas, preocupação com o consumo de energia em casa.
*   **Valor Entregue:** O RoomBuddy entrega a Ana a tranquilidade de um ambiente de trabalho que cuida de sua saúde e a certeza de que ela está contribuindo ativamente para a eficiência e sustentabilidade.

---

## 🧠 Objetivos do Projeto

*   Garantir o bem-estar do colaborador através do monitoramento de postura em tempo real.
*   Promover a eficiência energética com automação baseada em presença e luminosidade.
*   Utilizar **Edge Computing (ESP32)** para tomada de decisão rápida (alertas de postura e controle de luzes).
*   Implementar comunicação **MQTT** para troca de dados entre o Edge e o Servidor.
*   Desenvolver um **Dashboard Web (Python/Flask)** para visualização dos dados e controle remoto.

---

## 🧰 Ferramentas Utilizadas
| Categoria | Ferramenta / Tecnologia |
|------------|--------------------------|
| 🧱 **Hardware / Simulação** | ESP32 DevKit, Wokwi Simulator |
| 💻 **Desenvolvimento** | Arduino IDE, Python (Flask), JavaScript (Chart.js) |
| ⚙️ **Comunicação** | MQTT, Broker Mosquitto, MyMQTT (Android) |
| 🧠 **Back-end IoT** | FIWARE (Orion Context Broker + IoT Agent MQTT + STH-Comet) |
| 🖥️ **Dashboard** | Flask-SocketIO, paho-mqtt, Chart.js |
| 🐳 **Containerização** | Docker e Docker Compose |
| 📂 **Controle de Versão** | Git, Git Bash e GitHub |
| 💬 **Linguagem** | Arduino (C/C++), Python |

---

## ⚙️ Componentes Utilizados
| Componente | Quantidade | Função |
|-------------|-------------|--------|
| **ESP32 DevKit** | 1 | Microcontrolador principal |
| **Potenciômetro (simulando sensor de pressão)** | 1 | Detecta presença de pessoa |
| **LDR** | 1 | Detecta luminosidade do ambiente |
| **HC-SR04 (Ultrassônico)** | 1 | Mede distância entre cadeira e pessoa |
| **LED Vermelho** | 1 | Indica má postura detectada |
| **LED Brancos** | 3 | Indica as lâmpadas do ambiente |
| **Resistores 220Ω** | 4 | Limita corrente dos LEDs |
| **Protoboard + Jumpers** | — | Montagem do circuito |

---

## 🔌 Esquema de Ligação e Componentes

O circuito utiliza um ESP32 para interagir com os sensores e LEDs.

| Componente | Função | Pino ESP32 (GPIO) |
| :--- | :--- | :--- |
| **Potenciômetro** | Simula Sensor de Pressão (Cadeira) | 34 (ADC) |
| **LDR** | Sensor de Luminosidade | 35 (ADC) |
| **HC-SR04 (Ultrassônico)** | Sensor de Distância (Postura) | Trig: 5, Echo: 18 |
| **LED Vermelho** | Alerta de Má Postura | 2 |
| **LEDs Brancos (3x)** | Simulam Iluminação do Ambiente | 4, 17, 16 |

🖼️ *Diagrama de Montagem:*  
<img src="./imagens/montagem.png" width="550">

---

## 🛰️ Fluxo de Dados IoT

```
[Sensores (Pressão, Distância, Luminosidade)] → [ESP32 (Edge Computing)] → [Broker MQTT] → [Servidor Python/Flask] → [Dashboard Web]
                                                                                                      ↑
                                                                                          [Comando ON/OFF via MQTT]
```

- O **ESP32** coleta os dados dos sensores, aplica a lógica de Edge Computing (ex: verifica má postura ou excesso de luminosidade) e envia os dados de status via **MQTT** para o servidor.
- O **Servidor Python/Flask** recebe os dados, armazena o histórico e os disponibiliza para o **Dashboard Web** via endpoint HTTP.
- O **Dashboard** permite o envio de comandos de controle (Ligar/Desligar LEDs) que são publicados via **MQTT** e recebidos pelo **ESP32**.

---

## 🧾 Estrutura dos Dados (JSON)

Os dados são publicados pelo ESP32 em formato JSON nos tópicos de status.

### Tópico: `roombuddy/status/postura`

| Campo | Tipo | Descrição | Exemplo |
| :--- | :--- | :--- | :--- |
| `posture` | String | Status da postura (BOA_POSTURA, MA_POSTURA, AUSENTE) | `"MA_POSTURA"` |
| `distance` | Integer | Distância medida pelo HC-SR04 (cm) | `35` |
| `pressure` | Integer | Valor ADC do potenciômetro (simulando pressão) | `1250` |

### Tópico: `roombuddy/status/luminosity`

| Campo | Tipo | Descrição | Exemplo |
| :--- | :--- | :--- | :--- |
| `luminosity` | Integer | Valor ADC do LDR | `450` |
| `led_status` | String | Estado atual dos LEDs (LIGADO, DESLIGADO) | `"LIGADO"` |
| `action` | String | Ação que levou ao estado (MANUAL, AUTOMATICO, NENHUMA) | `"AUTOMATICO"` |

---

## 🛰️ Explicação Técnica: MQTT e Endpoints

O RoomBuddy utiliza uma arquitetura híbrida onde o **Edge (ESP32)** se comunica com o **Servidor (Python/Flask)** exclusivamente via **MQTT**, e o **Dashboard (Frontend)** se comunica com o **Servidor** via **Endpoints HTTP (REST)**.

### 📡 Tópicos MQTT (Comunicação Edge ↔ Servidor)

O ESP32 é o **Publisher** dos dados de status e o **Subscriber** dos comandos de controle. O servidor Python/Flask é o inverso.

| Tipo | Tópico | Descrição | Payload (Exemplo) |
| :--- | :--- | :--- | :--- |
| **Publicação (ESP32)** | `roombuddy/status/postura` | Status de presença e postura (distância e pressão). | `{"posture":"BOA_POSTURA", "distance":35, "pressure":1250}` |
| **Publicação (ESP32)** | `roombuddy/status/luminosity` | Status de luminosidade e estado dos LEDs. | `{"luminosity":450, "led_status":"LIGADO", "action":"NENHUMA"}` |
| **Inscrição (ESP32)** | `roombuddy/control/led` | Recebe comandos ON/OFF para controle manual dos LEDs. | `ON` ou `OFF` |

### 🌐 Endpoints HTTP (Comunicação Dashboard ↔ Servidor Flask)

O Dashboard (Frontend) utiliza chamadas HTTP para buscar dados e enviar comandos para o servidor Flask.

| Método | Endpoint | Descrição |
| :--- | :--- | :--- |
| **GET** | `/data` | Retorna os dados mais recentes e o histórico para atualização do dashboard e gráficos. |
| **GET** | `/control_led/<action>` | Envia o comando ON ou OFF para o servidor, que o publica no tópico MQTT `roombuddy/control/led`. |

---

## 💡 Comandos Disponíveis via MQTT

O sistema responde a comandos enviados ao tópico de controle.

| Comando | Tópico | Ação |
| :--- | :--- | :--- |
| `ON` | `roombuddy/control/led` | Liga os LEDs brancos do ambiente. |
| `OFF` | `roombuddy/control/led` | Desliga os LEDs brancos do ambiente. |

💬 **Exemplo (MyMQTT / MQTT Explorer):**
```
Tópico: roombuddy/control/led
Mensagem: ON
```

---

## 🔔 Como se Inscrever e Testar no MQTT

Este guia assume que o seu **ESP32** já está conectado ao **Broker MQTT** e publicando dados.

### 🧩 Via Aplicativo **MyMQTT (Android) ou MQTT Explorer**

1.  **Conecte-se ao Broker MQTT:**
    *   **Host:** `SEU_BROKER_MQTT` (Ex: `broker.hivemq.com`)
    *   **Porta:** `1883`

2.  **Para Monitorar o Status de Postura:**
    *   Vá em **Subscribe** (*Inscrever-se*).
    *   Adicione o tópico: **`roombuddy/status/postura`**
    *   **Ação:** Você receberá mensagens em formato **JSON**, por exemplo:
        ```json
        {
          "posture": "MA_POSTURA",
          "distance": 65,
          "pressure": 1100
        }
        ```

3.  **Para Monitorar o Status de Luminosidade e LEDs:**
    *   Vá em **Subscribe** e adicione o tópico: **`roombuddy/status/luminosity`**
    *   **Ação:** Você receberá mensagens em formato **JSON**, por exemplo:
        ```json
        {
          "luminosity": 350,
          "led_status": "DESLIGADO",
          "action": "AUTOMATICO"
        }
        ```

4.  **Para Enviar Comandos (Controle via MQTT):**
    *   Vá em **Publish** (*Publicar*).
    *   Use o tópico de comando: **`roombuddy/control/led`**
    *   No campo **Message** (*Mensagem*), envie um dos comandos: `ON` ou `OFF`.

🖼️ **Tópicos subscribe:**  
<img src="./imagens/subscribe.jpg" width="185">

🖼️ **Tópicos publish:**  
<img src="./imagens/publish.jpg" width="185">

---

## ⚙️ Instruções de Uso e Replicação

### 1. Configuração do ESP32 (C++)

1.  **Instale as Bibliotecas:**
    *   `PubSubClient` (para MQTT)
    *   `Ultrasonic` (para o sensor HC-SR04)
2.  **Edite as Configurações:** No arquivo `RoomBuddy_ESP32.ino`, altere as credenciais de rede e do broker MQTT:
    ```cpp
    // === CONFIGURAÇÕES EDITÁVEIS ===
    const char* SSID        = "SEU_WIFI_SSID";
    const char* PASSWORD    = "SUA_SENHA_WIFI";
    const char* BROKER_MQTT = "SEU_BROKER_MQTT";
    ```
3.  **Upload:** Faça o upload do código para o seu ESP32.

### 2. Configuração do Servidor Python/Flask

1.  **Instale as Dependências:**
    ```bash
    pip3 install flask paho-mqtt
    ```
2.  **Edite as Configurações:** No arquivo `roombuddy_server.py`, altere o endereço do broker MQTT:
    ```python
    # === CONFIGURAÇÕES MQTT ===
    MQTT_BROKER = 'SEU_BROKER_MQTT'
    ```
3.  **Estrutura de Arquivos:** Certifique-se de que a estrutura de pastas esteja correta:
    ```
    📦 RoomBuddy
    ├── roombuddy_server.py
    ├── 📁 templates
    │   └── dashboard.html
    └── ...
    ```
4.  **Execução:**
    ```bash
    python roombuddy_server.py
    ```
5.  **Acesso:** Abra seu navegador em `http://127.0.0.1:5000`.

---

## 💻 Dashboard de Monitoramento em Tempo Real

O dashboard web exibe os dados de bem-estar e eficiência energética, consumindo os dados do servidor Flask.

### 🛠️ Tecnologias do Dashboard
| Componente | Tecnologia | Função |
|------------|------------|--------|
| **Backend**| Python (Flask) | Servidor web para hospedar o dashboard |
| **Comunicação**| paho-mqtt | Cliente MQTT para receber dados dos tópicos |
| **Tempo Real**| Flask-SocketIO | Atualização dinâmica dos dados no navegador |
| **Frontend** | HTML, CSS (Bootstrap) | Interface web responsiva |
| **Visualização**| Chart.js | Gráficos de distância, pressão na cadeira e luminosidade do ambiente |

### 📊 Funcionalidades do Dashboard

1.  **Status em Tempo Real:** Postura (Boa/Má), Presença (Sim/Não), Luminosidade (Valor ADC), Status dos LEDs.
2.  **Gráfico 1: Distância e Postura:** Exibe a distância medida pelo HC-SR04 ao longo do tempo.
3.  **Gráfico 2: Pressão na Cadeira:** Exibe o valor do potenciômetro (pressão) ao longo do tempo.
4.  **Gráfico 3: Luminosidade do Ambiente:** Exibe o valor do LDR (luminosidade) ao longo do tempo.
5.  **Controle Remoto:** Botões para Ligar/Desligar LEDs.

🖼️ *Exemplo de interface do dashboard:*  
<img src="./imagens/dashboard1.png" width="600">
<img src="./imagens/dashboard2.png" width="600">
<img src="./imagens/dashboard3.png" width="600">

---

## 🧪 Testes e Validação

- ✅ **Edge Computing:** Decisão de alerta de postura e desligamento de luzes realizada no ESP32.
- ✅ **Comunicação MQTT:** Publicação e assinatura de tópicos funcionais entre ESP32 e Servidor Python.
- ✅ **Dashboard Web:** Visualização em tempo real dos 3 gráficos solicitados.

*   [**Link para o Wokwi (Simulação do Circuito)**](https://wokwi.com/projects/448198297530368001)
*   [**Link para o Vídeo Explicativo**](https://youtu.be/KrIdDTglryQ)

🖼️ *Exemplo de saída serial:*  
<img src="./imagens/serial.png" width="450">

🖼️ *Exemplo de publicação via MQTT:*  
<img src="./imagens/mqtt_teste.jpg" width="220">

---

## 🗂️ Estrutura do Projeto

```
📁 RoomBuddy
├── 📁 dashboard
│   ├── roombuddy_server.py     # Backend (Flask + MQTT)
│   └── 📁 templates
│       └── dashboard.html      # Frontend (HTML + Chart.js)
├── 📁 imagens
│   ├── dashboard1.png          # Interface do dashboard
│   ├── dashboard2.png          # Interface do dashboard
│   ├── dashboard3.png          # Interface do dashboard
│   ├── montagem.png            # Circuito e ligações
│   ├── mqtt_teste.jpg          # Teste de comunicação MQTT
│   ├── publish.jpg             # Tópicos do publish
│   ├── serial.png              # Saída serial no teste prático
│   ├── subscribe.jpg           # Tópicos do subscribe
├── 📁 src
│   └── main.ino                # Código C++ para o ESP32
└── README.md                   # Documentação principal
```

---

## 🧱 Integração com FIWARE (Orion Context Broker, STH-Comet e IoT Agent MQTT)
O projeto pode ser integrado ao **FIWARE** utilizando o **Orion Context Broker** para armazenar e gerenciar os dados enviados via MQTT.  
Essa configuração inclui a criação de uma **máquina virtual (VM)**, execução de containers via **Docker Compose** e testes no **Postman**.

📺 **Assista ao vídeo tutorial completo com o passo a passo:**  
👉 [Tutorial FIWARE + Docker + Postman (YouTube)](https://youtu.be/aT_5PpQ0mRk?si=AMZZoOOsoBCV9-i2)

---

## 👨‍💻 Autores 
**Guilherme de Araújo Moreira — 561848** 

**João Vitor Parizotto Rocha — 562719** 

**Yan Breno Barutti Conceição — 566412**  

FIAP — Engenharia de Software  
📅 *RoomBuddy — Edge Computing (2025)*
