#pragma once

#include <Logger.h>
#include <PubSubClient.h>
#include <WiFi.h>
#include <string>

#define MESSAGE_PREFIX "MQTT: "

class MQTTClientHandler
{
public:
	MQTTClientHandler() : lastReconnectAttempt(0)
	{
	}

	void begin(const std::string &server, int port, const std::string &user, const std::string &password)
	{
		mqttServer = server;
		mqttPort = port;
		mqttUser = user;
		mqttPassword = password;

		client.setClient(espClient);
		client.setServer(mqttServer.c_str(), mqttPort);

		logger.info(MESSAGE_PREFIX + std::string("MQTT Handler initialized"));
	}

	void setCallback(MQTT_CALLBACK_SIGNATURE)
	{
		client.setCallback(callback);
	}

	void connectToMQTT()
	{
		if(client.connected())
			return;

		logger.info(MESSAGE_PREFIX + std::string("Attempting MQTT connection..."));

		if(client.connect("ESP32Client", mqttUser.c_str(), mqttPassword.c_str()))
		{
			logger.info(MESSAGE_PREFIX + std::string("Connected to MQTT broker"));

			// Ponowne subskrypcje po reconnect
			for(const auto &topic : subscribedTopics)
				client.subscribe(topic.c_str());
		}
		else
		{
			logger.warning(MESSAGE_PREFIX + std::string("Cannot connect to MQTT broker, will retry..."));
		}
	}

	void subscribeTopic(const std::string &topic)
	{
		subscribedTopics.push_back(topic);
		if(client.connected())
		{
			client.subscribe(topic.c_str());
			logger.info(MESSAGE_PREFIX + std::string("Subscribed to topic: " + topic));
		}
	}

	void publishData(const std::string &topic, const std::string &payload)
	{
		if(client.connected())
		{
			client.publish(topic.c_str(), payload.c_str());
			logger.debug(MESSAGE_PREFIX + std::string("Message sent: " + payload + " to topic: " + topic));
		}
		else
		{
			logger.warning(MESSAGE_PREFIX + std::string("Cannot send message, MQTT disconnected"));
		}
	}

	bool isConnected()
	{
		return client.connected();
	}

	// Wywoływać w osobnym tasku FreeRTOS lub pętli głównej co 10–50 ms
	void loop()
	{
		// co 5 sekund próbuj reconnect, jeśli nie połączony
		if(!client.connected())
		{
			unsigned long now = millis();
			if(now - lastReconnectAttempt > 5000)
			{
				lastReconnectAttempt = now;
				connectToMQTT();
			}
		}

		client.loop();
	}

private:
	std::string mqttServer;
	int mqttPort;
	std::string mqttUser;
	std::string mqttPassword;

	WiFiClient espClient;
	PubSubClient client;
	Logger logger;

	unsigned long lastReconnectAttempt;
	std::vector<std::string> subscribedTopics;
};
