#pragma once
#include "../jsonSerializerDeserializer.h"

namespace Json::Model::MqttConfig
{
	struct MqttConfig : JsonSerializable<MqttConfig>
	{
		std::string MQTT_SERVER_IP;
		int MQTT_PORT;
		std::string MQTT_USER;
		std::string MQTT_PASSWORD;
		std::string MQTT_GYRO_TOPIC;
		std::string MQTT_GYRO_COMMAND_TOPIC;
		std::string MQTT_REACTION_TOPIC;
		std::string MQTT_REACTION_COMMAND_TOPIC;

		NLOHMANN_DEFINE_TYPE_INTRUSIVE(MqttConfig, MQTT_SERVER_IP, MQTT_PORT, MQTT_USER, MQTT_PASSWORD, MQTT_GYRO_TOPIC,
									   MQTT_GYRO_COMMAND_TOPIC, MQTT_REACTION_TOPIC, MQTT_REACTION_COMMAND_TOPIC);
	};
} // namespace Json::Model::MqttConfig
