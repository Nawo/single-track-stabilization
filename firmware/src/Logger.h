#pragma once

#include "Arduino.h"

#include <mutex>
#include <string>

enum class LogLevel
{
	INFO,
	WARNING,
	ERROR,
	DEBUG,
	MEASUREMENT
};

class Logger
{
public:
	Logger() = default;

	void log(const std::string &message, LogLevel level = LogLevel::INFO)
	{
		std::lock_guard<std::mutex> lock(mutex_);
		std::string levelStr = levelToString(level);
		Serial.println(String("[" + String(levelStr.c_str()) + "] " + String(message.c_str())));
	}

	void info(const std::string &message)
	{
		log(message, LogLevel::INFO);
	}

	void warning(const std::string &message)
	{
		log(message, LogLevel::WARNING);
	}

	void error(const std::string &message)
	{
		log(message, LogLevel::ERROR);
	}

	void debug(const std::string &message)
	{
		log(message, LogLevel::DEBUG);
	}

	void measurement(const std::string &measurment, double value)
	{
		log(measurment + ": " + std::to_string(value), LogLevel::MEASUREMENT);
	}

private:
	std::mutex mutex_;

	std::string levelToString(LogLevel level)
	{
		switch(level)
		{
		case LogLevel::INFO:
			return "INFO";
		case LogLevel::WARNING:
			return "WARNING";
		case LogLevel::ERROR:
			return "ERROR";
		case LogLevel::DEBUG:
			return "DEBUG";
		case LogLevel::MEASUREMENT:
			return "MEASUREMENT";
		default:
			return "UNKNOWN";
		}
	}
};