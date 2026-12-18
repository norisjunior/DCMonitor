#pragma once

#include <Arduino.h>
#include <PubSubClient.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <esp_mac.h>

#include "ca_cert.hpp"
#include "config.hpp"
#include "DC_Credencial.hpp"

namespace Comunicacao {

// TLS com verificacao do certificado do broker pela CA do DCMonitor.
WiFiClientSecure clienteSeguro;
PubSubClient clienteMqtt(clienteSeguro);

// Senha MQTT desta placa, lida da NVS no boot (usuario = idDispositivo).
char senhaMqtt[Credencial::TAMANHO_MAXIMO + 1];

char idDispositivo[24];
char topicoTelemetria[64];
char topicoStatus[64];

// MAC da interface Wi-Fi (STA) no formato AA:BB:CC:DD:EE:FF, o que aparece
// no access point, no switch e nos leases do DHCP. Nao e o device_id: este
// imprime o uint64 do eFuse, que guarda os mesmos 6 bytes na ordem inversa.
char macWifi[18];

void configurarIdentidade() {
  // Lido do eFuse, nao do driver: vale antes de o Wi-Fi subir e ate quando
  // a placa espera a credencial sem nunca ligar o radio.
  uint8_t mac[6] = {};
  esp_read_mac(mac, ESP_MAC_WIFI_STA);
  snprintf(macWifi, sizeof(macWifi), "%02X:%02X:%02X:%02X:%02X:%02X",
           mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);

  const uint64_t chipId = ESP.getEfuseMac();

  snprintf(idDispositivo, sizeof(idDispositivo), "esp32-%04X%08X",
           static_cast<uint16_t>(chipId >> 32),
           static_cast<uint32_t>(chipId));

  snprintf(topicoTelemetria, sizeof(topicoTelemetria),
           "%s/%s/data", Config::MQTT_TOPICO_BASE, idDispositivo);

  snprintf(topicoStatus, sizeof(topicoStatus),
           "%s/%s/status", Config::MQTT_TOPICO_BASE, idDispositivo);
}

}  // namespace Comunicacao
