#include "DeviceMenager.h"

void DeviceMenager::setupTask(void *pvParameters)
{
	DeviceMenager *instance = static_cast<DeviceMenager *>(pvParameters);
	instance->setupTaskImpl();
}

void DeviceMenager::readSensorsDataTask(void *pvParameters)
{
	DeviceMenager *instance = static_cast<DeviceMenager *>(pvParameters);
	instance->readSensorsDataTaskImpl();
}

void DeviceMenager::sendDataTask(void *pvParameters)
{
	DeviceMenager *instance = static_cast<DeviceMenager *>(pvParameters);
	instance->sendDataTaskImpl();
}

void DeviceMenager::wifiTask(void *pvParameters)
{
	DeviceMenager *instance = static_cast<DeviceMenager *>(pvParameters);
	instance->wifiTaskImpl();
}

void DeviceMenager::mqttTask(void *pvParameters)
{
	DeviceMenager *instance = static_cast<DeviceMenager *>(pvParameters);
	instance->mqttTaskImpl();
}

void DeviceMenager::steeringMotorTask(void *pvParameters)
{
	DeviceMenager *instance = static_cast<DeviceMenager *>(pvParameters);
	instance->steeringMotorTaskImpl();
}

void DeviceMenager::PIDMotorTask(void *pvParameters)
{
	DeviceMenager *instance = static_cast<DeviceMenager *>(pvParameters);
	instance->PIDMotorTaskImpl();
}

void DeviceMenager::recieveDataTask(void *pvParameters)
{
	DeviceMenager *instance = static_cast<DeviceMenager *>(pvParameters);
	instance->recieveDataTaskImpl();
}

void DeviceMenager::Run()
{
	// Core0 - komunikacja
	if(xTaskCreatePinnedToCore(DeviceMenager::wifiTask, "WiFi Task", 4096, this, 2, &wifiTaskHandle, 0) != pdPASS)
		logger.error("Failed to create WiFi Task");
	else
		logger.log("Created WiFi Task");

	if(xTaskCreate(DeviceMenager::setupTask, "Setup Task", 4096, this, 1, NULL) != pdPASS)
		logger.error("Failed to create Setup Task");
	else
		logger.log("Created Setup Task");

	if(xTaskCreatePinnedToCore(DeviceMenager::mqttTask, "MQTT Task", 8192, this, 2, &mqttTaskHandle, 0) != pdPASS)
		logger.error("Failed to create MQTT Task");
	else
		logger.log("Created MQTT Task");

	if(xTaskCreate(DeviceMenager::sendDataTask, "Send Data Task", 4096, this, 1, NULL) != pdPASS)
		logger.error("Failed to create Send Data Task");
	else
		logger.log("Created Send Data Task");

	if(xTaskCreate(DeviceMenager::recieveDataTask, "Loop Task", 8192, this, 1, NULL) != pdPASS)
		logger.error("Failed to create Loop Task");
	else
		logger.log("Created Loop Task");
	if(xTaskCreatePinnedToCore(DeviceMenager::steeringMotorTask, "Motor Task", 4096, this, 3, NULL, 0) != pdPASS)
		logger.error("Failed to create Motor Task");
	else
		logger.log("Created Motor Task");

	// Core1 - sterowanie w czasie rzeczywistym
	if(xTaskCreatePinnedToCore(DeviceMenager::readSensorsDataTask, "Sensors Task", 8192, this, 3, NULL, 1) != pdPASS)
		logger.error("Failed to create Sensors Task");
	else
		logger.log("Created Sensors Task");

	if(xTaskCreatePinnedToCore(DeviceMenager::PIDMotorTask, "Compute PID Task", 4096, this, 3, NULL, 1) != pdPASS)
		logger.error("Failed to create PID Task");
	else
		logger.log("Created PID Task");
}

void DeviceMenager::Stop()
{
}

SemaphoreHandle_t DeviceMenager::mpuSemaphore = nullptr;

void IRAM_ATTR dmpDataReadyISR()
{
	BaseType_t xHigherPriorityTaskWoken = pdFALSE;
	xSemaphoreGiveFromISR(DeviceMenager::mpuSemaphore, &xHigherPriorityTaskWoken);
	if(xHigherPriorityTaskWoken)
	{
		portYIELD_FROM_ISR();
	}
}
#ifdef VEHICLE_TYPE_REACTION_WHEEL

Nidec24HMotor reactionMotor(Utils::REACTION_NIDEC_MOTOR_BRAKE_PIN, Utils::REACTION_NIDEC_MOTOR_PWM_PIN,
							Utils::REACTION_NIDEC_MOTOR_DIR_PIN, 18, 19);
