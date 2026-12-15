# Weather App (Qt 6 + CMake + C++17)

A desktop weather application built for an Object-Oriented Programming (OOP) course using Qt 6 (`Widgets` and `Network`) and CMake. It fetches real-time current weather conditions and a 5-day forecast from **Open-Meteo** (no API key required).

## Features
- Search for any city by name and display the matching location (city and country).
- View current weather conditions: temperature, feels-like temperature, weather description and icon, humidity, and wind speed.
- View a 5-day forecast with daily high and low temperatures, condition, and weather icon.
- Toggle units between Metric (`°C`, `km/h`) and Imperial (`°F`, `mph`).
- Quick-access recent searches list and persistent user preferences via `QSettings`.
- Graceful error handling using custom `WeatherException` (`InvalidInput`, `CityNotFound`, `NetworkError`, `ParseError`).

## OOP Architecture
- **Abstraction & Polymorphism**: `WeatherGUI` interacts with the abstract `WeatherService` interface (`std::unique_ptr<WeatherService>`), implemented by `OpenMeteoService`.
- **Inheritance**: `OpenMeteoService` inherits from `WeatherService`; `WeatherException` inherits from `std::runtime_error`.
- **Encapsulation**: Data models (`Location`, `CurrentWeather`, `ForecastDay`) keep member variables private and expose `const` getters.
- **Separation of Concerns**: Data models, network/JSON service, unit conversion, exception handling, and GUI are separated into dedicated modules.

## Project Structure
```text
WeatherApp/
├── CMakeLists.txt
├── README.md
├── docs/
│   ├── UML_Diagram.md
│   ├── TEST_PLAN.md
│   └── screenshots/
│       ├── screenshot_success.png
│       └── screenshot_error.png
└── src/
    ├── main.cpp
    ├── models/
    │   ├── Location.h / .cpp
    │   ├── CurrentWeather.h / .cpp
    │   └── ForecastDay.h / .cpp
    ├── services/
    │   ├── WeatherService.h
    │   └── OpenMeteoService.h / .cpp
    ├── utils/
    │   ├── UnitConverter.h / .cpp
    │   └── WeatherException.h / .cpp
    └── ui/
        └── WeatherGUI.h / .cpp
```

## Build and Run (Windows / MinGW / Qt 6)
1. Configure the project using CMake and Ninja:
   ```bash
   cmake -B build -G Ninja -DCMAKE_PREFIX_PATH="C:/Qt/6.12.1/mingw_64"
   ```
2. Build the executable:
   ```bash
   cmake --build build
   ```
3. Run the application:
   ```bash
   .\build\WeatherApp.exe
   ```

## Documentation & Deliverables
- **UML Class Diagram**: [`docs/UML_Diagram.md`](docs/UML_Diagram.md)
- **Testing Plan & Test Cases**: [`docs/TEST_PLAN.md`](docs/TEST_PLAN.md)

## Screenshots
### 1. Successful Weather Search
![Successful Search](docs/screenshots/screenshot_success.png)

### 2. Error Handling (City Not Found)
![Error Handling](docs/screenshots/screenshot_error.png)
