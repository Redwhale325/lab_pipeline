#include "Assay.h"

Assay::Assay(std::string name) : name_(std::move(name)) {}

void Assay::addSensor(std::unique_ptr<Sensor> sensor) {
    sensors_.push_back(std::move(sensor));
}

const Sensor* Assay::sensorFor(const std::string& sensorType) const {
    for (const auto& sensor : sensors_) {
        if (sensor->type() == sensorType) {
            return sensor.get();
        }
    }
    return nullptr;
}

const std::vector<std::unique_ptr<Sensor>>& Assay::sensors() const {
    return sensors_;
}

const std::string& Assay::name() const {
    return name_;
}
