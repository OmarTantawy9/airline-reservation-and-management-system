/**
 * @author Omar Tantawy
 * @file   FlightAttendant.cpp
 * @brief  Flight Attendant Model 
 */

#include "../include/FlightAttendant.h"
#include "../include/SequenceRepository.h"

FlightAttendant::FlightAttendant() = default;

FlightAttendant::FlightAttendant(const std::string& firstName, 
    const std::string& lastName, 
    std::optional<std::string> assignedFlightId)
: CrewMember("FA" + std::to_string(SequenceRepository::getNextFlightAttendantId()), 
firstName, lastName, assignedFlightId) {}

FlightAttendant::~FlightAttendant() noexcept = default;


