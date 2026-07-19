#include "Sensor.h"
#include <sstream>

TemperatureSensor::TemperatureSensor(double minCelsius, double maxCelsius)
    : min_(minCelsius), max_(maxCelsius) {}

std::string TemperatureSensor::type() const {
    return "temperature";
}

bool TemperatureSensor::isInRange(double value) const {
    return value >= min_ && value <= max_;
}

std::string TemperatureSensor::describeRange() const {
    std::ostringstream oss;
    oss << min_ << "C - " << max_ << "C";
    return oss.str();
}

AbsorbanceSensor::AbsorbanceSensor(double minAbs, double maxAbs)
    : min_(minAbs), max_(maxAbs) {}

std::string AbsorbanceSensor::type() const {
    return "absorbance";
}

bool AbsorbanceSensor::isInRange(double value) const {
    return value >= min_ && value <= max_;
}

std::string AbsorbanceSensor::describeRange() const {
    std::ostringstream oss;
    oss << min_ << " - " << max_ << " AU";
    return oss.str();
}
