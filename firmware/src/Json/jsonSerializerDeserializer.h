#pragma once
#include <nlohmann/json.hpp>
#include <string>
#include <vector>

template <typename T>
class JsonSerializable
{
public:
	virtual ~JsonSerializable() = default;

	std::string toJsonString() const
	{
		nlohmann::json j = static_cast<const T &>(*this);
		return j.dump();
	}

	void fromJsonString(const std::string &jsonString)
	{
		nlohmann::json j = nlohmann::json::parse(jsonString);
		static_cast<T &>(*this) = j.get<T>();
	}
};