#ifndef DB_MANAGER_HPP
#define DB_MANAGER_HPP

#include "api_fetch.hpp"
#include <vector>
#include <string>

void storeFlightsToDB(const std::vector<FlightData>& flights);
void displayFlightsFromDB(const std::string& src, const std::string& dst);

#endif
