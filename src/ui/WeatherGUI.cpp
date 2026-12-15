#include "WeatherGUI.h"
#include "OpenMeteoService.h"
#include "UnitConverter.h"
#include "WeatherException.h"
#include <QVBoxLayout>
#include <QGridLayout>
#include <QFrame>
#include <QSettings>
#include <QDateTime>
#include <QApplication>

WeatherGUI::WeatherGUI(std::unique_ptr<WeatherService> service, QWidget* parent)
    : QMainWindow(parent), m_weatherService(std::move(service)) {
    setupUi();
    applyStyles();
    loadSettings();

    if (!m_recentCities.isEmpty()) {
        m_searchInput->setText(m_recentCities.first());
        performSearch(m_recentCities.first());
    }
}

void WeatherGUI::setupUi() {
    setWindowTitle("Weather App - OOP Qt6");
    resize(820, 620);

    QWidget* central = new QWidget(this);
    setCentralWidget(central);

    QVBoxLayout* mainLayout = new QVBoxLayout(central);
    mainLayout->setSpacing(14);
    mainLayout->setContentsMargins(20, 20, 20, 20);

    // 1) شريط البحث وتبديل الوحدات
    QHBoxLayout* topBar = new QHBoxLayout();
    m_searchInput = new QLineEdit(this);
    m_searchInput->setPlaceholderText("Enter city name (e.g., Cairo, London, Tokyo)...");
    m_searchInput->setMinimumHeight(38);

    m_searchButton = new QPushButton("Search", this);
    m_searchButton->setMinimumHeight(38);
    m_searchButton->setMinimumWidth(100);

    m_unitButton = new QPushButton("°C / km/h", this);
    m_unitButton->setMinimumHeight(38);
    m_unitButton->setMinimumWidth(115);

    topBar->addWidget(m_searchInput, 1);
    topBar->addWidget(m_searchButton);
    topBar->addWidget(m_unitButton);
    mainLayout->addLayout(topBar);

    // رسالة الحالة أو الأخطاء
    m_statusLabel = new QLabel("Search for a city to view current weather and 5-day forecast.", this);
    m_statusLabel->setObjectName("statusLabel");
    mainLayout->addWidget(m_statusLabel);

    // 2) بطاقة الطقس الحالي
    QFrame* currentCard = new QFrame(this);
    currentCard->setObjectName("currentCard");
    QGridLayout* cardGrid = new QGridLayout(currentCard);
    cardGrid->setContentsMargins(20, 16, 20, 16);
    cardGrid->setSpacing(8);

    m_locationLabel = new QLabel("--", currentCard);
    m_locationLabel->setObjectName("locationTitle");

    m_dateLabel = new QLabel("", currentCard);
    m_dateLabel->setObjectName("mutedText");

    m_iconLabel = new QLabel("🌤️", currentCard);
    m_iconLabel->setObjectName("currentIcon");
    m_iconLabel->setAlignment(Qt::AlignCenter);

    m_tempLabel = new QLabel("--°C", currentCard);
    m_tempLabel->setObjectName("tempValue");

    m_conditionLabel = new QLabel("--", currentCard);
    m_conditionLabel->setObjectName("conditionText");

    m_humidityLabel = new QLabel("Humidity: --%", currentCard);
    m_windLabel = new QLabel("Wind: --", currentCard);
    m_feelsLikeLabel = new QLabel("Feels like: --", currentCard);

    cardGrid->addWidget(m_locationLabel, 0, 0);
    cardGrid->addWidget(m_dateLabel, 1, 0);
    cardGrid->addWidget(m_iconLabel, 0, 1, 2, 1);
    cardGrid->addWidget(m_tempLabel, 0, 2, Qt::AlignRight);
    cardGrid->addWidget(m_conditionLabel, 1, 2, Qt::AlignRight);

    QHBoxLayout* detailsRow = new QHBoxLayout();
    detailsRow->addWidget(m_humidityLabel);
    detailsRow->addWidget(m_windLabel);
    detailsRow->addWidget(m_feelsLikeLabel);
    detailsRow->addStretch();
    cardGrid->addLayout(detailsRow, 2, 0, 1, 3);

    mainLayout->addWidget(currentCard);

    // 3) توقعات 5 أيام
    QLabel* forecastTitle = new QLabel("5-Day Forecast", this);
    forecastTitle->setObjectName("sectionTitle");
    mainLayout->addWidget(forecastTitle);

    m_forecastLayout = new QHBoxLayout();
    m_forecastLayout->setSpacing(10);
    mainLayout->addLayout(m_forecastLayout);

    // 4) آخر عمليات البحث
    QLabel* recentTitle = new QLabel("Recent Searches:", this);
    recentTitle->setObjectName("sectionTitle");
    mainLayout->addWidget(recentTitle);

    m_recentLayout = new QHBoxLayout();
    m_recentLayout->setSpacing(8);
    m_recentLayout->addStretch();
    mainLayout->addLayout(m_recentLayout);

    connect(m_searchButton, &QPushButton::clicked, this, &WeatherGUI::onSearchClicked);
    connect(m_searchInput, &QLineEdit::returnPressed, this, &WeatherGUI::onSearchClicked);
    connect(m_unitButton, &QPushButton::clicked, this, &WeatherGUI::onUnitToggleClicked);
}

