#include "ResultValidator.h"

ResultValidator::ResultValidator(const Assay& assay) : assay_(assay) {}

void ResultValidator::validate(Sample& sample) {
    sample.setStatus(SampleStatus::Running);

    if (sample.readings().empty()) {
        faults_.push_back({sample.id(), "", 0.0, "no readings recorded"});
        sample.setStatus(SampleStatus::Flagged);
        return;
    }

    bool anyFault = false;

    for (const auto& reading : sample.readings()) {
        const Sensor* sensor = assay_.sensorFor(reading.sensorType);

        if (sensor == nullptr) {
            faults_.push_back({sample.id(), reading.sensorType, reading.value,
                                "sensor type not defined in assay"});
            anyFault = true;
            continue;
        }

        if (!sensor->isInRange(reading.value)) {
            faults_.push_back({sample.id(), reading.sensorType, reading.value,
                                "value outside range " + sensor->describeRange()});
            anyFault = true;
        }
    }

    sample.setStatus(anyFault ? SampleStatus::Flagged : SampleStatus::Complete);
}

const std::vector<ValidationFault>& ResultValidator::faults() const {
    return faults_;
}
