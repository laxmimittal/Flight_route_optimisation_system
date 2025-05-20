#ifndef API_FETCH_HPP
#define API_FETCH_HPP

#include <string>
#include <vector>

struct FlightData {
    std::string airline;
    std::string source;
    std::string destination;
    std::string type;
    std::string layover;
    int duration;
    int price;
};

std::vector<FlightData> fetchFlights(const std::string& sourceIATA, const std::string& destIATA, const std::string& apiKey);

#endif
