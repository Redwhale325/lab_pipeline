#pragma once

#include <string>
#include <vector>
#include "Sample.h"

// Reads a CSV stream of raw instrument readings
// (sample_id,sensor_type,value,timestamp_ms) and groups them into
// Sample objects, one per distinct sample_id, preserving the order
// samples first appear in the file.
class Reader {
public:
    static std::vector<Sample> readCsv(const std::string& path);
};
