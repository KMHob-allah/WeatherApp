#pragma once
#include "Location.h"
#include "CurrentWeather.h"
#include "ForecastDay.h"
#include <QString>
#include <QVector>

class WeatherService {
public:
    virtual ~WeatherService() = default;

    // البحث عن موقع مدينة وإرجاع بياناته (قد يرمي WeatherException)
    virtual Location geocodeCity(const QString& cityName) = 0;

    // جلب الطقس الحالي لموقع محدد (قد يرمي WeatherException)
    virtual CurrentWeather fetchCurrentWeather(const Location& location) = 0;

    // جلب توقعات 5 أيام لموقع محدد (قد يرمي WeatherException)
    virtual QVector<ForecastDay> fetchFiveDayForecast(const Location& location) = 0;
};
