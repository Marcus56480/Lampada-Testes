#ifndef MQTT_MANAGER_H
#define MQTT_MANAGER_H

#include <Arduino.h>

void configurarMQTT();
void conectarMQTT();
void garantirMQTTConectado();
void loopMQTT();

void publicarMensagem(const char* topico, const char* mensagem);

bool mqttEstaConectado();

const char* obterTopicoPublicacao(int indiceTopico);
const char* obtrTopicoRecebimento(int indiceTopico);
int obterTotalTopicosRecebimento();

typedef void (*CallbackMensagemMQTT)(const char* topico, const String& mensagem);

void registrarCallbackMensagem(CallbackMensagemMQTT callback);

void publicarMensagemNoTopico(int indiceTopico, const char* mensagem);

#endif