# Weather App (Qt 6 + CMake + C++17)

A desktop weather application built for an Object-Oriented Programming (OOP) course using Qt 6 (`Widgets` & `Network`) and CMake, fetching real-time data and a 5-day forecast from **Open-Meteo** (no API key required).

## Features
- Search for any city and view current weather (`temperature`, `feels-like`, `condition`, `icon`, `humidity`, `wind speed`).
- 5-day forecast cards showing date, icon, condition, and high/low temperatures.
- Unit toggle between Metric (`°C`, `km/h`) and Imperial (`°F`, `mph`).
- Recent searches list and persistent settings via `QSettings`.
- Graceful error handling via custom `WeatherException` (`InvalidInput`, `CityNotFound`, `NetworkError`, `ParseError`).

## OOP Architecture
- **Abstraction & Polymorphism**: `WeatherGUI` depends on abstract `WeatherService` (`std::unique_ptr<WeatherService>`), implemented by `OpenMeteoService`.
- **Inheritance**: `OpenMeteoService` inherits from `WeatherService`; `WeatherException` inherits from `std::runtime_error`.
- **Encapsulation**: `Location`, `CurrentWeather`, and `ForecastDay` keep fields private with `const` getters.
- **Separation of Concerns**: Data models, network/JSON service, unit conversion, exceptions, and UI are separated into dedicated `.h`/`.cpp` files.

## Build and Run (Windows / MinGW / Qt 6)
```bash
cmake -B build -G Ninja -DCMAKE_PREFIX_PATH="C:/Qt/6.12.1/mingw_64"
cmake --build build
.\build\WeatherApp.exe
