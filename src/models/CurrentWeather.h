#pragma once
#include <QString>

class CurrentWeather {
public:
    CurrentWeather() = default;
    CurrentWeather(double tempC, double feelsLikeC, int humidity,
                   double windSpeedKmh, const QString& condition,
                   int weatherCode, const QString& timestamp);

    double temperatureC() const;
    double feelsLikeC() const;
    int humidity() const;
    double windSpeedKmh() const;
    QString condition() const;
    int weatherCode() const;
    QString timestamp() const;

private:
    double m_tempC = 0.0;
    double m_feelsLikeC = 0.0;
    int m_humidity = 0;
    double m_windSpeedKmh = 0.0;
    QString m_condition;
    int m_weatherCode = 0;
    QString m_timestamp;
};