#endif
#ifdef VEHICLE_TYPE_GYRO
Servo gyroServo;
#endif

DeviceMenager::DeviceMenager()
{
	Serial.begin(115200);

	sensorsDataQueue = xQueueCreate(1, sizeof(sensorsData));
	pidConfigQueue = xQueueCreate(1, sizeof(PIDconfig));
	mqttMessagesQueue = xQueueCreate(10, sizeof(std::string *));
	steeringMotorQueue = xQueueCreate(1, sizeof(MotorConfig));

	mpuSemaphore = xSemaphoreCreateBinary();

	pinMode(Utils::MPU_INT_PIN, INPUT);
	attachInterrupt(digitalPinToInterrupt(Utils::MPU_INT_PIN), dmpDataReadyISR, RISING);

#ifdef VEHICLE_TYPE_REACTION_WHEEL
	// pinMode(Utils::REACTION_NIDEC_MOTOR_ENCODER_PIN_A, INPUT_PULLUP);
	// pinMode(Utils::REACTION_NIDEC_MOTOR_ENCODER_PIN_B, INPUT_PULLUP);

	// attachInterrupt(
	// 		digitalPinToInterrupt(Utils::REACTION_NIDEC_MOTOR_ENCODER_PIN_A),
	// 		[]()
	// 		{
	// 			reactionMotor.updateEncoder(digitalRead(Utils::REACTION_NIDEC_MOTOR_ENCODER_PIN_A),
	// 										digitalRead(Utils::REACTION_NIDEC_MOTOR_ENCODER_PIN_B));
	// 		},
	// 		CHANGE);

	// attachInterrupt(
	// 		digitalPinToInterrupt(Utils::REACTION_NIDEC_MOTOR_ENCODER_PIN_B),
	// 		[]()
	// 		{
	// 			reactionMotor.updateEncoder(digitalRead(Utils::REACTION_NIDEC_MOTOR_ENCODER_PIN_A),
	// 										digitalRead(Utils::REACTION_NIDEC_MOTOR_ENCODER_PIN_B));
	// 		},
	// 		CHANGE);
#endif

	if(mqttMessagesQueue == NULL)
	{
		logger.error("Can't create mqqtMessage queue");
		return;
	}

	if(sensorsDataQueue == NULL)
	{
		logger.error("Can't create angle queue");
		return;
	}

	if(pidConfigQueue == NULL)
	{
		logger.error("Can't create pid queue");
		return;
	}

	if(steeringMotorQueue == NULL)
	{
		logger.error("Can't create commands queue");
		return;
	}
}

void DeviceMenager::mqttTaskImpl()
{
	ulTaskNotifyTake(pdFALSE, portMAX_DELAY); // Wait for Wifi

	mqttHandler.begin(mqttConfig.MQTT_SERVER_IP, mqttConfig.MQTT_PORT, mqttConfig.MQTT_USER, mqttConfig.MQTT_PASSWORD);
	mqttHandler.setCallback([this](char *t, uint8_t *p, unsigned int l) { this->mqttCallback(t, p, l); });

	while(true)
	{
		try
		{
			if(!mqttHandler.isConnected())
			{
				if(WiFi.status() != WL_CONNECTED)
				{
					vTaskDelay(pdMS_TO_TICKS(1000));
					continue;
				}
				logger.warning("MQTT disconnected, reconnecting...");
				mqttHandler.connectToMQTT();
#ifdef VEHICLE_TYPE_GYRO
				mqttHandler.subscribeTopic(mqttConfig.MQTT_GYRO_TOPIC);
				mqttHandler.subscribeTopic(mqttConfig.MQTT_GYRO_COMMAND_TOPIC);
#elif defined(VEHICLE_TYPE_REACTION_WHEEL)
				mqttHandler.subscribeTopic(mqttConfig.MQTT_REACTION_TOPIC);
				mqttHandler.subscribeTopic(mqttConfig.MQTT_REACTION_COMMAND_TOPIC);
#endif
				vTaskDelay(pdMS_TO_TICKS(1000));
				continue;
			}

			std::string *pStr = nullptr;
			if(xQueueReceive(mqttMessagesQueue, &pStr, portMAX_DELAY) == pdTRUE)
			{
#ifdef VEHICLE_TYPE_GYRO

				mqttHandler.publishData(mqttConfig.MQTT_GYRO_TOPIC, *pStr);
#elif defined(VEHICLE_TYPE_REACTION_WHEEL)

				mqttHandler.publishData(mqttConfig.MQTT_REACTION_TOPIC, *pStr);
#endif

				delete pStr;
			}
		}
		catch(const std::exception &e)
		{
			logger.error(std::string("MQTT exception: ") + e.what());
		}
	}
}

