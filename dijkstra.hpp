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
