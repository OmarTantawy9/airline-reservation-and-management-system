/**
 * @author Omar Tantawy
 * @file   FlightAttendantRepository.cpp
 * @brief  Provides access to Flight Attendant Database
 */

#include "../include/FlightAttendantRepository.h"
#include "../include/AppConfig.h"

#include <iostream>

std::shared_ptr<FlightAttendantRepository> FlightAttendantRepository::instance{nullptr};

FlightAttendantRepository::FlightAttendantRepository() = default;

FlightAttendantRepository::~FlightAttendantRepository() {
    if(ifs.is_open()){
        ifs.close();
    }
    if(ofs.is_open()){
        ofs.close();
    }
}

std::shared_ptr<FlightAttendantRepository> FlightAttendantRepository::getInstance(){
    if(instance == nullptr){
        instance.reset(new FlightAttendantRepository());
    }
    return instance;
}

void FlightAttendantRepository::addFlightAttendant(const FlightAttendant &flightAttendant){

    readFromDB();

    if(existsById(flightAttendant.id)){
        throw FlightAttendantAlreadyExistsException("Flight Attendant with ID \"" + flightAttendant.id + "\" already exists");
    }

    jsonParser.push_back(
        nlohmann::ordered_json {
            {"id", flightAttendant.id},
            {"firstName", flightAttendant.firstName},
            {"lastName", flightAttendant.lastName},
            {"assignedFlight", flightAttendant.assignedFlightId.value_or("")},
        }
    );

    writeToDB();
}

bool FlightAttendantRepository::existsById(const std::string &flightAttendantId){

    readFromDB();

    auto findFlightAttendantById = [&flightAttendantId](const auto &flightAttendant) { 
        return flightAttendant["id"] == flightAttendantId; 
    };

    auto flightAttendantIt = std::find_if(jsonParser.begin(), jsonParser.end(), findFlightAttendantById);

    return flightAttendantIt != jsonParser.end();
}

void FlightAttendantRepository::removeFlightAttendant(const std::string &flightAttendantId){

    readFromDB();

    auto removeflightAttendantById = [&flightAttendantId](const auto &flightAttendant) { 
        return flightAttendant["id"] == flightAttendantId; 
    };

    auto flightAttendantIt = std::remove_if(jsonParser.begin(), jsonParser.end(), removeflightAttendantById);

    if(flightAttendantIt == jsonParser.end()){
        throw FlightAttendantNotFoundException("Flight Attendant with ID \"" + flightAttendantId + "\" not found");
    }

    jsonParser.erase(flightAttendantIt, jsonParser.end());

    writeToDB();
}

void FlightAttendantRepository::displayAllFlightAttendants(){
    
    readFromDB();

    if(jsonParser.empty()){
        std::cout << "No flight attendants found." << std::endl;
        return;
    }

    std::cout << "Flight Attendants:" << std::endl;
    for(const auto &flightAttendant : jsonParser){
        std::cout << "Flight Attendant ID: " << flightAttendant["id"].get<std::string>() << " - " 
                  << flightAttendant["firstName"].get<std::string>() << " " 
                  << flightAttendant["lastName"].get<std::string>() 
        << std::endl;
        std::cout << "Is Available: " << std::boolalpha << flightAttendant["assignedFlight"].get<std::string>().empty()  << std::endl << std::endl;
    }
}

void FlightAttendantRepository::displayAvailableFlightAttendants(){

    readFromDB();

    if(jsonParser.empty()){
        std::cout << "No flight attendants found." << std::endl;
        return;
    }

    auto inavailableflightAttendants = [](const auto &flightAttendant) { 
        return !std::string(flightAttendant["assignedFlight"]).empty(); 
    };

    auto flightAttendantIt = std::remove_if(jsonParser.begin(), jsonParser.end(), inavailableflightAttendants);

    jsonParser.erase(flightAttendantIt, jsonParser.end());

    if(jsonParser.empty()){
        std::cout << "No available flight attendants found." << std::endl;
        return;
    }

    std::cout << "Available flight attendants:" << std::endl;

    for(const auto &flightAttendant : jsonParser){
        std::cout << "Flight Attendant ID: " << flightAttendant["id"].get<std::string>() << " - " 
                  << flightAttendant["firstName"].get<std::string>() << " " 
                  << flightAttendant["lastName"].get<std::string>() 
        << std::endl;
    }
    std::cout << std::endl;

}

void FlightAttendantRepository::assignFlightAttendantToFlight(const std::string &flightAttendantId, const std::string &flightId) {
    
    readFromDB();

    auto findFlightAttendantById = [&flightAttendantId](const auto &flightAttendant) { 
        return flightAttendant["id"] == flightAttendantId; 
    };

    auto flightAttendantIt = std::find_if(jsonParser.begin(), jsonParser.end(), findFlightAttendantById);

    if(flightAttendantIt == jsonParser.end()){
        throw FlightAttendantNotFoundException("Flight Attendant with ID \"" + flightAttendantId + "\" not found");
    }

    if(!std::string(flightAttendantIt->at("assignedFlight")).empty()){
        throw FlightAttendantAlreadyAssignedException("Flight Attendant with ID \"" + flightAttendantId + "\" is already assigned to a flight");
    }
    
    flightAttendantIt->at("assignedFlight") = flightId;

    writeToDB();
}


void FlightAttendantRepository::readFromDB() {
    ifs.open(AppConfig::FLIGHT_ATTENDANT_DB_PATH);
    if(ifs.is_open()){
        ifs >> jsonParser;
        ifs.close();
    }
}

void FlightAttendantRepository::writeToDB() {
    ofs.open(AppConfig::FLIGHT_ATTENDANT_DB_PATH, std::ios::trunc);
    if(ofs.is_open()){
        ofs << jsonParser.dump(4);
        ofs.close();
    }
}