#include "Sample.h"

std::string toString(SampleStatus status) {
    switch (status) {
        case SampleStatus::Queued:   return "Queued";
        case SampleStatus::Running:  return "Running";
        case SampleStatus::Complete: return "Complete";
        case SampleStatus::Flagged:  return "Flagged";
    }
    return "Unknown";
}

Sample::Sample(std::string id) : id_(std::move(id)) {}

const std::string& Sample::id() const {
    return id_;
}

void Sample::addReading(const Reading& reading) {
    readings_.push_back(reading);
}

const std::vector<Reading>& Sample::readings() const {
    return readings_;
}

SampleStatus Sample::status() const {
    return status_;
}

void Sample::setStatus(SampleStatus status) {
    status_ = status;
}
