#pragma once
#include "WeatherService.h"
#include "Location.h"
#include "CurrentWeather.h"
#include "ForecastDay.h"
#include <QMainWindow>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QHBoxLayout>
#include <QVector>
#include <QStringList>
#include <memory>

class WeatherGUI : public QMainWindow {
    Q_OBJECT

public:
    explicit WeatherGUI(std::unique_ptr<WeatherService> service, QWidget* parent = nullptr);
    ~WeatherGUI() override = default;

private slots:
    void onSearchClicked();
    void onUnitToggleClicked();

private:
    void setupUi();
    void applyStyles();
    void performSearch(const QString& cityName);
    void renderWeatherData();
    void renderForecastCards();
    void renderRecentSearches();
    void loadSettings();
    void saveSettings();
    void addRecentCity(const QString& city);

    QString formatTemperature(double tempC) const;
    QString formatWindSpeed(double windKmh) const;

    std::unique_ptr<WeatherService> m_weatherService;

    // حالة البيانات والوحدات
    bool m_useMetric = true; // true = °C & km/h, false = °F & mph
    bool m_hasData = false;
    Location m_currentLocation;
    CurrentWeather m_currentWeather;
    QVector<ForecastDay> m_forecastDays;
    QStringList m_recentCities;

    // عناصر الواجهة
    QLineEdit* m_searchInput = nullptr;
    QPushButton* m_searchButton = nullptr;
    QPushButton* m_unitButton = nullptr;
    QLabel* m_statusLabel = nullptr;

    // بطاقة الطقس الحالي
    QLabel* m_locationLabel = nullptr;
    QLabel* m_dateLabel = nullptr;
    QLabel* m_iconLabel = nullptr;
    QLabel* m_tempLabel = nullptr;
    QLabel* m_conditionLabel = nullptr;
    QLabel* m_humidityLabel = nullptr;
    QLabel* m_windLabel = nullptr;
    QLabel* m_feelsLikeLabel = nullptr;

    // توقعات 5 أيام
    QHBoxLayout* m_forecastLayout = nullptr;

    // آخر عمليات البحث
    QHBoxLayout* m_recentLayout = nullptr;
};
