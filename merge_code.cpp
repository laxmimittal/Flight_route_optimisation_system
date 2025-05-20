#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <filesystem>

namespace fs = std::filesystem;

int main() {
    std::vector<std::string> files = {
        "main.cpp", "api_fetch.cpp", "api_fetch.hpp",
        "db_manager.cpp", "db_manager.hpp",
        "data_loader.cpp", "data_loader.hpp",
        "dijkstra.cpp", "dijkstra.hpp",
        "generate_map_files.cpp", "generate_map_files.hpp"
    };

    std::ofstream merged("merged_main.cpp");
    if (!merged.is_open()) {
        std::cerr << "❌ Failed to create merged_main.cpp\n";
        return 1;
    }

    for (const auto& file : files) {
        std::ifstream in(file);
        if (!in.is_open()) {
            std::cerr << "⚠️ Could not open: " << file << "\n";
            continue;
        }

        merged << "\n\n// ========== " << file << " ==========\n\n";
        merged << in.rdbuf(); // Copy entire content
        in.close();
    }

    std::cout << "✅ All files merged successfully into merged_main.cpp\n";
    return 0;
}
