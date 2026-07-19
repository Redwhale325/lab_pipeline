#pragma once

#include <string>
#include <vector>
#include "Sample.h"
#include "Assay.h"

// A record of a single reading that failed validation, kept for
// reporting/audit purposes (mirrors the audit trail a real
// diagnostics device would need for regulatory traceability).
struct ValidationFault {
    std::string sampleId;
    std::string sensorType;
    double value;
    std::string reason;
};

// Drives a Sample through Queued -> Running -> Complete/Flagged
// based on whether its readings satisfy the given Assay's sensor
// ranges. Unknown sensor types and out-of-range values are both
// treated as faults.
class ResultValidator {
public:
    explicit ResultValidator(const Assay& assay);

    // Validates all readings on the sample and updates its status.
    void validate(Sample& sample);

    const std::vector<ValidationFault>& faults() const;

private:
    const Assay& assay_;
    std::vector<ValidationFault> faults_;
};
