# Test Plan — Weather App

This document outlines the test plan and test cases for verifying the functionality, unit conversion, persistence, and error handling of the Weather Application (Qt 6, CMake, C++17).

## Scope
- City search and geocoding resolution
- Current weather and 5-day forecast display
- Unit switching between Metric (`°C`, `km/h`) and Imperial (`°F`, `mph`)
- Recent searches and persistent settings (`QSettings`)
- Input validation, missing city handling, network errors, and JSON parsing errors

## Test Cases

| ID | Feature / Scenario | Input / Action | Expected Result | Status |
| :--- | :--- | :--- | :--- | :--- |
| TC-01 | Valid City Search | Enter a valid city name (e.g., `Cairo`) and trigger search | Displays matching city and country, current weather (temperature, feels-like, description, icon, humidity, wind speed), and 5-day forecast | Pass |
| TC-02 | Empty / Whitespace Input | Leave search input empty or enter spaces only, then search | Prevents invalid API request and shows a clear input validation error message | Pass |
| TC-03 | Non-Existent City | Enter an invalid or non-existent city name (e.g., `XyzzyInvalidCity123`) | Displays a clear "city not found" error message without crashing the UI | Pass |
| TC-04 | Metric to Imperial Toggle | Switch units from Metric (`°C`, `km/h`) to Imperial (`°F`, `mph`) | Converts and updates displayed temperatures and wind speeds accurately | Pass |
| TC-05 | Imperial to Metric Toggle | Switch units back from Imperial (`°F`, `mph`) to Metric (`°C`, `km/h`) | Restores Metric (`°C`, `km/h`) formatting across current weather and forecast | Pass |
| TC-06 | Recent Searches & Persistence | Perform searches, close the application, and reopen it | Recent searches and preferred unit/last city settings are preserved via `QSettings` | Pass |
| TC-07 | Network Failure Handling | Disconnect network or block connection during search | Handles network error gracefully and displays an informative error message | Pass |
| TC-08 | Malformed / Unexpected Response | Receive empty or unexpected API response data | Catches parsing error cleanly and displays an error message without crashing | Pass |

## Execution Notes
- Run the built executable (`.\build\WeatherApp.exe`) after configuring and building with CMake and Qt 6.
- Verify that the UI remains responsive and exceptions are caught cleanly without unhandled crashes.
