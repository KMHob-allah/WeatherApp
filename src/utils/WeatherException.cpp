#include "WeatherException.h"

WeatherException::WeatherException(WeatherErrorType type, const std::string& message)
    : std::runtime_error(message), m_type(type) {}

WeatherErrorType WeatherException::errorType() const noexcept {
    return m_type;
}
