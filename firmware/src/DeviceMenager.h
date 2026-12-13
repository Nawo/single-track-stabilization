#pragma once

#include <Communication/http/httpHandler.h>
#include <Communication/http/httpHandlerMock.h>
#include <Communication/mqtt/mqttHandler.h>
#include <Communication/wifi/wifiHandler.h>
#include <ESC.h>
#include <External/Nidec24HMotor.h>
#include <External/display.h>
#include <FS.h>
#include <HTTPClient.h>
#include <I2Cdev.h>
#include <Json/jsonModels.h>
#include <Logger.h>
#include <MPU6050_6Axis_MotionApps20.h>
#include <PID_v1.h>
#include <Sensors/distanceSensor.h>
#include <Sensors/ina226.h>
#include <Sensors/mpu6050.h>
#include <Servo.h>
#include <Settings/ConfigManager.h>
#include <Settings/utils.h>
#include <Wire.h>
#include <atomic>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include <freertos/task.h>
#include <memory>
#include <string>

// Vehicle type is selected by the PlatformIO environment (platformio.ini):
//   pio run -e gyro            -> -DVEHICLE_TYPE_GYRO
//   pio run -e reaction_wheel  -> -DVEHICLE_TYPE_REACTION_WHEEL
#if !defined(VEHICLE_TYPE_GYRO) && !defined(VEHICLE_TYPE_REACTION_WHEEL)
#define VEHICLE_TYPE_GYRO // default (as in the thesis build)
#endif

class DeviceMenager
{
public:
	static DeviceMenager &Instance()
	{
		static DeviceMenager instance;
		return instance;
	}

	static SemaphoreHandle_t mpuSemaphore;

	DeviceMenager(const DeviceMenager &) = delete;
	DeviceMenager &operator=(const DeviceMenager &) = delete;
	DeviceMenager(DeviceMenager &&) = delete;
	DeviceMenager &operator=(DeviceMenager &&) = delete;

	void Run();
	void Stop();

private:
	DeviceMenager();
	~DeviceMenager() = default;

	static void setupTask(void *pvParameters);
	static void wifiTask(void *pvParameters);
	static void mqttTask(void *pvParameters);
	static void sendDataTask(void *pvParameters);
	static void recieveDataTask(void *pvParameters);
	static void readSensorsDataTask(void *pvParameters);
	static void steeringMotorTask(void *pvParameters);
	static void PIDMotorTask(void *pvParameters);

	void setupTaskImpl();
	void wifiTaskImpl();
	void mqttTaskImpl();
	void sendDataTaskImpl();
	void recieveDataTaskImpl();
	void readSensorsDataTaskImpl();
	void steeringMotorTaskImpl();
	void PIDMotorTaskImpl();

	void mqttCallback(char *topic, uint8_t *payload, unsigned int length);

	Logger logger;

	QueueHandle_t mqttMessagesQueue;
	QueueHandle_t sensorsDataQueue;
	QueueHandle_t pidConfigQueue;
	QueueHandle_t steeringMotorQueue;

	TaskHandle_t wifiTaskHandle = nullptr;
	TaskHandle_t mqttTaskHandle = nullptr;

	MQTTClientHandler mqttHandler;

	Json::Model::MqttConfig::MqttConfig mqttConfig;

	std::atomic<bool> autoMode{false};

	struct MqttMessage
	{
		char payload[128];
	};

	struct sensorsData
	{
		float roll;
		float pitch;
		float yaw;
		float batteryVoltage;
		float current;
		float power;
	};

	struct PIDconfig
	{
		float Kp;
		float Kd;
		float Ki;
	};

	struct MotorConfig
	{
		int gyroPIDservoAngle;
		int gyroMotorSpeed;
		int reactionMotorSpeed;
		int speed;
		int steering;
	};
};
