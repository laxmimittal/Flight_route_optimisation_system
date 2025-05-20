#ifndef DATA_LOADER_HPP
#define DATA_LOADER_HPP

#include <string>
#include <vector>
#include <unordered_map>

struct Airport {
    std::string name, city, country, iata;
    double lat, lon;
};

std::vector<Airport> loadAirportsFromCSV(const std::string& filename);
std::unordered_map<std::string, std::vector<std::pair<std::string, double>>> buildGraph(const std::vector<Airport>& airports);
std::string getIATAFromCity(const std::string& cityName, const std::vector<Airport>& airports);
Airport findAirportByIATA(const std::string& code, const std::vector<Airport>& airports);

#endif
