#include "generate_map_files.hpp"
#include "data_loader.hpp"
#include <fstream>
#include <iostream>
#include <cstdlib>

void generateMapFiles(const std::vector<std::string>& path) {
    std::vector<Airport> airports = loadAirportsFromCSV("airport_coordinates.csv");

    std::ofstream js("flight_path.js");
    js << "var flightPath = [\n";
    for (const auto& code : path) {
        for (const auto& ap : airports) {
            if (ap.iata == code) {
                js << "  [" << ap.lat << ", " << ap.lon << ", \"" << ap.city << "\", \"" << ap.iata << "\"],\n";
                break;
            }
        }
    }
    js << "];\n";
    js.close();

    // Copy template into map.html
    std::ifstream in("map_template.html");
    std::ofstream out("map.html");
    std::string line;
    while (std::getline(in, line)) {
        out << line << "\n";
    }
    in.close();
    out.close();

    // Open in browser
#ifdef _WIN32
    system("start map.html");
#else
    system("xdg-open map.html");
#endif
}
