#ifndef NIDEC24H_MOTOR_H
#define NIDEC24H_MOTOR_H

#include <Arduino.h>

class Nidec24HMotor
{
public:
	enum Direction
	{
		CW = HIGH,
		CCW = LOW
	};

	Nidec24HMotor(uint8_t brakePin, uint8_t pwmPin, uint8_t dirPin, uint8_t encoderPinA, uint8_t encoderPinB,
				  int encoderCPR = 100)
		: pwmPin(pwmPin), dirPin(dirPin), brakePin(brakePin), encoderPinA(encoderPinA), encoderPinB(encoderPinB),
		  encoderCPR(encoderCPR), lastRPMCheck(0), rpm(0), tickCount(0), lastEncoded(0), encDelta(0), currentDir(CW),
		  brakeState(false)
	{
		setUpPins();
		setDirection(CW); // Domyślny kierunek
		stop();
	}

	void setUpPins()
	{
		pinMode(dirPin, OUTPUT);
		pinMode(brakePin, OUTPUT);
		pinMode(encoderPinA, INPUT_PULLUP);
		pinMode(encoderPinB, INPUT_PULLUP);
	}

	void setDirection(Direction dir)
	{
		digitalWrite(dirPin, dir);
		currentDir = dir;
	}

	void setPower(int speed)
	{
		brake(false);
		setDirection(speed > 0 ? CCW : CW);

		int pwmValue = 255 - abs(speed);
		analogWrite(pwmPin, pwmValue);
	}

	void brake(bool on)
	{
		digitalWrite(brakePin, on ? LOW : HIGH); // LOW = aktywny hamulec
		brakeState = on;
	}

	void stop()
	{
		setPower(0);
		brake(true);
	}

	// WYWOŁUJ Z ISR (np. attachInterrupt(..., isrA, CHANGE);)
	void updateEncoder(bool a, bool b)
	{
		int encoded = (a << 1) | b;
		int sum = (lastEncoded << 2) | encoded;

		switch(sum)
		{
		case 0b0001:
		case 0b0111:
		case 0b1110:
		case 0b1000:
			tickCount++;
			encDelta++;
			break;
		case 0b0010:
		case 0b0100:
		case 0b1101:
		case 0b1011:
			tickCount--;
			encDelta--;
			break;
		}
		lastEncoded = encoded;
	}

	void updateRPM(unsigned long now = millis())
	{
		if(now - lastRPMCheck >= 100)
		{
			noInterrupts();
			long delta = encDelta;
			encDelta = 0;
			interrupts();

			rpm = (delta * 600.0) / encoderCPR;
			lastRPMCheck = now;
		}
	}

	double getRPM() const
	{
		return rpm;
	}
	long getTicks() const
	{
		return tickCount;
	}
	Direction getDirection() const
	{
		return rpm >= 0 ? CCW : CW;
	} // zakładając: CCW = dodatni
	bool isBrakeOn() const
	{
		return brakeState;
	}

	uint8_t getEncoderPinA() const
	{
		return encoderPinA;
	}
	uint8_t getEncoderPinB() const
	{
		return encoderPinB;
	}

private:
	uint8_t pwmPin, dirPin, brakePin, encoderPinA, encoderPinB;
	int encoderCPR;

	volatile long tickCount;
	volatile long encDelta;
	unsigned long lastRPMCheck;
	double rpm;
	volatile int lastEncoded;

	Direction currentDir;
	bool brakeState;
};

#endif
