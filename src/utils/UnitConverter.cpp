#include "UnitConverter.h"

double UnitConverter::celsiusToFahrenheit(double celsius) {
    return (celsius * 9.0 / 5.0) + 32.0;
}

double UnitConverter::fahrenheitToCelsius(double fahrenheit) {
    return (fahrenheit - 32.0) * 5.0 / 9.0;
}

double UnitConverter::kmhToMph(double kmh) {
    return kmh * 0.621371;
}

double UnitConverter::mphToKmh(double mph) {
    return mph / 0.621371;
}
