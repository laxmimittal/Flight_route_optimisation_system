

// ========== main.cpp ==========

#include <iostream>
#include <cmath>
#include <unordered_map>
#include <vector>
#include <algorithm>
#include <string>
#include <cctype>

#include "api_fetch.hpp"
#include "data_loader.hpp"
#include "dijkstra.hpp"
#include "db_manager.hpp"
#include "generate_map_files.hpp"

// Helper: convert lowercase
std::string toLower(const std::string& s) {
    std::string lower = s;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    return lower;
}

// Map city name to IATA
std::string cityToIATA(const std::unordered_map<std::string, Airport>& airports, const std::string& cityName) {
    std::string c = toLower(cityName);
    for (const auto& [iata, ap] : airports) {
        if (toLower(ap.city) == c) return iata;
    }
    return "";
}

// Haversine formula for distance in km
double calculateDistance(const Airport& a, const Airport& b) {
    double R = 6371.0;
    double dLat = (b.lat - a.lat) * M_PI / 180.0;
    double dLon = (b.lon - a.lon) * M_PI / 180.0;

    double lat1 = a.lat * M_PI / 180.0;
    double lat2 = b.lat * M_PI / 180.0;

    double aVal = std::pow(std::sin(dLat/2),2) + std::pow(std::sin(dLon/2),2) * std::cos(lat1) * std::cos(lat2);
    double c = 2 * std::asin(std::sqrt(aVal));
    return R * c;
}

int main() {
    std::string csvFile = "airport_coordinates.csv";
    std::string apiKey = "b5e40aa8aa80f46cd60cec8c93bd51b5";

    auto airports = loadAirportData(csvFile);
    if (airports.empty()) return 1;

    std::string sourceCity, destCity;
    std::cout << "Enter source city: ";
    std::getline(std::cin, sourceCity);
    std::cout << "Enter destination city: ";
    std::getline(std::cin, destCity);

    std::string srcIATA = cityToIATA(airports, sourceCity);
    std::string dstIATA = cityToIATA(airports, destCity);

    if (srcIATA.empty() || dstIATA.empty()) {
        std::cerr << "❌ Invalid source or destination.\n";
        return 1;
    }

    std::cout << "\n🔍 Searching real-time flights from " << srcIATA << " to " << dstIATA << "...\n";

    auto flights = fetchFlights(srcIATA, dstIATA, apiKey);
    displayFlightsFormatted(flights);

    // Construct weighted graph (based on distance)
    std::unordered_map<std::string, std::vector<std::pair<std::string, double>>> graph;
    for (const auto& [iata1, a1] : airports) {
        for (const auto& [iata2, a2] : airports) {
            if (iata1 != iata2) {
                double dist = calculateDistance(a1, a2);
                if (dist <= 6000) { // connect reasonable pairs
                    graph[iata1].emplace_back(iata2, dist);
                }
            }
        }
    }

    auto route = dijkstra(graph, srcIATA, dstIATA);

    if (route.empty()) {
        std::cout << "❌ No path found.\n";
        return 0;
    }

    std::cout << "\n✅ Optimal Route (via Dijkstra): ";
    for (const auto& r : route) std::cout << r << (r != dstIATA ? " ➝ " : "\n");

    double totalDist = 0;
    for (size_t i = 1; i < route.size(); ++i)
        totalDist += calculateDistance(airports[route[i - 1]], airports[route[i]]);

    std::cout << "📏 Distance: " << (int)totalDist << " km\n";

    generateMapHTML(route, airports);
    std::cout << "🌍 Open map.html to view path on real-time Leaflet map.\n";

    return 0;
}