void WeatherGUI::applyStyles() {
    setStyleSheet(R"(
        QMainWindow {
            background-color: #f4f7fb;
        }
        QLineEdit {
            background-color: #ffffff;
            border: 1px solid #cbd5e1;
            border-radius: 8px;
            padding: 6px 12px;
            font-size: 14px;
            color: #0f172a;
        }
        QLineEdit:focus {
            border: 1.5px solid #2563eb;
        }
        QPushButton {
            background-color: #2563eb;
            color: #ffffff;
            border: none;
            border-radius: 8px;
            padding: 8px 14px;
            font-size: 13px;
            font-weight: bold;
        }
        QPushButton:hover {
            background-color: #1d4ed8;
        }
        QFrame#currentCard {
            background-color: #ffffff;
            border: 1px solid #e2e8f0;
            border-radius: 12px;
        }
        QFrame#dayCard {
            background-color: #ffffff;
            border: 1px solid #e2e8f0;
            border-radius: 10px;
        }
        QLabel {
            color: #1e293b;
            font-size: 13px;
        }
        QLabel#locationTitle {
            font-size: 20px;
            font-weight: bold;
            color: #0f172a;
        }
        QLabel#tempValue {
            font-size: 32px;
            font-weight: bold;
            color: #2563eb;
        }
        QLabel#conditionText {
            font-size: 14px;
            font-weight: 600;
            color: #334155;
        }
        QLabel#currentIcon {
            font-size: 40px;
        }
        QLabel#sectionTitle {
            font-size: 15px;
            font-weight: bold;
            color: #0f172a;
        }
        QLabel#mutedText, QLabel#statusLabel {
            color: #475569;
            font-size: 12px;
        }
        QPushButton#recentChip {
            background-color: #e2e8f0;
            color: #1e293b;
            border-radius: 14px;
            padding: 5px 12px;
            font-size: 12px;
            font-weight: normal;
        }
        QPushButton#recentChip:hover {
            background-color: #cbd5e1;
        }
    )");
}

void WeatherGUI::onSearchClicked() {
    performSearch(m_searchInput->text());
}

void WeatherGUI::onUnitToggleClicked() {
    m_useMetric = !m_useMetric;
    m_unitButton->setText(m_useMetric ? "°C / km/h" : "°F / mph");
    if (m_hasData) {
        renderWeatherData();
        renderForecastCards();
    }
}

void WeatherGUI::performSearch(const QString& cityName) {
    if (!m_weatherService) return;

    QApplication::setOverrideCursor(Qt::WaitCursor);
    m_searchButton->setEnabled(false);
    m_statusLabel->setStyleSheet("color: #2563eb; font-size: 12px;");
    m_statusLabel->setText("Fetching weather data...");

    try {
        Location loc = m_weatherService->geocodeCity(cityName);
        CurrentWeather current = m_weatherService->fetchCurrentWeather(loc);
        QVector<ForecastDay> forecast = m_weatherService->fetchFiveDayForecast(loc);

        m_currentLocation = loc;
        m_currentWeather = current;
        m_forecastDays = forecast;
        m_hasData = true;

        addRecentCity(loc.city());
        saveSettings();

        m_statusLabel->setStyleSheet("color: #15803d; font-size: 12px;");
        m_statusLabel->setText("Updated from Open-Meteo");

        renderWeatherData();
        renderForecastCards();
    } catch (const WeatherException& ex) {
        m_statusLabel->setStyleSheet("color: #dc2626; font-size: 12px; font-weight: bold;");
        m_statusLabel->setText(QString::fromStdString(ex.what()));
    } catch (const std::exception& ex) {
        m_statusLabel->setStyleSheet("color: #dc2626; font-size: 12px; font-weight: bold;");
        m_statusLabel->setText(QString("Unexpected error: %1").arg(ex.what()));
    }

    m_searchButton->setEnabled(true);
    QApplication::restoreOverrideCursor();
}

