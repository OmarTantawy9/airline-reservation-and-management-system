/**
 * @author Omar Tantawy
 * @file   FlightAttendant.h
 * @brief  Flight Attendant Model 
 */

#ifndef FLIGHT_ATTENDANT_H
#define FLIGHT_ATTENDANT_H

#include "CrewMember.h"

class FlightAttendant : public CrewMember {
    
public:
    FlightAttendant();

    FlightAttendant(const std::string& firstName, const std::string& lastName, 
                    std::optional<std::string> assignedFlightId = std::nullopt);

    ~FlightAttendant() noexcept;

    friend class FlightAttendantRepository;
};

#endif // FLIGHT_ATTENDANT