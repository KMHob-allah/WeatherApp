#include "CurrentWeather.h"

CurrentWeather::CurrentWeather(double tempC, double feelsLikeC, int humidity,
                               double windSpeedKmh, const QString& condition,
                               int weatherCode, const QString& timestamp)
    : m_tempC(tempC), m_feelsLikeC(feelsLikeC), m_humidity(humidity),
      m_windSpeedKmh(windSpeedKmh), m_condition(condition),
      m_weatherCode(weatherCode), m_timestamp(timestamp) {}

double CurrentWeather::temperatureC() const { return m_tempC; }
double CurrentWeather::feelsLikeC() const { return m_feelsLikeC; }
int CurrentWeather::humidity() const { return m_humidity; }
double CurrentWeather::windSpeedKmh() const { return m_windSpeedKmh; }
QString CurrentWeather::condition() const { return m_condition; }
int CurrentWeather::weatherCode() const { return m_weatherCode; }
QString CurrentWeather::timestamp() const { return m_timestamp; }