void DeviceMenager::wifiTaskImpl()
{
	ulTaskNotifyTake(pdFALSE, portMAX_DELAY); // czekaj na sygnał z Setup

	WiFi.mode(WIFI_STA);

	while(true)
	{
		try
		{
			if(WiFi.status() != WL_CONNECTED)
			{
				logger.info("[WiFi] Connecting to " + std::string(Utils::wifi_ssid));

				WiFi.begin(Utils::wifi_ssid.c_str(), Utils::wifi_password.c_str());

				unsigned long startAttemptTime = millis();
				while(WiFi.status() != WL_CONNECTED && millis() - startAttemptTime < 10000)
				{
					vTaskDelay(pdMS_TO_TICKS(500));
				}

				if(WiFi.status() == WL_CONNECTED)
				{
					logger.info("[WiFi] Connected, IP: " + std::string(WiFi.localIP().toString().c_str()));

					if(mqttTaskHandle != NULL)
					{
						xTaskNotifyGive(mqttTaskHandle);
					}
				}
				else
				{
					logger.error("[WiFi] Connection failed, retrying...");
				}
			}

			vTaskDelay(pdMS_TO_TICKS(5000));
		}
		catch(const std::exception &e)
		{
			logger.error(std::string("WiFi exception: ") + e.what());
		}
	}
}

void DeviceMenager::setupTaskImpl()
{
	bool forceConfigRequest = true;

	ConfigManager<Json::Model::MqttConfig::MqttConfig> mqttConfigManager;
	logger.info("Loading mqtt config...");

	logger.info("Config downloaded successfully!");
	mqttConfig.fromJsonString(Utils::mqttConfigJson);

	std::string configStr = mqttConfig.toJsonString();
	logger.debug(configStr.c_str());

	if(wifiTaskHandle != NULL)
	{
		xTaskNotifyGive(wifiTaskHandle);
	}

	vTaskDelete(NULL);
}

void DeviceMenager::sendDataTaskImpl()
{
	while(true)
	{
		Json::Model::SensorsData::Sensor angleSensor;
		Json::Model::SensorsData::DeviceData deviceData;

		time_t now;
		time(&now);
		now += 3600; // korekta +1h
		struct tm timeinfo;
		gmtime_r(&now, &timeinfo);
		char buffer[30];
		strftime(buffer, sizeof(buffer), "%Y-%m-%dT%H:%M:%S+01:00", &timeinfo);
		std::string timeStamp(buffer);

		angleSensor.sensorID = "gyro_angle";
		float randomValue = static_cast<float>(rand()) / static_cast<float>(RAND_MAX) * 360.0f;
		angleSensor.data = randomValue;

		deviceData.timeStamp = std::move(timeStamp);
		deviceData.sensors.push_back(angleSensor);

		std::string *pStr = new std::string(deviceData.toJsonString());

		if(xQueueSend(mqttMessagesQueue, &pStr, pdMS_TO_TICKS(1000)) == pdPASS)
		{
			logger.debug(std::string("Added to MQTT queue: ") + pStr->c_str());
		}
		else
		{
			logger.warning("MQTT queue is full!");
			delete pStr;
		}

		vTaskDelay(pdMS_TO_TICKS(1000000));
	}
}

void DeviceMenager::steeringMotorTaskImpl()
{
	MotorConfig cmd;

	Nidec24HMotor motor(Utils::STEERING_NIDEC_MOTOR_BRAKE_PIN, Utils::STEERING_NIDEC_MOTOR_PWM_PIN,
						Utils::STEERING_NIDEC_MOTOR_DIR_PIN, 18, 19);

	Servo steeringServo;
	steeringServo.attach(Utils::STEERING_SERVO_PIN);
	steeringServo.write(90);

#ifdef VEHICLE_TYPE_GYRO

	gyroServo.attach(Utils::GYRO_SERVO_PIN);
	gyroServo.write(90);

	ESC bldcMotor1(Utils::GYRO_MOTOR1_PWM_PIN);
	ESC bldcMotor2(Utils::GYRO_MOTOR2_PWM_PIN);

	bldcMotor1.calib();
	bldcMotor2.calib();
	bldcMotor1.stop();
	bldcMotor2.stop();

	while(true)
	{
		if(xQueueReceive(steeringMotorQueue, &cmd, portMAX_DELAY) == pdTRUE)
		{
			logger.debug("dodano komende do silnikow");
			if(!autoMode)
			{
				bldcMotor1.speed(cmd.gyroMotorSpeed);
				bldcMotor2.speed(cmd.gyroMotorSpeed);
				gyroServo.write(cmd.gyroPIDservoAngle);
			}
			else
			{
				bldcMotor1.speed(1650);
				bldcMotor2.speed(1650);
			}
			motor.setPower(cmd.speed);
			steeringServo.write(cmd.steering);
		}
	}
#elif defined(VEHICLE_TYPE_REACTION_WHEEL)

	while(true)
	{
		if(xQueueReceive(steeringMotorQueue, &cmd, portMAX_DELAY) == pdTRUE)
		{
			if(autoMode == false)
			{
				reactionMotor.setPower(cmd.reactionMotorSpeed);
			}
			motor.setPower(cmd.speed);
			steeringServo.write(cmd.steering);
		}
	}
#endif
}

