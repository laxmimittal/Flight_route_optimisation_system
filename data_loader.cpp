#include "data_loader.hpp"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iostream>
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif


std::vector<Airport> loadAirportsFromCSV(const std::string& filename) {
    std::ifstream file(filename);
    std::vector<Airport> airports;
    std::string line;

    std::getline(file, line); // Skip header

    while (std::getline(file, line)) {
        std::stringstream ss(line);
        Airport ap;
        std::string token;

        std::getline(ss, ap.name, ',');
        std::getline(ss, ap.city, ',');
        std::getline(ss, ap.country, ',');
        std::getline(ss, ap.iata, ',');
        std::getline(ss, token, ','); ap.lat = std::stod(token);
        std::getline(ss, token, ','); ap.lon = std::stod(token);

        airports.push_back(ap);
    }

    return airports;
}

double haversine(const Airport& a, const Airport& b) {
    const double R = 6371.0;
    double lat1 = a.lat * M_PI / 180.0;
    double lat2 = b.lat * M_PI / 180.0;
    double dLat = lat2 - lat1;
    double dLon = (b.lon - a.lon) * M_PI / 180.0;
    double h = sin(dLat / 2) * sin(dLat / 2) +
               cos(lat1) * cos(lat2) * sin(dLon / 2) * sin(dLon / 2);
    return R * 2 * atan2(sqrt(h), sqrt(1 - h));
}

std::unordered_map<std::string, std::vector<std::pair<std::string, double>>>
buildGraph(const std::vector<Airport>& airports) {
    std::unordered_map<std::string, std::vector<std::pair<std::string, double>>> graph;
    for (const auto& a : airports) {
        for (const auto& b : airports) {
            if (a.iata != b.iata) {
                double dist = haversine(a, b);
                if (dist <= 6000)
                    graph[a.iata].emplace_back(b.iata, dist);
            }
        }
    }
    return graph;
}

std::string getIATAFromCity(const std::string& cityName, const std::vector<Airport>& airports) {
    for (const auto& a : airports) {
        if (a.city == cityName || a.city == cityName) {
            return a.iata;
        }
    }
    return "";
}

Airport findAirportByIATA(const std::string& code, const std::vector<Airport>& airports) {
    for (const auto& a : airports)
        if (a.iata == code)
            return a;
    return Airport{};
}
