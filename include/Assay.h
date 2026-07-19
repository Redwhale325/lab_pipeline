#pragma once

#include <string>
#include <vector>
#include <memory>
#include "Sensor.h"

// An Assay is a named test protocol: it owns the set of sensors
// (and their acceptable ranges) that a sample must satisfy to pass.
// Swapping in a different Assay changes validation behavior without
// touching ResultValidator -- that's the point of the abstraction.
class Assay {
public:
    explicit Assay(std::string name);

    void addSensor(std::unique_ptr<Sensor> sensor);
    const Sensor* sensorFor(const std::string& sensorType) const;
    const std::vector<std::unique_ptr<Sensor>>& sensors() const;

    const std::string& name() const;

private:
    std::string name_;
    std::vector<std::unique_ptr<Sensor>> sensors_;
};
