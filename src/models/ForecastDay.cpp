#include "ForecastDay.h"

ForecastDay::ForecastDay(const QString& date, double maxTempC, double minTempC,
                         const QString& condition, int weatherCode)
    : m_date(date), m_maxTempC(maxTempC), m_minTempC(minTempC),
      m_condition(condition), m_weatherCode(weatherCode) {}

QString ForecastDay::date() const { return m_date; }
double ForecastDay::maxTempC() const { return m_maxTempC; }
double ForecastDay::minTempC() const { return m_minTempC; }
QString ForecastDay::condition() const { return m_condition; }
int ForecastDay::weatherCode() const { return m_weatherCode; }
