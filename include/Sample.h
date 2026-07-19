#pragma once

#include <string>
#include <vector>
#include <cstdint>

// A single sensor reading captured for a sample.
struct Reading {
    std::string sensorType;   // e.g. "temperature", "absorbance"
    double value;
    int64_t timestampMs;
};

// Lifecycle states a sample moves through in the pipeline.
enum class SampleStatus {
    Queued,
    Running,
    Complete,
    Flagged
};

std::string toString(SampleStatus status);

// Represents a single lab sample and the readings collected for it.
class Sample {
public:
    explicit Sample(std::string id);

    const std::string& id() const;

    void addReading(const Reading& reading);
    const std::vector<Reading>& readings() const;

    SampleStatus status() const;
    void setStatus(SampleStatus status);

private:
    std::string id_;
    std::vector<Reading> readings_;
    SampleStatus status_ = SampleStatus::Queued;
};
