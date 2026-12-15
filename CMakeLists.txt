cmake_minimum_required(VERSION 3.16)
project(WeatherApp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Network)

add_executable(WeatherApp
    src/main.cpp
    src/utils/WeatherException.h
    src/utils/WeatherException.cpp
    src/models/Location.h
    src/models/Location.cpp
    src/models/CurrentWeather.h
    src/models/CurrentWeather.cpp
    src/models/ForecastDay.h
    src/models/ForecastDay.cpp
    src/utils/UnitConverter.h
    src/utils/UnitConverter.cpp
    src/services/WeatherService.h
    src/services/OpenMeteoService.h
    src/services/OpenMeteoService.cpp
    src/ui/WeatherGUI.h
    src/ui/WeatherGUI.cpp
)

target_include_directories(WeatherApp PRIVATE
    src/models
    src/services
    src/utils
    src/ui
)

target_link_libraries(WeatherApp PRIVATE Qt6::Widgets Qt6::Network)
