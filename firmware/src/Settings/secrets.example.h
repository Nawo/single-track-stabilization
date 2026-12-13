#pragma once
// Copy this file to secrets.h (same folder) and fill in your values.
// secrets.h is listed in .gitignore, so your credentials never end up in the repository.

#define SECRET_WIFI_SSID "your-wifi-ssid"
#define SECRET_WIFI_PASSWORD "your-wifi-password"

// MQTT broker (the Mosquitto container from /server)
#define SECRET_MQTT_SERVER_IP "192.168.1.10"
#define SECRET_MQTT_PORT_STR "1883"
#define SECRET_MQTT_USER "mqttuser"
#define SECRET_MQTT_PASSWORD "mqttpassword"
