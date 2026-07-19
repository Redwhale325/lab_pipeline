#include <iostream>
#include <fstream>
#include <memory>
#include "Reader.h"
#include "Assay.h"
#include "Sensor.h"
#include "ResultValidator.h"

namespace {

// Hardcoded assay definition for now. In a later iteration this
// could be loaded from a config file so new assays don't require
// a recompile.
Assay buildDefaultAssay() {
    Assay assay("BasicPanel");
    assay.addSensor(std::make_unique<TemperatureSensor>(36.0, 38.0));
    assay.addSensor(std::make_unique<AbsorbanceSensor>(0.1, 1.5));
    return assay;
}

void writeResultsCsv(const std::string& path, const std::vector<Sample>& samples) {
    std::ofstream out(path);
    out << "sample_id,status,reading_count\n";
    for (const auto& sample : samples) {
        out << sample.id() << "," << toString(sample.status()) << ","
            << sample.readings().size() << "\n";
    }
}

void writeFaultsCsv(const std::string& path, const std::vector<ValidationFault>& faults) {
    std::ofstream out(path);
    out << "sample_id,sensor_type,value,reason\n";
    for (const auto& fault : faults) {
        out << fault.sampleId << "," << fault.sensorType << "," << fault.value
            << "," << fault.reason << "\n";
    }
}

} // namespace

int main(int argc, char** argv) {
    std::string inputPath = argc > 1 ? argv[1] : "data/sample_readings.csv";
    std::string resultsPath = "results.csv";
    std::string faultsPath = "faults.csv";

    std::vector<Sample> samples;
    try {
        samples = Reader::readCsv(inputPath);
    } catch (const std::exception& e) {
        std::cerr << "Error reading input: " << e.what() << "\n";
        return 1;
    }

    if (samples.empty()) {
        std::cerr << "No samples parsed from " << inputPath << "\n";
        return 1;
    }

    Assay assay = buildDefaultAssay();
    ResultValidator validator(assay);

    int completeCount = 0;
    int flaggedCount = 0;

    for (auto& sample : samples) {
        validator.validate(sample);
        if (sample.status() == SampleStatus::Complete) {
            ++completeCount;
        } else if (sample.status() == SampleStatus::Flagged) {
            ++flaggedCount;
        }
    }

    writeResultsCsv(resultsPath, samples);
    writeFaultsCsv(faultsPath, validator.faults());

    std::cout << "Assay: " << assay.name() << "\n";
    std::cout << "Samples processed: " << samples.size() << "\n";
    std::cout << "  Complete: " << completeCount << "\n";
    std::cout << "  Flagged:  " << flaggedCount << "\n";
    std::cout << "Faults recorded: " << validator.faults().size() << "\n";
    std::cout << "Wrote " << resultsPath << " and " << faultsPath << "\n";

    return 0;
}
