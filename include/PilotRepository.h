/**
 * @author Omar Tantawy
 * @file   PilotRepository.h
 * @brief  Provides access to Pilot Database
 */

#ifndef PILOT_REPOSITORY_H
#define PILOT_REPOSITORY_H

#include "Pilot.h"
#include "json.hpp"

#include <fstream>
#include <memory>

class PilotRepository {

    static std::shared_ptr<PilotRepository> instance; // Singleton Instance

    nlohmann::ordered_json jsonParser;
    std::ifstream ifs;
    std::ofstream ofs;

    PilotRepository();

public:
    PilotRepository(const PilotRepository&) = delete;
    PilotRepository& operator=(const PilotRepository&) = delete;

    ~PilotRepository() noexcept;

    static std::shared_ptr<PilotRepository> getInstance();
   
    // Pilot DB Operations
    void addPilot(const Pilot &pilot);
    void removePilot(const std::string &pilotId);
    void displayAllPilots();
    void displayAvailablePilots();
    void assignPilotToFlight(const std::string &pilotId, const std::string &flightId);
    bool existsById(const std::string &pilotId);

private:
    // DB I/O
    void readFromDB();
    void writeToDB();
};

class PilotNotFoundException : public std::exception {
    std::string message;

public:
PilotNotFoundException(const std::string& message) : message(message) {}

    const char* what() const noexcept override {
        return message.c_str();
    }
};

class PilotAlreadyExistsException : public std::exception {
    std::string message;

public:
PilotAlreadyExistsException(const std::string& message) : message(message) {}

    const char* what() const noexcept override {
        return message.c_str();
    }
};

class PilotAlreadyAssignedException : public std::exception {
    std::string message;

public:
PilotAlreadyAssignedException(const std::string& message) : message(message) {}

    const char* what() const noexcept override {
        return message.c_str();
    }
};

#endif // !PILOT_REPOSITORY_H