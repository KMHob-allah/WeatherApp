#include "WeatherGUI.h"
#include "OpenMeteoService.h"
#include <QApplication>
#include <memory>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    // استخدام التجريد وتعدد الأشكال (Abstraction & Polymorphism) عبر مؤشر WeatherService
    std::unique_ptr<WeatherService> service = std::make_unique<OpenMeteoService>();
    WeatherGUI window(std::move(service));
    window.show();

    return app.exec();
}
