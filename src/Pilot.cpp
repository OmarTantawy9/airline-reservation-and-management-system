/**
 * @author Omar Tantawy
 * @file   Pilot.cpp
 * @brief  Pilot Model 
 */

#include "../include/Pilot.h"
#include "../include/SequenceRepository.h"

Pilot::Pilot() = default;

Pilot::Pilot(const std::string& firstName, const std::string& lastName, std::optional<std::string> assignedFlightId)
    : CrewMember("PL" + std::to_string(SequenceRepository::getNextPilotId()), firstName, lastName, assignedFlightId) {}

Pilot::~Pilot() noexcept = default;