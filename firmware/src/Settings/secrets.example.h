#pragma once
// Copy this file to secrets.h (same folder) and fill in your values.
// secrets.h is listed in .gitignore, so your credentials never end up in the repository.

#define WIFI_SSID "your-wifi-ssid"
#define WIFI_PASSWORD "your-wifi-password"

// MQTT broker (the Mosquitto container from /server)
#define MQTT_SERVER_IP "192.168.1.10"
#define MQTT_PORT_STR "1883"
#define MQTT_USER "mqttuser"
#define MQTT_PASSWORD "mqttpassword"
