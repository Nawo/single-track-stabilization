#include "Json/jsonModels.h"
#include <gtest/gtest.h>

using namespace Json::Model;

TEST(JsonSerializableTest, SerializeDeserializeMqttConfig)
{
	MqttConfig::MqttConfig config;
	config.MQQT_SERVER_IP = "192.168.1.1";
	config.MQQT_PORT = 1883;
	config.MQQT_USER = "user";
	config.MQQT_PASSWORD = "password";
	config.MQQT_DATA_TOPIC = "data";
	config.MQQT_SERVICE_TOPIC = "service";
	config.MQQT_FIRMWARE_TOPIC = "firmware";

	// Serialize
	std::string json = config.toJsonString();
	EXPECT_NE(json, "{}");

	// Deserialize
	MqttConfig::MqttConfig deserializedConfig;
	deserializedConfig.fromJsonString(json);

	EXPECT_EQ(config.MQQT_SERVER_IP, deserializedConfig.MQQT_SERVER_IP);
	EXPECT_EQ(config.MQQT_PORT, deserializedConfig.MQQT_PORT);
	EXPECT_EQ(config.MQQT_USER, deserializedConfig.MQQT_USER);
	EXPECT_EQ(config.MQQT_PASSWORD, deserializedConfig.MQQT_PASSWORD);
	EXPECT_EQ(config.MQQT_DATA_TOPIC, deserializedConfig.MQQT_DATA_TOPIC);
	EXPECT_EQ(config.MQQT_SERVICE_TOPIC, deserializedConfig.MQQT_SERVICE_TOPIC);
	EXPECT_EQ(config.MQQT_FIRMWARE_TOPIC, deserializedConfig.MQQT_FIRMWARE_TOPIC);
}

TEST(JsonSerializableTest, SerializeDeserializeSensorConfig)
{
	SensorConfig::SensorsConfig sensorsConfig;
	SensorConfig::Sensor sensor;
	sensor.sensorID = "sensor1";
	sensor.settings.protocol = "UART";
	sensor.settings.baudRate = 9600;

	sensorsConfig.sensors.push_back(sensor);

	// Serialize
	std::string json = sensorsConfig.toJsonString();
	EXPECT_NE(json, "{}");

	// Deserialize
	SensorConfig::SensorsConfig deserializedConfig;
	deserializedConfig.fromJsonString(json);

	ASSERT_EQ(sensorsConfig.sensors.size(), deserializedConfig.sensors.size());
	EXPECT_EQ(sensorsConfig.sensors[0].sensorID, deserializedConfig.sensors[0].sensorID);
	EXPECT_EQ(sensorsConfig.sensors[0].settings.protocol, deserializedConfig.sensors[0].settings.protocol);
	EXPECT_EQ(sensorsConfig.sensors[0].settings.baudRate, deserializedConfig.sensors[0].settings.baudRate);
}

TEST(JsonSerializableTest, SerializeDeserializeDeviceData)
{
	SensorsData::DeviceData data;
	data.timeStamp = "2024-12-18T12:00:00Z";

	SensorsData::Sensor sensor;
	sensor.sensorID = "sensor1";
	sensor.data = 123;

	data.sensors.push_back(sensor);

	// Serialize
	std::string json = data.toJsonString();
	EXPECT_NE(json, "{}");

	// Deserialize
	SensorsData::DeviceData deserializedData;
	deserializedData.fromJsonString(json);

	EXPECT_EQ(data.timeStamp, deserializedData.timeStamp);
	ASSERT_EQ(data.sensors.size(), deserializedData.sensors.size());
	EXPECT_EQ(data.sensors[0].sensorID, deserializedData.sensors[0].sensorID);
	EXPECT_EQ(data.sensors[0].data, deserializedData.sensors[0].data);
}
