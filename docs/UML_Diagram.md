# UML Class Diagram

This diagram illustrates the Object-Oriented design of the Weather Application, highlighting **Abstraction**, **Inheritance**, **Polymorphism**, **Encapsulation**, and **Separation of Concerns**.

```mermaid
classDiagram
    class WeatherService {
        <<abstract>>
        +~WeatherService()
        +fetchWeather(cityName: QString, callback: function)*
    }

    class OpenMeteoService {
        -networkManager: QNetworkAccessManager*
        +OpenMeteoService(parent: QObject*)
        +fetchWeather(cityName: QString, callback: function)
        -parseGeocodingResponse(data: QByteArray): Location
        -parseWeatherResponse(data: QByteArray): pair~CurrentWeather, vector~ForecastDay~~
    }

    class Location {
        -city: QString
        -country: QString
        -latitude: double
        -longitude: double
        +Location(city, country, lat, lon)
        +getCity(): QString
        +getCountry(): QString
        +getLatitude(): double
        +getLongitude(): double
    }

    class CurrentWeather {
        -temperatureC: double
        -feelsLikeC: double
        -humidity: int
        -windSpeedKmh: double
        -weatherCode: int
        -description: QString
        -timestamp: QString
        +getTemperatureC(): double
        +getFeelsLikeC(): double
        +getHumidity(): int
        +getWindSpeedKmh(): double
        +getWeatherCode(): int
        +getDescription(): QString
        +getTimestamp(): QString
    }

    class ForecastDay {
        -date: QString
        -maxTempC: double
        -minTempC: double
        -weatherCode: int
        -description: QString
        +getDate(): QString
        +getMaxTempC(): double
        +getMinTempC(): double
        +getWeatherCode(): int
        +getDescription(): QString
    }

    class UnitConverter {
        +celsiusToFahrenheit(c: double): double$
        +kmhToMph(kmh: double): double$
        +formatTemperature(tempC: double, isMetric: bool): QString$
        +formatWindSpeed(windKmh: double, isMetric: bool): QString$
        +weatherCodeToIcon(code: int): QString$
        +weatherCodeToDescription(code: int): QString$
    }

    class WeatherException {
        -errorType: ErrorType
        +WeatherException(type: ErrorType, message: string)
        +getErrorType(): ErrorType
    }

    class WeatherGUI {
        -service: unique_ptr~WeatherService~
        -isMetric: bool
        -recentSearches: QStringList
        +WeatherGUI(parent: QWidget*)
        -onSearchClicked()
        -onUnitToggled()
        -updateDisplay(loc: Location, current: CurrentWeather, forecast: vector~ForecastDay~)
    }

    WeatherService <|-- OpenMeteoService : implements
    WeatherGUI *-- WeatherService : owns (polymorphic)
    WeatherGUI ..> Location : displays
    WeatherGUI ..> CurrentWeather : displays
    WeatherGUI ..> ForecastDay : displays
    WeatherGUI ..> UnitConverter : uses
    OpenMeteoService ..> Location : creates
    OpenMeteoService ..> CurrentWeather : creates
    OpenMeteoService ..> ForecastDay : creates
    OpenMeteoService ..> WeatherException : throws
    WeatherGUI ..> WeatherException : catches
```

## Design Summary
- **Abstraction & Polymorphism**: `WeatherGUI` depends only on the abstract `WeatherService` interface, allowing new weather providers to be added without modifying the UI[span_4](start_span)[span_4](end_span).
- **Inheritance**: `OpenMeteoService` inherits from `WeatherService`[span_5](start_span)[span_5](end_span), and `WeatherException` extends `std::runtime_error`.
- **Encapsulation**: Data classes (`Location`, `CurrentWeather`, `ForecastDay`) encapsulate all fields as `private` with `const` getter methods[span_6](start_span)[span_6](end_span).
- **Exception Handling**: Custom `WeatherException` categorizes invalid input, city not found, network errors, and JSON parsing failures[span_7](start_span)[span_7](end_span).
-