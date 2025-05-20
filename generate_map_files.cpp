#include "generate_map_files.hpp"
#include <fstream>
#include <sstream>

void generateMap(const std::vector<std::string>& iataPath, const std::vector<Airport>& airports) {
    std::ofstream js("flight_path.js");
    std::stringstream coordinates;

    coordinates << "var flightPath = [\n";

    for (const std::string& iata : iataPath) {
        for (const auto& airport : airports) {
            if (airport.iata == iata) {
                coordinates << "  [" << airport.lat << ", " << airport.lon << "],\n";
                break;
            }
        }
    }
    coordinates << "];\n";

    js << coordinates.str();

    // Add markers for source and destination
    const Airport& src = findAirportByIATA(iataPath.front(), airports);
    const Airport& dst = findAirportByIATA(iataPath.back(), airports);

    js << "var sourceMarker = L.marker([" << src.lat << ", " << src.lon << "]).addTo(map).bindPopup('Source: "
       << src.city << "');\n";
    js << "var destMarker = L.marker([" << dst.lat << ", " << dst.lon << "]).addTo(map).bindPopup('Destination: "
       << dst.city << "');\n";

    js << "var polyline = L.polyline(flightPath, {color: 'blue', weight: 4}).addTo(map);\n";
    js << "map.fitBounds(polyline.getBounds());\n";
    js.close();

    // Generate the map HTML wrapper
    std::ofstream html("map.html");
    html << R"(<!DOCTYPE html>
<html>
<head>
    <title>Flight Route Map</title>
    <meta charset="utf-8" />
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <link rel="stylesheet" href="https://unpkg.com/leaflet/dist/leaflet.css" />
    <style>
        #map { height: 95vh; width: 100%; }
    </style>
</head>
<body>
    <div id="map"></div>
    <script src="https://unpkg.com/leaflet/dist/leaflet.js"></script>
    <script>
        var map = L.map('map').setView([20.0, 77.0], 4);
        L.tileLayer('https://{s}.tile.openstreetmap.org/{z}/{x}/{y}.png', {
            maxZoom: 18
        }).addTo(map);
    </script>
    <script src="flight_path.js"></script>
</body>
</html>
)";
    html.close();
}
