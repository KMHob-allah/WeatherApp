#pragma once
#include <stdexcept>
#include <string>

enum class WeatherErrorType {
    InvalidInput,
    CityNotFound,
    NetworkError,
    ParseError
};

class WeatherException : public std::runtime_error {
public:
    WeatherException(WeatherErrorType type, const std::string& message);
    WeatherErrorType errorType() const noexcept;

private:
    WeatherErrorType m_type;
};
