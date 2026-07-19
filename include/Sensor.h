#pragma once

#include <string>

// Abstract base for a sensor type. Each sensor knows its own valid
// operating range and how to report itself. New instrument sensor
// types are added by subclassing this, not by editing existing code
// (open/closed principle) -- mirrors how real instrument firmware
// plugs in new modules.
class Sensor {
public:
    virtual ~Sensor() = default;

    virtual std::string type() const = 0;
    virtual bool isInRange(double value) const = 0;
    virtual std::string describeRange() const = 0;
};

class TemperatureSensor : public Sensor {
public:
    TemperatureSensor(double minCelsius, double maxCelsius);

    std::string type() const override;
    bool isInRange(double value) const override;
    std::string describeRange() const override;

private:
    double min_;
    double max_;
};

class AbsorbanceSensor : public Sensor {
public:
    AbsorbanceSensor(double minAbs, double maxAbs);

    std::string type() const override;
    bool isInRange(double value) const override;
    std::string describeRange() const override;

private:
    double min_;
    double max_;
};
