# Flight Route Optimisation System

A C++ program that finds the shortest route between two cities and shows it on a map.

## Features

- Dijkstra's algorithm on an airport graph
- Haversine distance calculation
- Lists direct and indirect flights and stores them in SQLite
- Opens the route on a Leaflet / OpenStreetMap map

## Tech Stack

C++17, SQLite, libcurl, nlohmann/json, Leaflet

## Getting Started

```bash
git clone https://github.com/laxmimittal/Flight_route_optimisation_system.git
cd Flight_route_optimisation_system
g++ -std=c++17 -I. main.cpp api_fetch.cpp db_manager.cpp data_loader.cpp dijkstra.cpp generate_map_files.cpp -o route -lcurl -lsqlite3
./route
```

Install libcurl and SQLite first. Flight listings (airlines, prices, durations) are currently sample data, not live results.

## Author

[laxmimittal](https://github.com/laxmimittal)
