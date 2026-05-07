#include <Arduino.h>
#include <PubSubClient.h>
#include <arduinoJson.h>

#include "mqttManager.h"
#include "WiFiManager.h"
#include "DebugManager.h"

const int PinLampada = 20;
const char TOPICO_COMANDO[] = "senai134/marcusVini/esp32/comando";

String horario;

void tratarMensagemRecebida(const char *topico, const String &mensagem);
void tratarJsonComando(const String &mensagem);
void controleDaLampada();

void setup()
{
  conectarMQTT();
  configurarDebug();
  conectarWiFi();
  configurarMQTT();
  registrarCallbackMensagem(tratarMensagemRecebida);
  pinMode(PinLampada, OUTPUT);
  controleDaLampada();
}

void loop()
{
  garantirMQTTConectado();
  loopMQTT();
  garantirWiFiConectado();
}

void tratarMensagemRecebida(const char *topico, const String &mensagem)
{
  debugInfo("==============================");
  debugInfo("Mensagem recebida na aplicação");
  debugInfo("==============================");

  if (topico = nullptr)
  {
    debugErro("Tópico MQTT inválido.");
    return;
  }

  debugInfo("Tópico" + String(topico));
  debugInfo("Mensagem: " + mensagem);

  if (strcmp(topico, TOPICO_COMANDO) == 0)
  {
    tratarJsonComando(mensagem);
    return;
  }

  debugErro("Tópico não tratado: " + String(topico));
}

void tratarJsonComando(const String &mensagem)
{
  JsonDocument doc;

  DeserializationError erro = deserializeJson(doc, mensagem);

  if (erro)
  {
    debugErro("Erro ao interpretar JSON");
    debugErro(erro.c_str());
    return;
  }

  if(!erro)
  {
    horario = doc["location"] ["localtime"].as<int>();
    horario.substring(11);
  }
}

void controleDaLampada()
{
  if(horario == "18:00")
  {
    digitalWrite(20, HIGH);
    debugInfo("Lampada Ligada");
  }

  else if (horario == "00:00")
  {
    digitalWrite(20, LOW);
   debugInfo("Lampada desligada");
  }

  else 
  {
    debugInfo("Lampada Desligada Por causa do Horario");
  }
}
