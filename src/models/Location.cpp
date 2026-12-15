#include "Location.h"

Location::Location(const QString& city, const QString& country, double latitude, double longitude)
    : m_city(city), m_country(country), m_latitude(latitude), m_longitude(longitude) {}

QString Location::city() const { return m_city; }
QString Location::country() const { return m_country; }
double Location::latitude() const { return m_latitude; }
double Location::longitude() const { return m_longitude; }

QString Location::displayName() const {
    if (m_country.isEmpty()) return m_city;
    return m_city + ", " + m_country;
}
