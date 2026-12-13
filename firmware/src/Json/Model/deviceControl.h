#pragma once
#include "../jsonSerializerDeserializer.h"

namespace Json::Model::DeviceControl
{
	struct DeviceControl : JsonSerializable<DeviceControl>
	{
		bool selfGetUp; // Czy robot ma samodzielnie wstać po upadku
		bool autoMode;	// Czy robot ma działać w trybie automatycznym

		int speed;	  // Prędkość jazdy, np. od -100 (max tył) do 100 (max przód)
		int steering; // Skręt, np. -100 (max w lewo), 0 (prosto), 100 (max w prawo)

		int gyroMotorSpeed;		// Prędkość silnika żyroskopu, np. od -100 (max tył) do 100 (max przód)
		int gyroSteering;		// Skręt żyroskopu, np. -100 (max w lewo), 0 (prosto), 100 (max w prawo)
		int reactionMotorSpeed; // Prędkość silnika reakcyjnego, np. od -100 (max tył) do 100 (max przód)
		float PID_kp;			// Współczynnik proporcjonalny PID
		float PID_ki;			// Współczynnik całkujący PID
		float PID_kd;			// Współczynnik różniczkujący PID

		NLOHMANN_DEFINE_TYPE_INTRUSIVE(DeviceControl, selfGetUp, autoMode, speed, steering, gyroMotorSpeed,
									   gyroSteering, reactionMotorSpeed, PID_kp, PID_ki, PID_kd);
	};
} // namespace Json::Model::DeviceControl
