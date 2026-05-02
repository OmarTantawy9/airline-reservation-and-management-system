/**
 * @author Omar Tantawy
 * @file   Passenger.h
 * @brief  Declaration of User with Passenger privileges.
 */

#ifndef PASSENGER_H
#define PASSENGER_H

#include "User.h"
#include "FlightRepository.h"
#include "ReservationRepository.h"
#include "UserRepository.h"

#include <iostream>
#include <memory>

class Passenger : public User {

    std::shared_ptr<FlightRepository> flightRepo;
    std::shared_ptr<ReservationRepository> reservationRepo;
    std::shared_ptr<UserRepository> userRepo;

public:
    Passenger();
    Passenger(const std::string &name, const std::string &username, const std::string &password, const std::string &email);
    Passenger(const std::string &id, const std::string &name, 
              const std::string &username, const std::string &password, const std::string &email);
    ~Passenger() noexcept;

    // Authorized Operations
    void searchFlights();
    void viewReservations();
    void checkIn();
    
    // friend std::ostream& operator<<(std::ostream &os, const Passenger &passenger);
    friend std::istream& operator>>(std::istream &is, Passenger &passenger);
};


#endif // PASSENGER_H