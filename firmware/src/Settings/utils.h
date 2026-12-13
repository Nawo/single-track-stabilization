#pragma once
#include <string>

// Credentials live in secrets.h (git-ignored). Copy secrets.example.h -> secrets.h and fill it in.
#if __has_include("secrets.h")
#include "secrets.h"
#else
#warning "src/Settings/secrets.h not found - building with placeholder credentials from secrets.example.h"
#include "secrets.example.h"
#endif

namespace Utils
{
	inline int SDA_PIN = 21;
	inline int SCL_PIN = 22;
	inline int MPU_INT_PIN = 19;

	inline int GYRO_SERVO_PIN = 15;
	inline int GYRO_MOTOR1_PWM_PIN = 5;
	inline int GYRO_MOTOR2_PWM_PIN = 17;

	inline int REACTION_NIDEC_MOTOR_BRAKE_PIN = 18;
	inline int REACTION_NIDEC_MOTOR_PWM_PIN = 5;
	inline int REACTION_NIDEC_MOTOR_DIR_PIN = 17;
	inline int REACTION_NIDEC_MOTOR_ENCODER_PIN_A = 23;
	inline int REACTION_NIDEC_MOTOR_ENCODER_PIN_B = 15;

	inline int STEERING_SERVO_PIN = 2;
	inline int STEERING_NIDEC_MOTOR_BRAKE_PIN = 16;
	inline int STEERING_NIDEC_MOTOR_PWM_PIN = 4;
	inline int STEERING_NIDEC_MOTOR_DIR_PIN = 0;

	inline float BATTERY_VOLTAGE = 8.4f;

	inline bool GYRO = false;
	inline int GPIO_A = 32;
	inline int GPIO_B = 33;

	inline std::string wifi_ssid = SECRET_WIFI_SSID;
	inline std::string wifi_password = SECRET_WIFI_PASSWORD;

	inline std::string mqttConfigJson = R"({
    "MQTT_SERVER_IP": ")" SECRET_MQTT_SERVER_IP R"(",
    "MQTT_PORT": )" SECRET_MQTT_PORT_STR R"(,
    "MQTT_USER": ")" SECRET_MQTT_USER R"(",
    "MQTT_PASSWORD": ")" SECRET_MQTT_PASSWORD R"(",
    "MQTT_GYRO_TOPIC": "vehicle/gyro/telemetry",
    "MQTT_GYRO_COMMAND_TOPIC": "vehicle/gyro/command",
    "MQTT_REACTION_TOPIC": "vehicle/reaction/telemetry",
    "MQTT_REACTION_COMMAND_TOPIC": "vehicle/reaction/command"
})";

} // namespace Utils