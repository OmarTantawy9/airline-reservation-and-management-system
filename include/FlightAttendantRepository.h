/**
 * @author Omar Tantawy
 * @file   FlightAttendantRepository.h
 * @brief  Provides access to Flight Attendant Database
 */

#ifndef FLIGHT_ATTENDANT_REPOSITORY_H
#define FLIGHT_ATTENDANT_REPOSITORY_H

#include "FlightAttendant.h"
#include "json.hpp"
#include <fstream>
#include <memory>

class FlightAttendantRepository {

    static std::shared_ptr<FlightAttendantRepository> instance; // Singelton Instance
    nlohmann::ordered_json jsonParser;
    std::ifstream ifs;
    std::ofstream ofs;

    FlightAttendantRepository();

public:
    FlightAttendantRepository(const FlightAttendantRepository&) = delete;
    FlightAttendantRepository& operator=(const FlightAttendantRepository&) = delete;

    ~FlightAttendantRepository();

    
    static std::shared_ptr<FlightAttendantRepository> getInstance();

    // Flight Attendant DB Operations
    void addFlightAttendant(const FlightAttendant &flightAttendant);
    void removeFlightAttendant(const std::string &flightAttendantId);
    void displayAllFlightAttendants();
    void displayAvailableFlightAttendants();
    void assignFlightAttendantToFlight(const std::string &flightAttendantId, const std::string &flightId);
    bool existsById(const std::string &flightAttendantId);

private:
    void readFromDB();
    void writeToDB();
};

class FlightAttendantNotFoundException : public std::exception {
    std::string message;

public:
    FlightAttendantNotFoundException(const std::string& message) : message(message) {}

    const char* what() const noexcept override {
        return message.c_str();
    }
};

class FlightAttendantAlreadyExistsException : public std::exception {
    std::string message;

public:
    FlightAttendantAlreadyExistsException(const std::string& message) : message(message) {}

    const char* what() const noexcept override {
        return message.c_str();
    }
};

class FlightAttendantAlreadyAssignedException : public std::exception {
    std::string message;

public:
    FlightAttendantAlreadyAssignedException(const std::string& message) : message(message) {}

    const char* what() const noexcept override {
        return message.c_str();
    }
};

#endif // !PILOT_REPOSITORY_H