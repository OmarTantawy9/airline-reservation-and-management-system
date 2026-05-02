/**
 * @author Omar Tantawy
 * @file   Pilot.h
 * @brief  Pilot Model 
 */

#ifndef PILOT_H
#define PILOT_H

#include "CrewMember.h"
#include <cstdint>

class Pilot : public CrewMember {
    
public:
    Pilot();

    Pilot(const std::string& firstName, const std::string& lastName, 
          std::optional<std::string> assignedFlightId = std::nullopt);
          
    ~Pilot() noexcept;

    friend class PilotRepository;
};

#endif