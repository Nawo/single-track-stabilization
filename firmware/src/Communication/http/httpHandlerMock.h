#pragma once
#include "IhttpHandler.h"

#include <string>

class HttpHandlerMock : public IHttpHandler
{
public:
	~HttpHandlerMock() override {};
	bool sendData(const std::string &destination, const std::string &jsonPayload) override
	{
		return true;
	}

	bool sendData(const std::string &destination, const std::string &jsonPayload, std::string &response) override
	{
		response = R"({
                    "MQQT_SERVER_IP" : "192.0.2.32",
					"MQQT_PORT" : 1883,
					"MQQT_USER" : "mqqtUser",
					"MQQT_PASSWORD" : "mqttPass",
					"MQQT_DATA_TOPIC" : "devices/45/measurements",
					"MQQT_SERVICE_TOPIC" : "devices/1/service",
					"MQQT_FIRMWARE_TOPIC" : "devices/1/firmware"})";
		return true;
	}
};
