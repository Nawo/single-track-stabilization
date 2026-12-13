#pragma once

#include <Arduino.h>

class HC_SR04P
{
private:
	int triggerPin = 23;
	int echoPin = 22;
	long timeout;

public:
	HC_SR04P(long timeout = 30000) : timeout(timeout)
	{
	}

	void begin()
	{
		pinMode(triggerPin, OUTPUT);
		pinMode(echoPin, INPUT);
		digitalWrite(triggerPin, LOW);
	}

	float getDistanceCM()
	{
		const float MIN_DISTANCE_CM = 2.0;	 // Minimalna odległość, którą czujnik potrafi zmierzyć
		const float MAX_DISTANCE_CM = 400.0; // Maksymalna odległość, którą czujnik potrafi zmierzyć

		digitalWrite(triggerPin, LOW);
		delayMicroseconds(2);
		digitalWrite(triggerPin, HIGH);
		delayMicroseconds(10);
		digitalWrite(triggerPin, LOW);

		long duration = pulseIn(echoPin, HIGH, timeout);

		if(duration == 0)
		{
			return MAX_DISTANCE_CM; // Obiekt poza zasięgiem
		}

		float distance = duration * 0.034 / 2;

		if(distance < MIN_DISTANCE_CM)
		{
			return 0; // Obiekt zbyt blisko
		}
		else if(distance > MAX_DISTANCE_CM)
		{
			return MAX_DISTANCE_CM; // Obiekt za daleko
		}

		return distance; // Zwraca zmierzoną odległość w cm
	}

	float getDistanceMM()
	{
		float distanceCM = getDistanceCM();
		return (distanceCM > 0) ? distanceCM * 10 : 0;
	}
};