void WeatherGUI::renderWeatherData() {
    m_locationLabel->setText(m_currentLocation.displayName());
    m_dateLabel->setText(m_currentWeather.timestamp().isEmpty()
                         ? QDateTime::currentDateTime().toString("dddd, d MMM yyyy - hh:mm")
                         : m_currentWeather.timestamp());
    m_iconLabel->setText(OpenMeteoService::weatherCodeToIcon(m_currentWeather.weatherCode()));
    m_tempLabel->setText(formatTemperature(m_currentWeather.temperatureC()));
    m_conditionLabel->setText(m_currentWeather.condition());
    m_humidityLabel->setText(QString("Humidity: %1%").arg(m_currentWeather.humidity()));
    m_windLabel->setText(QString("Wind: %1").arg(formatWindSpeed(m_currentWeather.windSpeedKmh())));
    m_feelsLikeLabel->setText(QString("Feels like: %1").arg(formatTemperature(m_currentWeather.feelsLikeC())));
}

void WeatherGUI::renderForecastCards() {
    QLayoutItem* item;
    while ((item = m_forecastLayout->takeAt(0)) != nullptr) {
        if (item->widget()) item->widget()->deleteLater();
        delete item;
    }

    for (const ForecastDay& day : m_forecastDays) {
        QFrame* card = new QFrame(this);
        card->setObjectName("dayCard");
        QVBoxLayout* vBox = new QVBoxLayout(card);
        vBox->setAlignment(Qt::AlignCenter);
        vBox->setSpacing(6);

        QLabel* dateLbl = new QLabel(day.date(), card);
        dateLbl->setStyleSheet("font-weight: bold; color: #0f172a;");
        dateLbl->setAlignment(Qt::AlignCenter);

        QLabel* iconLbl = new QLabel(OpenMeteoService::weatherCodeToIcon(day.weatherCode()), card);
        iconLbl->setStyleSheet("font-size: 26px;");
        iconLbl->setAlignment(Qt::AlignCenter);

        QLabel* condLbl = new QLabel(day.condition(), card);
        condLbl->setStyleSheet("font-size: 11px; color: #475569;");
        condLbl->setAlignment(Qt::AlignCenter);
        condLbl->setWordWrap(true);

        QLabel* tempsLbl = new QLabel(
            QString("H: %1  |  L: %2")
                .arg(formatTemperature(day.maxTempC()), formatTemperature(day.minTempC())),
            card);
        tempsLbl->setStyleSheet("font-size: 12px; font-weight: bold; color: #2563eb;");
        tempsLbl->setAlignment(Qt::AlignCenter);

        vBox->addWidget(dateLbl);
        vBox->addWidget(iconLbl);
        vBox->addWidget(condLbl);
        vBox->addWidget(tempsLbl);

        m_forecastLayout->addWidget(card, 1);
    }
}

void WeatherGUI::addRecentCity(const QString& city) {
    QString clean = city.trimmed();
    if (clean.isEmpty()) return;

    m_recentCities.removeAll(clean);
    m_recentCities.prepend(clean);
    while (m_recentCities.size() > 5) {
        m_recentCities.removeLast();
    }
    renderRecentSearches();
}

void WeatherGUI::renderRecentSearches() {
    QLayoutItem* item;
    while ((item = m_recentLayout->takeAt(0)) != nullptr) {
        if (item->widget()) item->widget()->deleteLater();
        delete item;
    }

    for (const QString& city : m_recentCities) {
        QPushButton* chip = new QPushButton(city, this);
        chip->setObjectName("recentChip");
        chip->setCursor(Qt::PointingHandCursor);
        connect(chip, &QPushButton::clicked, this, [this, city]() {
            m_searchInput->setText(city);
            performSearch(city);
        });
        m_recentLayout->addWidget(chip);
    }
    m_recentLayout->addStretch();
}

void WeatherGUI::loadSettings() {
    QSettings settings("OOPCourse", "WeatherApp");
    m_recentCities = settings.value("recentCities").toStringList();
    m_useMetric = settings.value("useMetric", true).toBool();
    m_unitButton->setText(m_useMetric ? "°C / km/h" : "°F / mph");
    renderRecentSearches();
}

void WeatherGUI::saveSettings() {
    QSettings settings("OOPCourse", "WeatherApp");
    settings.setValue("recentCities", m_recentCities);
    settings.setValue("useMetric", m_useMetric);
}

QString WeatherGUI::formatTemperature(double tempC) const {
    if (m_useMetric) {
        return QString::number(tempC, 'f', 1) + "°C";
    }
    double tempF = UnitConverter::celsiusToFahrenheit(tempC);
    return QString::number(tempF, 'f', 1) + "°F";
}

QString WeatherGUI::formatWindSpeed(double windKmh) const {
    if (m_useMetric) {
        return QString::number(windKmh, 'f', 1) + " km/h";
    }
    double windMph = UnitConverter::kmhToMph(windKmh);
    return QString::number(windMph, 'f', 1) + " mph";
}