// ========== api_fetch.cpp ==========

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
    std::string apiUrl = "http://api.aviationstack.com/v1/flights?access_key=" + apiKey + "&dep_iata=" + sourceIATA + "&arr_iata=" + destIATA;

    CURL* curl = curl_easy_init();
    std::string readBuffer;

    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, apiUrl.c_str());
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &readBuffer);
        CURLcode res = curl_easy_perform(curl);
        curl_easy_cleanup(curl);

        if (res != CURLE_OK) {
            std::cerr << "⚠️ API request failed. Using fallback data.\n";
        }
    }

    try {
        auto data = json::parse(readBuffer);
        for (auto& item : data["data"]) {
            FlightData fd;
            fd.airline = item["airline"]["name"].get<std::string>();
            fd.source = item["departure"]["iata"].get<std::string>();
            fd.destination = item["arrival"]["iata"].get<std::string>();
            fd.duration = rand() % 180 + 60;  // random duration if not provided
            fd.price = rand() % 5000 + 5000;  // mock price
            fd.type = "Direct";
            fd.layover = "";
            results.push_back(fd);
        }
    } catch (...) {
        // Fallback flight in case of JSON/API issues
        FlightData fd;
        fd.airline = "Fallback Airlines";
        fd.source = sourceIATA;
        fd.destination = destIATA;
        fd.duration = 120;
        fd.price = 6000;
        fd.type = "Direct";
        fd.layover = "";
        results.push_back(fd);
    }

    return results;
}


// ========== api_fetch.hpp ==========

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

#endif // API_FETCH_HPP


// ========== db_manager.cpp ==========

#include "db_manager.hpp"
#include <iostream>
#include <iomanip>

void displayFlightsFormatted(const std::vector<FlightData>& flights) {
    std::cout << "\n================== 🛫 Available Flights ==================\n\n";

    for (const auto& f : flights) {
        std::cout << "✈️  " << f.airline << "\n";
        std::cout << "📍 Route      : " << f.source << " ➝ " << f.destination << "\n";
        std::cout << "⏱️  Duration   : " << f.duration << " minutes\n";
        std::cout << "💰 Price      : ₹" << f.price << "\n";
        if (!f.layover.empty()) {
            std::cout << "🧳 Layover    : " << f.layover << "\n";
        }
        std::cout << "--------------------------------------------------\n";
    }

    std::cout << "==========================================================\n";
}


// ========== db_manager.hpp ==========

#ifndef DB_MANAGER_HPP
#define DB_MANAGER_HPP

#include "api_fetch.hpp"
#include <string>
#include <vector>

void displayFlightsFormatted(const std::vector<FlightData>& flights);

#endif // DB_MANAGER_HPP


// ========== data_loader.cpp ==========

#include "data_loader.hpp"
#include <fstream>
#include <sstream>
#include <iostream>

std::unordered_map<std::string, Airport> loadAirportData(const std::string& filename) {
    std::unordered_map<std::string, Airport> airportMap;
    std::ifstream file(filename);
    std::string line;

    if (!file.is_open()) {
        std::cerr << "❌ Could not open " << filename << "\n";
        return airportMap;
    }

    std::getline(file, line); // skip header

    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string name, city, country, iata, lat, lon, airline, type, layover, duration, price;

        std::getline(ss, name, ',');
        std::getline(ss, city, ',');
        std::getline(ss, country, ',');
        std::getline(ss, iata, ',');
        std::getline(ss, lat, ',');
        std::getline(ss, lon, ',');
        std::getline(ss, airline, ',');
        std::getline(ss, type, ',');
        std::getline(ss, layover, ',');
        std::getline(ss, duration, ',');
        std::getline(ss, price, ',');

        Airport ap;
        ap.name = name;
        ap.city = city;
        ap.country = country;
        ap.iata = iata;
        ap.lat = std::stod(lat);
        ap.lon = std::stod(lon);

        airportMap[iata] = ap;
    }

    return airportMap;
}


// ========== data_loader.hpp ==========

#ifndef DATA_LOADER_HPP
#define DATA_LOADER_HPP

#include <string>
#include <unordered_map>
#include "generate_map_files.hpp" // for Airport struct

std::unordered_map<std::string, Airport> loadAirportData(const std::string& filename);

#endif // DATA_LOADER_HPP


// ========== dijkstra.cpp ==========

#include "dijkstra.hpp"
#include <unordered_map>
#include <queue>
#include <limits>
#include <vector>
#include <string>

