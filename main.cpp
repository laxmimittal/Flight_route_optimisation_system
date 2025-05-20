#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include "api_fetch.hpp"
#include "db_manager.hpp"
#include "data_loader.hpp"
#include "dijkstra.hpp"
#include "generate_map_files.hpp"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

double calculateDistance(const Airport& a, const Airport& b) {
    const double R = 6371.0;
    double lat1 = a.lat * M_PI / 180.0;
    double lat2 = b.lat * M_PI / 180.0;
    double dLat = lat2 - lat1;
    double dLon = (b.lon - a.lon) * M_PI / 180.0;

    double h = sin(dLat / 2) * sin(dLat / 2) +
               cos(lat1) * cos(lat2) *
               sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(h), sqrt(1 - h));
    return R * c;
}

int main() {
    std::string sourceCity, destCity;
    std::cout << "Enter source city: ";
    std::getline(std::cin, sourceCity);
    std::cout << "Enter destination city: ";
    std::getline(std::cin, destCity);

    std::vector<Airport> airports = loadAirportsFromCSV("airport_coordinates.csv");
    auto graph = buildGraph(airports);
    std::string srcIATA = getIATAFromCity(sourceCity, airports);
    std::string dstIATA = getIATAFromCity(destCity, airports);

    if (srcIATA.empty() || dstIATA.empty()) {
        std::cerr << "Invalid city entered.\n";
        return 1;
    }

    std::string apiKey = "b5e40aa8aa80f46cd60cec8c93bd51b5";
    std::vector<FlightData> flights = fetchFlights(srcIATA, dstIATA, apiKey);
    storeFlightsToDB(flights);

    std::vector<FlightData> directFlights, indirectFlights;
    for (const auto& f : flights) {
        if (f.type == "Direct") directFlights.push_back(f);
        else indirectFlights.push_back(f);
    }

    std::cout << "\n===== Direct Flights =====\n";
    for (const auto& f : directFlights) {
        std::cout << "  Airline: " << f.airline
                  << " | " << f.source << " -> " << f.destination
                  << " | Duration: " << f.duration << " min"
                  << " | Price: INR Rs. " << f.price << "\n";
    }

    std::cout << "\n===== Indirect Flights =====\n";
    for (const auto& f : indirectFlights) {
        std::cout << "  Airline: " << f.airline
                  << " | " << f.source << " -> " << f.layover << " -> " << f.destination
                  << " | Duration: " << f.duration << " min"
                  << " | Price: INR Rs. " << f.price << "\n";
    }

    std::vector<std::string> path = dijkstra(graph, srcIATA, dstIATA);
    std::cout << "\n=> Optimal Route (via Dijkstra): ";
    for (size_t i = 0; i < path.size(); ++i) {
        std::cout << path[i];
        if (i < path.size() - 1) std::cout << " -> ";
    }

    double totalDistance = 0.0;
    for (size_t i = 1; i < path.size(); ++i) {
        Airport a = findAirportByIATA(path[i - 1], airports);
        Airport b = findAirportByIATA(path[i], airports);
        totalDistance += calculateDistance(a, b);
    }

    std::cout << "\n=> Total Distance: " << static_cast<int>(totalDistance) << " km\n";

    generateMap(path, airports);

#if defined(_WIN32)
    system("start map.html");
#elif defined(__APPLE__)
    system("open map.html");
#else
    system("xdg-open map.html");
#endif

    return 0;
}
