#pragma once
#include <QString>

class Location {
public:
    Location() = default;
    Location(const QString& city, const QString& country, double latitude, double longitude);

    QString city() const;
    QString country() const;
    double latitude() const;
    double longitude() const;
    QString displayName() const;

private:
    QString m_city;
    QString m_country;
    double m_latitude = 0.0;
    double m_longitude = 0.0;
};
