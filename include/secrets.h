#ifndef SECRETS_H
#define SECRETS_H

//Configurações do WiFi
extern const char* WIFI_SSID;
extern const char* WIFI_SENHA;

//===================================
//MQTT
//===================================

extern const bool USAR_AWS_IOT;

extern const char* MQTT_BROKER;

extern const uint16_t MQTT_PORTA;

extern const char* MQTT_CLIENT_ID;

extern const char* MQTT_USUARIO;
extern const char* MQTT_SENHA;

extern const bool MQTT_TLS;

extern const char MQTT_CERTIFICADO_CA[];

extern const char* TOPICOS_PUBLICAR[];
extern const uint16_t TOTAL_TOPICOS_PUBLICAR;

extern const char* TOPICOS_RECEBER[];
extern const uint16_t TOTAL_TOPICOS_RECEBER;

extern const uint16_t DEBUG_NIVEL_INICIAL;

extern const uint16_t PINO_HABILITA_DEBUG_COMPLETO;

#endif