void DeviceMenager::readSensorsDataTaskImpl()
{
	vTaskDelay(pdMS_TO_TICKS(1000));
	Wire.begin(Utils::SDA_PIN, Utils::SCL_PIN);
	sensorsData sensorsData;

	// MPU6050 z DMP
	MPU6050 mpu;
	bool mpuReady = false;
	while(!mpuReady)
	{
		if(!mpu.testConnection())
		{
			logger.error("Failed to connect to MPU6050! Retrying...");
			vTaskDelay(pdMS_TO_TICKS(500));
			continue;
		}

		uint8_t devStatus = mpu.dmpInitialize();
		if(devStatus != 0)
		{
			logger.error("Failed to initialize DMP, status: %d. Retrying...");
			vTaskDelay(pdMS_TO_TICKS(500));
			continue;
		}

		// Stałe offsety

		mpu.setDMPEnabled(true);
		mpu.resetFIFO();

		mpu.setXAccelOffset(844);
		mpu.setYAccelOffset(1095);
		mpu.setZAccelOffset(986);
		mpu.setXGyroOffset(120);
		mpu.setYGyroOffset(-5);
		mpu.setZGyroOffset(60);

		mpuReady = true;

		logger.info("MPU6050 DMP initialized successfully");
	}

	uint16_t packetSize = mpu.dmpGetFIFOPacketSize();

	uint16_t fifoCount = 0;
	uint8_t fifoBuffer[128];
	Quaternion q;
	VectorFloat gravity;
	float ypr[3];
	float current = 0.0f; // zainicjalizowane na zero

	INA226 ina226;
	if(!ina226.begin())
	{
		logger.error("Failed to initialize INA226 sensor");
	}
	else
	{
		logger.info("INA226 sensor initialized");
	}

	while(true)
	{
		if(xSemaphoreTake(mpuSemaphore, portMAX_DELAY) == pdTRUE && autoMode == true)
		{
			fifoCount = mpu.getFIFOCount();

			if(fifoCount == 1024)
			{
				logger.error("FIFO overflow, resetting...");
				mpu.resetFIFO();
				continue;
			}

			// odczyt wielu pakietów - zabezpieczenie przed zapisem poza buforem
			while(fifoCount > packetSize)
			{
				mpu.getFIFOBytes(fifoBuffer, packetSize); // odrzucamy stare
				fifoCount -= packetSize;
			}
			mpu.getFIFOBytes(fifoBuffer, packetSize);

			mpu.dmpGetQuaternion(&q, fifoBuffer);
			mpu.dmpGetGravity(&gravity, &q);
			mpu.dmpGetYawPitchRoll(ypr, &q, &gravity);

			float roll = ypr[2] * 180.0f / M_PI;
			sensorsData.roll = roll;

			if(ina226.isConnected())
			{
				float tmp = ina226.getCurrent_mA();
				if(isnan(tmp) == false && fabs(tmp) < 1e7)
					current = tmp;
			}

			sensorsData.current = current;
			sensorsData.power = current * Utils::BATTERY_VOLTAGE;

			logger.measurement("Power (W)", sensorsData.power / 1000.0f);
			logger.measurement("Roll (deg*10)", sensorsData.roll);

			// Queue
			if(xQueueOverwrite(sensorsDataQueue, &sensorsData) != pdTRUE)
			{
				logger.warning("Sensors data queue full, overwriting");
			}
		}
	}
}

