# UML Class Diagram

This diagram illustrates the Object-Oriented design of the Weather Application, highlighting **Abstraction**, **Inheritance**, **Polymorphism**, **Encapsulation**, and **Separation of Concerns**.

```mermaid
classDiagram
    class WeatherService {
        <<abstract>>
        +~WeatherService()
        +fetchWeather(cityName)*
    }

    class OpenMeteoService {
        -networkManager
        +OpenMeteoService(parent)
        +fetchWeather(cityName)
        -parseGeocodingResponse(data)
        -parseWeatherResponse(data)
    }

    class Location {
        -city
        -country
        -latitude
        -longitude
        +Location(city, country, lat, lon)
        +getCity()
        +getCountry()
        +getLatitude()
        +getLongitude()
    }

    class CurrentWeather {
        -temperatureC
        -feelsLikeC
        -humidity
        -windSpeedKmh
        -weatherCode
        -description
        -timestamp
        +getTemperatureC()
        +getFeelsLikeC()
        +getHumidity()
        +getWindSpeedKmh()
        +getWeatherCode()
        +getDescription()
        +getTimestamp()
    }

    class ForecastDay {
        -date
        -maxTempC
        -minTempC
        -weatherCode
        -description
        +getDate()
        +getMaxTempC()
        +getMinTempC()
        +getWeatherCode()
        +getDescription()
    }

    class UnitConverter {
        +celsiusToFahrenheit(c)
        +kmhToMph(kmh)
        +formatTemperature(tempC, isMetric)
        +formatWindSpeed(windKmh, isMetric)
        +weatherCodeToIcon(code)
        +weatherCodeToDescription(code)
    }

    class WeatherException {
        -errorType
        +WeatherException(type, message)
        +getErrorType()
    }

    class WeatherGUI {
        -service
        -isMetric
        -recentSearches
        +WeatherGUI(parent)
        -onSearchClicked()
        -onUnitToggled()
        -updateDisplay(loc, current, forecast)
    }

    WeatherService <|-- OpenMeteoService : implements
    WeatherGUI *-- WeatherService : owns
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
- **Abstraction & Polymorphism**: `WeatherGUI` depends only on the abstract `WeatherService` interface, allowing new weather providers to be added without modifying the UI.
- **Inheritance**: `OpenMeteoService` inherits from `WeatherService`, and `WeatherException` extends `std::runtime_error`.
- **Encapsulation**: Data classes (`Location`, `CurrentWeather`, `ForecastDay`) encapsulate all fields as `private` with `const` getter methods.
- **Exception Handling**: Custom `WeatherException` categorizes invalid input, city not found, network errors, and JSON parsing failures.
-