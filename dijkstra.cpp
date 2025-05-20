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
