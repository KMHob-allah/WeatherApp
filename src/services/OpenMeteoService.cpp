#include "OpenMeteoService.h"
#include "WeatherException.h"
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QEventLoop>
#include <QTimer>
#include <QUrl>
#include <QUrlQuery>
#include <QJsonDocument>
#include <QJsonArray>

OpenMeteoService::OpenMeteoService(QObject* parent) {
    Q_UNUSED(parent);
}

QJsonObject OpenMeteoService::fetchJsonObject(const QUrl& url, int timeoutMs) {
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::UserAgentHeader, "QtWeatherApp/1.0");

    QNetworkReply* reply = m_networkManager.get(request);

    QEventLoop loop;
    QTimer timer;
    timer.setSingleShot(true);

    bool timedOut = false;
    QObject::connect(&timer, &QTimer::timeout, [&]() {
        timedOut = true;
        reply->abort();
        loop.quit();
    });
    QObject::connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);

    timer.start(timeoutMs);
    loop.exec();
    timer.stop();

    if (timedOut) {
        reply->deleteLater();
        throw WeatherException(WeatherErrorType::NetworkError,
                               "Request timed out. Please check your internet connection.");
    }

    if (reply->error() != QNetworkReply::NoError) {
        QString errMsg = reply->errorString();
        reply->deleteLater();
        throw WeatherException(WeatherErrorType::NetworkError,
                               "Network error: " + errMsg.toStdString());
    }

    QByteArray rawData = reply->readAll();
    reply->deleteLater();

    QJsonParseError parseError;
    QJsonDocument doc = QJsonDocument::fromJson(rawData, &parseError);
    if (parseError.error != QJsonParseError::NoError || !doc.isObject()) {
        throw WeatherException(WeatherErrorType::ParseError,
                               "Failed to parse weather data from server.");
    }

    return doc.object();
}

Location OpenMeteoService::geocodeCity(const QString& cityName) {
    QString trimmed = cityName.trimmed();
    if (trimmed.isEmpty()) {
        throw WeatherException(WeatherErrorType::InvalidInput,
                               "Please enter a city name.");
    }

    QUrl url("https://geocoding-api.open-meteo.com/v1/search");
    QUrlQuery query;
    query.addQueryItem("name", trimmed);
    query.addQueryItem("count", "1");
    query.addQueryItem("language", "en");
    query.addQueryItem("format", "json");
    url.setQuery(query);

    QJsonObject obj = fetchJsonObject(url);
    QJsonArray results = obj.value("results").toArray();
    if (results.isEmpty()) {
        throw WeatherException(WeatherErrorType::CityNotFound,
                               "City \"" + trimmed.toStdString() + "\" was not found.");
    }

    QJsonObject first = results.first().toObject();
    QString name = first.value("name").toString(trimmed);
    QString country = first.value("country").toString();
    double lat = first.value("latitude").toDouble();
    double lon = first.value("longitude").toDouble();

    return Location(name, country, lat, lon);
}

CurrentWeather OpenMeteoService::fetchCurrentWeather(const Location& location) {
    QUrl url("https://api.open-meteo.com/v1/forecast");
    QUrlQuery query;
    query.addQueryItem("latitude", QString::number(location.latitude(), 'f', 6));
    query.addQueryItem("longitude", QString::number(location.longitude(), 'f', 6));
    query.addQueryItem("current", "temperature_2m,relative_humidity_2m,apparent_temperature,weather_code,wind_speed_10m");
    query.addQueryItem("timezone", "auto");
    url.setQuery(query);

    QJsonObject root = fetchJsonObject(url);
    QJsonObject current = root.value("current").toObject();
    if (current.isEmpty()) {
        throw WeatherException(WeatherErrorType::ParseError,
                               "Current weather data is missing in response.");
    }

    double tempC = current.value("temperature_2m").toDouble();
    double feelsLikeC = current.value("apparent_temperature").toDouble();
    int humidity = current.value("relative_humidity_2m").toInt();
    double windKmh = current.value("wind_speed_10m").toDouble();
    int code = current.value("weather_code").toInt();
    QString timestamp = current.value("time").toString();

    return CurrentWeather(tempC, feelsLikeC, humidity, windKmh,
                          weatherCodeToDescription(code), code, timestamp);
}

QVector<ForecastDay> OpenMeteoService::fetchFiveDayForecast(const Location& location) {
    QUrl url("https://api.open-meteo.com/v1/forecast");
    QUrlQuery query;
    query.addQueryItem("latitude", QString::number(location.latitude(), 'f', 6));
    query.addQueryItem("longitude", QString::number(location.longitude(), 'f', 6));
    query.addQueryItem("daily", "weather_code,temperature_2m_max,temperature_2m_min");
    query.addQueryItem("timezone", "auto");
    query.addQueryItem("forecast_days", "5");
    url.setQuery(query);

    QJsonObject root = fetchJsonObject(url);
    QJsonObject daily = root.value("daily").toObject();

    QJsonArray dates = daily.value("time").toArray();
    QJsonArray maxTemps = daily.value("temperature_2m_max").toArray();
    QJsonArray minTemps = daily.value("temperature_2m_min").toArray();
    QJsonArray codes = daily.value("weather_code").toArray();

    if (dates.isEmpty() || dates.size() != maxTemps.size() || dates.size() != minTemps.size()) {
        throw WeatherException(WeatherErrorType::ParseError,
                               "Forecast data is incomplete or malformed.");
    }

    QVector<ForecastDay> forecast;
    int count = qMin(5, dates.size());
    forecast.reserve(count);

    for (int i = 0; i < count; ++i) {
        QString dateStr = dates.at(i).toString();
        double maxC = maxTemps.at(i).toDouble();
        double minC = minTemps.at(i).toDouble();
        int code = (i < codes.size()) ? codes.at(i).toInt() : 0;

        forecast.append(ForecastDay(dateStr, maxC, minC,
                                    weatherCodeToDescription(code), code));
    }

    return forecast;
}

QString OpenMeteoService::weatherCodeToDescription(int code) {
    if (code == 0) return "Clear Sky";
    if (code == 1) return "Mainly Clear";
    if (code == 2) return "Partly Cloudy";
    if (code == 3) return "Overcast";
    if (code == 45 || code == 48) return "Foggy";
    if (code >= 51 && code <= 57) return "Drizzle";
    if (code >= 61 && code <= 67) return "Rain";
    if (code >= 71 && code <= 77) return "Snow";
    if (code >= 80 && code <= 82) return "Rain Showers";
    if (code >= 85 && code <= 86) return "Snow Showers";
    if (code >= 95) return "Thunderstorm";
    return "Variable";
}

QString OpenMeteoService::weatherCodeToIcon(int code) {
    if (code == 0 || code == 1) return "☀️";
    if (code == 2) return "⛅";
    if (code == 3) return "☁️";
    if (code == 45 || code == 48) return "🌫️";
    if (code >= 51 && code <= 67) return "🌧️";
    if (code >= 71 && code <= 77) return "❄️";
    if (code >= 80 && code <= 86) return "🌦️";
    if (code >= 95) return "⛈️";
    return "🌡️";
}

