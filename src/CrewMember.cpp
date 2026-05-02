/**
 * @author Omar Tantawy
 * @file   CrewMember.cpp
 * @brief  Crew Members Base Model
 */

#include "../include/CrewMember.h"

CrewMember::CrewMember() = default;
    
CrewMember::CrewMember(const std::string& id, 
           const std::string& firstName, 
           const std::string& lastName, 
           std::optional<std::string> assignedFlightId)
   : id(id), firstName(firstName), lastName(lastName), assignedFlightId(assignedFlightId) {}

CrewMember::~CrewMember() noexcept = default;