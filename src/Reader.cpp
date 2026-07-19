#include "Reader.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <unordered_map>

namespace {

std::vector<std::string> splitCsvLine(const std::string& line) {
    std::vector<std::string> fields;
    std::stringstream ss(line);
    std::string field;
    while (std::getline(ss, field, ',')) {
        fields.push_back(field);
    }
    return fields;
}

} // namespace

std::vector<Sample> Reader::readCsv(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        throw std::runtime_error("could not open input file: " + path);
    }

    std::vector<Sample> samples;
    std::unordered_map<std::string, size_t> indexById;

    std::string line;
    bool firstLine = true;

    while (std::getline(file, line)) {
        if (line.empty()) continue;

        // Skip a header row if present.
        if (firstLine) {
            firstLine = false;
            if (line.rfind("sample_id", 0) == 0) {
                continue;
            }
        }

        auto fields = splitCsvLine(line);
        if (fields.size() != 4) {
            // Malformed row: skip rather than crash the whole run.
            // A production system would log this to a fault stream.
            continue;
        }

        const std::string& sampleId = fields[0];
        const std::string& sensorType = fields[1];
        double value = 0.0;
        int64_t timestamp = 0;

        try {
            value = std::stod(fields[2]);
            timestamp = std::stoll(fields[3]);
        } catch (const std::exception&) {
            continue; // malformed numeric field, skip row
        }

        auto it = indexById.find(sampleId);
        size_t idx;
        if (it == indexById.end()) {
            samples.emplace_back(sampleId);
            idx = samples.size() - 1;
            indexById[sampleId] = idx;
        } else {
            idx = it->second;
        }

        samples[idx].addReading(Reading{sensorType, value, timestamp});
    }

    return samples;
}
