#include "api_fetch.hpp"
#include "json.hpp"
#include <curl/curl.h>
#include <sstream>
#include <iostream>

using json = nlohmann::json;

static size_t WriteCallback(void* contents, size_t size, size_t nmemb, std::string* output) {
    size_t totalSize = size * nmemb;
    output->append((char*)contents, totalSize);
    return totalSize;
}

std::vector<FlightData> fetchFlights(const std::string& sourceIATA, const std::string& destIATA, const std::string& apiKey) {
    std::vector<FlightData> results;

    // Simulated or real API fallback
    FlightData fd1 = { "IndiGo", sourceIATA, destIATA, "Direct", "", 120, 6200 };
    FlightData fd2 = { "Air India", sourceIATA, destIATA, "Indirect", "DXB", 240, 8500 };
    FlightData fd3 = { "SpiceJet", sourceIATA, destIATA, "Direct", "", 115, 5900 };

    results.push_back(fd1);
    results.push_back(fd2);
    results.push_back(fd3);

    return results;
}