std::vector<std::string> dijkstra(
    const std::unordered_map<std::string, std::vector<std::pair<std::string, double>>>& graph,
    const std::string& source,
    const std::string& destination
) {
    std::unordered_map<std::string, double> distance;
    std::unordered_map<std::string, std::string> previous;

    for (const auto& [node, _] : graph) {
        distance[node] = std::numeric_limits<double>::infinity();
    }

    distance[source] = 0.0;
    using Pair = std::pair<double, std::string>;
    std::priority_queue<Pair, std::vector<Pair>, std::greater<Pair>> pq;
    pq.push({0.0, source});

    while (!pq.empty()) {
        auto [dist, current] = pq.top();
        pq.pop();

        if (current == destination) break;

        for (const auto& [neighbor, weight] : graph.at(current)) {
            double newDist = distance[current] + weight;
            if (newDist < distance[neighbor]) {
                distance[neighbor] = newDist;
                previous[neighbor] = current;
                pq.push({newDist, neighbor});
            }
        }
    }

    std::vector<std::string> path;
    for (std::string at = destination; !at.empty(); at = previous[at]) {
        path.insert(path.begin(), at);
    }

    if (path.front() != source) path.clear();  // No valid path
    return path;
}


// ========== dijkstra.hpp ==========

#ifndef DIJKSTRA_HPP
#define DIJKSTRA_HPP

#include <string>
#include <unordered_map>
#include <vector>

std::vector<std::string> dijkstra(
    const std::unordered_map<std::string, std::vector<std::pair<std::string, double>>>& graph,
    const std::string& source,
    const std::string& destination
);

#endif // DIJKSTRA_HPP


// ========== generate_map_files.cpp ==========

#include "generate_map_files.hpp"
#include <fstream>
#include <iostream>

void generateMapHTML(const std::vector<std::string>& route, const std::unordered_map<std::string, Airport>& airportMap) {
    std::ofstream js("flight_path.js");
    std::ofstream html("map.html");

    if (!js.is_open() || !html.is_open()) {
        std::cerr << "❌ Unable to write Leaflet map files.\n";
        return;
    }

    // JavaScript: Generate the polyline and markers
    js << "var map = L.map('map').setView([" << airportMap.at(route[0]).lat << "," << airportMap.at(route[0]).lon << "], 4);\n";
    js << "L.tileLayer('https://{s}.tile.openstreetmap.org/{z}/{x}/{y}.png').addTo(map);\n";

    js << "var polyline = L.polyline([";
    for (size_t i = 0; i < route.size(); ++i) {
        const auto& airport = airportMap.at(route[i]);
        js << "[" << airport.lat << ", " << airport.lon << "]";
        if (i != route.size() - 1) js << ",";
    }
    js << "], {color: 'green', weight: 4}).addTo(map);\n";

    for (const auto& code : route) {
        const auto& ap = airportMap.at(code);
        js << "L.circleMarker([" << ap.lat << ", " << ap.lon << "], {radius: 5, color: 'blue'}).addTo(map)"
           << ".bindPopup('" << ap.city << " (" << ap.iata << ")');\n";
    }

    js.close();

    // HTML: Minimal Leaflet setup
    html << "<!DOCTYPE html><html><head><title>Flight Path</title>\n";
    html << "<link rel=\"stylesheet\" href=\"https://unpkg.com/leaflet@1.9.3/dist/leaflet.css\" />\n";
    html << "<script src=\"https://unpkg.com/leaflet@1.9.3/dist/leaflet.js\"></script>\n";
    html << "</head><body>\n";
    html << "<div id=\"map\" style=\"height: 100vh;\"></div>\n";
    html << "<script src=\"flight_path.js\"></script>\n";
    html << "</body></html>\n";

    html.close();

    std::cout << "🗺️ Leaflet map files generated: map.html + flight_path.js\n";
}


// ========== generate_map_files.hpp ==========

#ifndef GENERATE_MAP_FILES_HPP
#define GENERATE_MAP_FILES_HPP

#include <string>
#include <vector>
#include <unordered_map>

struct Airport {
    std::string name, city, country, iata;
    double lat, lon;
};

void generateMapHTML(const std::vector<std::string>& route, const std::unordered_map<std::string, Airport>& airportMap);

#endif // GENERATE_MAP_FILES_HPP
