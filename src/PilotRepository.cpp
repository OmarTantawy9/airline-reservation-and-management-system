/**
 * @author Omar Tantawy
 * @file   PilotRepository.cpp
 * @brief  Provides access to Pilot Database
 */

#include "../include/PilotRepository.h"
#include "../include/AppConfig.h"

#include <iostream>

std::shared_ptr<PilotRepository> PilotRepository::instance{nullptr};

PilotRepository::PilotRepository() = default;

PilotRepository::~PilotRepository() {
    if(ifs.is_open()){
        ifs.close();
    }
    if(ofs.is_open()){
        ofs.close();
    }
}

std::shared_ptr<PilotRepository> PilotRepository::getInstance(){
    if(!instance){
        instance.reset(new PilotRepository());
    }
    return instance;
}

void PilotRepository::addPilot(const Pilot &pilot){

    readFromDB();

    if(existsById(pilot.id)){
        throw PilotAlreadyExistsException("Pilot with ID \"" + pilot.id + "\" already exists");
    }

    jsonParser.push_back(
        nlohmann::ordered_json {
            {"id", pilot.id},
            {"firstName", pilot.firstName},
            {"lastName", pilot.lastName},
            {"assignedFlight", pilot.assignedFlightId.value_or("")}
        }
    );

    writeToDB();
}

bool PilotRepository::existsById(const std::string &pilotId) {
    readFromDB();

    auto findPilotById = [&pilotId](const auto &pilot) { 
        return pilot["id"] == pilotId; 
    };

    auto pilotIt = std::find_if(jsonParser.begin(), jsonParser.end(), findPilotById);

    return pilotIt != jsonParser.end();
}

void PilotRepository::removePilot(const std::string &pilotId){

    readFromDB();

    auto removePilotById = [&pilotId](const auto &pilot) { 
        return pilot["id"] == pilotId; 
    };

    auto pilotIt = std::remove_if(jsonParser.begin(), jsonParser.end(), removePilotById);

    if(pilotIt == jsonParser.end()){
        throw PilotNotFoundException("Pilot with ID \"" + pilotId + "\" not found");
    }

    jsonParser.erase(pilotIt, jsonParser.end());

    writeToDB();
}

void PilotRepository::displayAllPilots(){
    
    readFromDB();

    if(jsonParser.empty()){
        std::cout << "No pilots found." << std::endl;
        return;
    }

    std::cout << "Pilots:" << std::endl;
    for(const auto &pilot : jsonParser){
        std::cout << "Pilot ID: " << pilot["id"].get<std::string>() << " - " 
                  << "Captain " << pilot["firstName"].get<std::string>() << " " << pilot["lastName"].get<std::string>() 
        << std::endl;
        std::cout << "Is Available: " << std::boolalpha << pilot["assignedFlight"].get<std::string>().empty()  << std::endl << std::endl;
    }
}

void PilotRepository::displayAvailablePilots(){

    readFromDB();

    if(jsonParser.empty()){
        throw NoAvailableCrewMembers("No Pilots Found");
    }

    auto inavailablePilots = [](const auto &pilot) { 
        return !std::string(pilot["assignedFlight"]).empty();
    };

    auto pilotIt = std::remove_if(jsonParser.begin(), jsonParser.end(), inavailablePilots);

    jsonParser.erase(pilotIt, jsonParser.end());

    if(jsonParser.empty()){
        throw NoAvailableCrewMembers("No Available Pilots Found");
    }

    std::cout << "Available pilots:" << std::endl;

    for(const auto &pilot : jsonParser){
        std::cout << "Pilot ID: " << pilot["id"].get<std::string>() << " - " 
                  << "Captain " << pilot["firstName"].get<std::string>() << " " << pilot["lastName"].get<std::string>() 
        << std::endl;
    }
    std::cout << std::endl;

}

void PilotRepository::assignPilotToFlight(const std::string &pilotId, const std::string &flightId) {
    
    readFromDB();

    auto findPilotById = [&pilotId](const auto &pilot) { 
        return pilot["id"] == pilotId; 
    };

    auto pilotIt = std::find_if(jsonParser.begin(), jsonParser.end(), findPilotById);

    if(pilotIt == jsonParser.end()){
        throw PilotNotFoundException("Pilot with ID \"" + pilotId + "\" not found");
    }

    if(!pilotIt->at("assignedFlight").get<std::string>().empty()){
        throw PilotAlreadyAssignedException("Pilot with ID \"" + pilotId + "\" is already assigned to a flight");
    }

    pilotIt->at("assignedFlight") = flightId;

    

    writeToDB();
}


void PilotRepository::readFromDB() {
    ifs.open(AppConfig::PILOT_DB_PATH);
    if(ifs.is_open()){
        ifs >> jsonParser;
        ifs.close();
    }
}

void PilotRepository::writeToDB() {
    ofs.open(AppConfig::PILOT_DB_PATH, std::ios::trunc);
    if(ofs.is_open()){
        ofs << jsonParser.dump(4);
        ofs.close();
    }
}