#pragma once
#include "WeatherService.h"
#include <QNetworkAccessManager>
#include <QJsonObject>

class OpenMeteoService : public WeatherService {
public:
    explicit OpenMeteoService(QObject* parent = nullptr);

    Location geocodeCity(const QString& cityName) override;
    CurrentWeather fetchCurrentWeather(const Location& location) override;
    QVector<ForecastDay> fetchFiveDayForecast(const Location& location) override;

    static QString weatherCodeToDescription(int code);
    static QString weatherCodeToIcon(int code);

private:
    QJsonObject fetchJsonObject(const QUrl& url, int timeoutMs = 10000);
    QNetworkAccessManager m_networkManager;
};
