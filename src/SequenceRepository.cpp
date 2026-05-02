/**
 * @author Omar Tantawy
 * @file   SequenceRepository.cpp
 * @brief  Provides access to Sequence Database used for unique ID Generation
 */

#include "../include/SequenceRepository.h"
#include "../include/AppConfig.h"

nlohmann::ordered_json SequenceRepository::jsonParser;
std::ifstream SequenceRepository::ifs;
std::ofstream SequenceRepository::ofs;


uint64_t SequenceRepository::getNextAdminId() {
    readFromDB();
    uint64_t id = jsonParser["adminSequence"];
    jsonParser["adminSequence"] = id + 1;
    writeToDB();
    return id;
}


uint64_t SequenceRepository::getNextAgentId() {
    readFromDB();
    uint64_t id = jsonParser["agentSequence"];
    jsonParser["agentSequence"] = id + 1;
    writeToDB();
    return id;
}


uint64_t SequenceRepository::getNextPassengerId() {
    readFromDB();
    uint64_t id = jsonParser["passengerSequence"];
    jsonParser["passengerSequence"] = id + 1;
    writeToDB();
    return id;
}


uint64_t SequenceRepository::getNextFlightId() {
    readFromDB();
    uint64_t id = jsonParser["flightSequence"];
    jsonParser["flightSequence"] = id + 1;
    writeToDB();
    return id;
}


uint64_t SequenceRepository::getNextReservationId() {
    readFromDB();
    uint64_t id = jsonParser["reservationSequence"];
    jsonParser["reservationSequence"] = id + 1;
    writeToDB();
    return id;
}


uint64_t SequenceRepository::getNextPilotId() {
    readFromDB();
    uint64_t id = jsonParser["pilotSequence"];
    jsonParser["pilotSequence"] = id + 1;
    writeToDB();
    return id;
}


uint64_t SequenceRepository::getNextFlightAttendantId() {
    readFromDB();
    uint64_t id = jsonParser["flightAttendantSequence"];
    jsonParser["flightAttendantSequence"] = id + 1;
    writeToDB();
    return id;
}


void SequenceRepository::readFromDB() {
    ifs.open(AppConfig::SEQUENCE_DB_PATH);
    if(ifs.is_open()) {
        ifs >> jsonParser;
        ifs.close();
    }
}


void SequenceRepository::writeToDB() {
    ofs.open(AppConfig::SEQUENCE_DB_PATH);
    if(ofs.is_open()) {
        ofs << jsonParser.dump(4);
        ofs.close();
    }
}