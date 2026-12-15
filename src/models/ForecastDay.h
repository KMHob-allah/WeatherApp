#pragma once
#include <QString>

class ForecastDay {
public:
    ForecastDay() = default;
    ForecastDay(const QString& date, double maxTempC, double minTempC,
                const QString& condition, int weatherCode);

    QString date() const;
    double maxTempC() const;
    double minTempC() const;
    QString condition() const;
    int weatherCode() const;

private:
    QString m_date;
    double m_maxTempC = 0.0;
    double m_minTempC = 0.0;
    QString m_condition;
    int m_weatherCode = 0;
};