void DeviceMenager::PIDMotorTaskImpl()
{
	sensorsData sensorData;
	PIDconfig pidConfig;

#ifdef VEHICLE_TYPE_REACTION_WHEEL
	float accum = 0.0f;
	double Pk1 = 60, Ik1 = 0.02, Dk1 = 4.5;
	double Input = 0, Output = 0, Setpoint = 0;
	PID pid(&Input, &Output, &Setpoint, Pk1, Ik1, Dk1, DIRECT);
	pid.SetMode(AUTOMATIC);
	pid.SetOutputLimits(-255, 255);
	pid.SetSampleTime(10);
#elif defined(VEHICLE_TYPE_GYRO)
	double accum = 0.0f;
	double Pk1 = 2, Ik1 = 5, Dk1 = 6;
	double Input = 0, Output = 0, Setpoint = 0;
	PID pid(&Input, &Output, &Setpoint, Pk1, Ik1, Dk1, DIRECT);
	pid.SetMode(AUTOMATIC);
	pid.SetOutputLimits(-90, 90);
	pid.SetSampleTime(10);
#endif
	while(true)
	{
		if(autoMode == false)
		{
			vTaskDelay(pdMS_TO_TICKS(1000));
			continue;
		}

		if(xQueueReceive(pidConfigQueue, &pidConfig, 0) == pdTRUE)
		{
			pid.SetTunings(pidConfig.Kp, pidConfig.Ki, pidConfig.Kd);
		}

		if(xQueueReceive(sensorsDataQueue, &sensorData, portMAX_DELAY) == pdTRUE)
		{
			Input = sensorData.roll;

#ifdef VEHICLE_TYPE_GYRO
			accum = constrain(accum + Output / 15, -0.5, 0.5);
			Setpoint = accum + 0.6;
			Output = constrain(Output, -90, 90);
			double servoOutput = Output + 90;
			pid.Compute();
			gyroServo.write(servoOutput);
			logger.measurement("PID output (gyro)", servoOutput);
#elif defined(VEHICLE_TYPE_REACTION_WHEEL)
			if(Input > 20 || Input < -20)
			{
				reactionMotor.setPower(0);
				logger.warning("Roll angle too high! Stopping reaction motor.");
				accum = 0;	// reset akumulatora
				Output = 0; // zerowanie wyjścia
				vTaskDelay(pdMS_TO_TICKS(1000));
				continue;
			}
			Setpoint = -accum;
			accum = accum - (Output / 500);
			accum = (constrain(accum, -1, 1));
			pid.Compute();
			reactionMotor.setPower(Output);
			logger.measurement("PID output (motor)", Output);
#endif
		}
	}
}

void DeviceMenager::mqttCallback(char *topic, uint8_t *payload, unsigned int length)
{
	std::string message((char *) payload, length);
	Json::Model::DeviceControl::DeviceControl cmd;

	try
	{
		cmd.fromJsonString(message);
	}
	catch(const std::exception &e)
	{
		logger.error(std::string("Failed to parse command: ") + e.what());
		return;
	}

	MotorConfig cmdMotor{};
	PIDconfig pidConfig{cmd.PID_kp, cmd.PID_kd, cmd.PID_ki};
	autoMode = cmd.autoMode;

#ifdef VEHICLE_TYPE_GYRO
	bool isGyroCommand = (strcmp(topic, mqttConfig.MQTT_GYRO_COMMAND_TOPIC.c_str()) == 0);
	if(!isGyroCommand)
		return;

	logger.debug(std::string("Received GYRO command: ") + message);

	cmdMotor.gyroPIDservoAngle = cmd.gyroSteering;
	cmdMotor.gyroMotorSpeed = cmd.gyroMotorSpeed;

#elif defined(VEHICLE_TYPE_REACTION_WHEEL)
	bool isReactionCommand = (strcmp(topic, mqttConfig.MQTT_REACTION_COMMAND_TOPIC.c_str()) == 0);
	if(!isReactionCommand)
		return;

	logger.debug(std::string("Received REACTION_WHEEL command: ") + message);

	cmdMotor.reactionMotorSpeed = cmd.reactionMotorSpeed;
#endif

	cmdMotor.speed = cmd.speed;
	cmdMotor.steering = cmd.steering;

	if(xQueueOverwrite(steeringMotorQueue, &cmdMotor) != pdPASS)
		logger.error("Failed to add Motor command to the queue");

	if(xQueueOverwrite(pidConfigQueue, &pidConfig) != pdPASS)
		logger.error("Failed to add PID config to the queue");
}

void DeviceMenager::recieveDataTaskImpl()
{
	while(true)
	{
		if(WiFi.status() == WL_CONNECTED && mqttHandler.isConnected())
		{
			mqttHandler.loop();
		}
		vTaskDelay(pdMS_TO_TICKS(300));
	}
}
