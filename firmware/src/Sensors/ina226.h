#ifndef INA226_H
#define INA226_H

#include <Arduino.h>
#include <Wire.h>

#define INA226_REG_CONFIG 0x00
#define INA226_REG_SHUNT_VOLTAGE 0x01
#define INA226_REG_BUS_VOLTAGE 0x02
#define INA226_REG_POWER 0x03
#define INA226_REG_CURRENT 0x04
#define INA226_REG_CALIBRATION 0x05

class INA226
{
public:
	INA226(uint8_t addr = 0x40) : _addr(addr), _wire(&Wire), _initialized(false)
	{
	}

	bool begin(float shuntResistorOhms = 0.1f, float maxExpectedCurrentA = 2.0f)
	{
		_wire->begin();

		_shuntResistor = shuntResistorOhms;
		_currentLSB = maxExpectedCurrentA / 32768.0f;
		_powerLSB = _currentLSB * 25.0f;

		uint16_t calibration = (uint16_t) (0.00512f / (_currentLSB * shuntResistorOhms));
		if(!writeRegister(INA226_REG_CALIBRATION, calibration))
			return false;

		if(!writeRegister(INA226_REG_CONFIG, 0x4527))
			return false;

		_initialized = true;
		return true;
	}

	bool isConnected()
	{
		_wire->beginTransmission(_addr);
		return (_wire->endTransmission() == 0);
	}

	float getBusVoltage_V()
	{
		if(!_initialized)
			return NAN;
		int16_t raw;
		if(!readRegister(INA226_REG_BUS_VOLTAGE, raw))
			return NAN;
		return raw * 0.00125f;
	}

	float getShuntVoltage_mV()
	{
		if(!_initialized)
			return NAN;
		int16_t raw;
		if(!readRegister(INA226_REG_SHUNT_VOLTAGE, raw))
			return NAN;
		return raw * 0.0025f;
	}

	float getCurrent_mA()
	{
		if(!_initialized)
			return NAN;
		int16_t raw;
		if(!readRegister(INA226_REG_CURRENT, raw))
			return NAN;
		return raw * _currentLSB * 1000.0f;
	}

	float getPower_mW()
	{
		if(!_initialized)
			return NAN;
		int16_t raw;
		if(!readRegister(INA226_REG_POWER, raw))
			return NAN;
		return raw * _powerLSB * 1000.0f;
	}

private:
	uint8_t _addr;
	TwoWire *_wire;
	float _currentLSB;
	float _powerLSB;
	float _shuntResistor;
	bool _initialized;

	bool writeRegister(uint8_t reg, uint16_t value)
	{
		_wire->beginTransmission(_addr);
		_wire->write(reg);
		_wire->write((value >> 8) & 0xFF);
		_wire->write(value & 0xFF);
		return (_wire->endTransmission() == 0);
	}

	bool readRegister(uint8_t reg, int16_t &value)
	{
		_wire->beginTransmission(_addr);
		_wire->write(reg);
		if(_wire->endTransmission(false) != 0)
			return false;

		if(_wire->requestFrom(_addr, (uint8_t) 2) != 2)
			return false;

		value = ((int16_t) _wire->read() << 8) | _wire->read();
		return true;
	}
};

#endif
