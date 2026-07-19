// Minimal self-contained test runner -- no external framework
// dependency, so this builds anywhere g++ does. Swap in Catch2 or
// GoogleTest later if you want richer assertions/reporting.

#include <iostream>
#include <memory>
#include "Assay.h"
#include "Sensor.h"
#include "Sample.h"
#include "ResultValidator.h"

namespace {

int failures = 0;

void check(bool condition, const std::string& description) {
    if (condition) {
        std::cout << "[PASS] " << description << "\n";
    } else {
        std::cout << "[FAIL] " << description << "\n";
        ++failures;
    }
}

Assay makeTestAssay() {
    Assay assay("TestPanel");
    assay.addSensor(std::make_unique<TemperatureSensor>(36.0, 38.0));
    assay.addSensor(std::make_unique<AbsorbanceSensor>(0.1, 1.5));
    return assay;
}

void testInRangeReadingsPass() {
    Assay assay = makeTestAssay();
    ResultValidator validator(assay);

    Sample sample("S1");
    sample.addReading({"temperature", 37.0, 0});
    sample.addReading({"absorbance", 0.8, 1});

    validator.validate(sample);

    check(sample.status() == SampleStatus::Complete,
          "sample with all in-range readings is marked Complete");
    check(validator.faults().empty(),
          "no faults recorded for in-range readings");
}

void testOutOfRangeReadingIsFlagged() {
    Assay assay = makeTestAssay();
    ResultValidator validator(assay);

    Sample sample("S2");
    sample.addReading({"temperature", 41.0, 0}); // out of range
    sample.addReading({"absorbance", 0.5, 1});

    validator.validate(sample);

    check(sample.status() == SampleStatus::Flagged,
          "sample with an out-of-range reading is marked Flagged");
    check(validator.faults().size() == 1,
          "exactly one fault recorded for one bad reading");
}

void testUnknownSensorTypeIsFlagged() {
    Assay assay = makeTestAssay();
    ResultValidator validator(assay);

    Sample sample("S3");
    sample.addReading({"ph", 7.0, 0}); // sensor not defined in assay

    validator.validate(sample);

    check(sample.status() == SampleStatus::Flagged,
          "sample with an undefined sensor type is Flagged");
}

void testEmptySampleIsFlagged() {
    Assay assay = makeTestAssay();
    ResultValidator validator(assay);

    Sample sample("S4"); // no readings added

    validator.validate(sample);

    check(sample.status() == SampleStatus::Flagged,
          "sample with zero readings is Flagged, not silently Complete");
}

void testBoundaryValuesAreInclusive() {
    Assay assay = makeTestAssay();
    ResultValidator validator(assay);

    Sample sample("S5");
    sample.addReading({"temperature", 36.0, 0}); // exactly at min
    sample.addReading({"temperature", 38.0, 1}); // exactly at max

    validator.validate(sample);

    check(sample.status() == SampleStatus::Complete,
          "boundary values equal to min/max are treated as in-range");
}

} // namespace

int main() {
    testInRangeReadingsPass();
    testOutOfRangeReadingIsFlagged();
    testUnknownSensorTypeIsFlagged();
    testEmptySampleIsFlagged();
    testBoundaryValuesAreInclusive();

    std::cout << "\n" << (failures == 0 ? "All tests passed." :
                           std::to_string(failures) + " test(s) failed.") << "\n";
    return failures == 0 ? 0 : 1;
}
