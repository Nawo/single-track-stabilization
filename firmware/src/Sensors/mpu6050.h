#ifndef MPU6050_ANGLE_H
#define MPU6050_ANGLE_H

#include <MPU6050.h>
#include <Wire.h>
#include <math.h>

class MPU6050Angle
{
public:
	MPU6050Angle(TwoWire &wire = Wire)
		: mpu(), gyroBiasX(0), gyroBiasY(0), roll(0), pitch(0), pitchOffset(0), lastMicros(0), alpha(0.07f), wire(wire)
	{
	}

	// Inicjalizacja MPU
	bool begin(int sda = 21, int scl = 22)
	{
		wire.begin(sda, scl);
		mpu.initialize();
		if(!mpu.testConnection())
			return false;
		lastMicros = micros();
		return true;
	}

	// Kalibracja żyroskopu (trzymaj sensor nieruchomo!)
	void calibrateGyro(uint16_t samples = 200)
	{
		int16_t ax, ay, az, gx, gy, gz;
		long sumGX = 0, sumGY = 0;

		delay(2000); // poczekaj na ustabilizowanie

		for(uint16_t i = 0; i < samples; i++)
		{
			mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);
			sumGX += gx;
			sumGY += gy;
			delay(5);
		}

		gyroBiasX = sumGX / (float) samples;
		gyroBiasY = sumGY / (float) samples;
	}

	// Kalibracja kątów (ustaw czujnik w pozycji neutralnej!)
	void calibrateAngles(uint16_t samples = 200)
	{
		float sumRoll = 0, sumPitch = 0;

		for(uint16_t i = 0; i < samples; i++)
		{
			update();
			sumRoll += roll;
			sumPitch += pitch;
			delay(5);
		}

		rollOffset = sumRoll / samples;
		pitchOffset = sumPitch / samples;
	}

	// Wygodna metoda kalibrująca wszystko naraz
	void calibrateAll()
	{
		calibrateGyro();
		delay(100);
		calibrateAngles();
	}

	// Aktualizacja odczytów (wywołuj często w loop)
	void update()
	{
		int16_t ax, ay, az, gx, gy, gz;
		mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);

		unsigned long now = micros();
		float dt = (now - lastMicros) * 1e-6f;
		if(dt <= 0 || dt > 0.1f)
			dt = 0.005f;
		lastMicros = now;

		float gx_deg = (gx - gyroBiasX) / 131.0f; // deg/s
		float gy_deg = (gy - gyroBiasY) / 131.0f;

		// Integracja gyra
		roll += gx_deg * dt;
		pitch += gy_deg * dt;

		// Lekkie filtrowanie akcelerometrem
		float accRoll = atan2(ay, az) * 180.0 / PI;
		float accPitch = atan2(-ax, sqrt(ay * ay + az * az)) * 180.0 / PI;

		roll = roll * (1 - alpha) + accRoll * alpha;
		pitch = pitch * (1 - alpha) + accPitch * alpha;
	}

	float getRoll()
	{
		return roll - rollOffset;
	}

	float getPitch()
	{
		return pitch - pitchOffset;
	}

	// ustawienie wagi korekcji akcelerometru (0=tylko gyro, 1=tylko acc)
	void setAccCorrection(float a)
	{
		alpha = constrain(a, 0.0f, 1.0f);
	}

private:
	MPU6050 mpu;
	TwoWire &wire;

	float gyroBiasX, gyroBiasY;
	float roll, pitch;
	float rollOffset = 3.7;
	float pitchOffset;
	unsigned long lastMicros;
	float alpha;
};

#endif
