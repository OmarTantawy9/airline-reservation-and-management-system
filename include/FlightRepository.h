/**
 * @author Omar Tantawy
 * @file   FlightRepository.h
 * @brief  Provides access to Flight Database
 */

#ifndef FLIGHT_REPOSITORY_H
#define FLIGHT_REPOSITORY_H

#include "Flight.h"
#include "json.hpp"
#include <fstream>
#include <memory>

class FlightRepository {

    static std::shared_ptr<FlightRepository> instance; // Singelton Instance
    nlohmann::ordered_json jsonParser;
    std::ifstream ifs;
    std::ofstream ofs;

    FlightRepository();

public:

    FlightRepository(const FlightRepository&) = delete;
    FlightRepository& operator=(const FlightRepository&) = delete;

    ~FlightRepository();

    static std::shared_ptr<FlightRepository> getInstance();
    
    
    // Flight DB Operations
    void addFlight(const Flight& flight);
    void removeFlight(const std::string& flightNumber);
    void updateFlight(const Flight& flight);
    void displayAllFlights();
    Flight getFlightById(const std::string& flightNumber);
    bool existsByFlightId(const std::string& flightNumber);
    void searchFlight(const std::string &origin, const std::string &destination, const std::string &date);
    void generateOperationalReport(const std::string &date);


private:    
    void readFromDB();
    void writeToDB();

};

class FlightNotFoundException : public std::exception {
    std::string message;

public:
    FlightNotFoundException(const std::string& message) : message(message) {}

    const char* what() const noexcept override {
        return message.c_str();
    }
};

class FlightAlreadyExistsException : public std::exception {
    std::string message;

public:
    FlightAlreadyExistsException(const std::string& message) : message(message) {}

    const char* what() const noexcept override {
        return message.c_str();
    }
};

#endif // !FLIGHT_REPOSITORY_H