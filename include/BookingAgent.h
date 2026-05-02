/**
 * @author Omar Tantawy
 * @file   BookingAgent.h
 * @brief  Declaration of User with Booking Agent privileges.
 */

#ifndef BOOKING_AGENT_H
#define BOOKING_AGENT_H

#include "User.h"
#include "FlightRepository.h"
#include "ReservationRepository.h"
#include "UserRepository.h"

#include <memory>

class BookingAgent : public User {

    std::shared_ptr<FlightRepository> flightRepo;
    std::shared_ptr<ReservationRepository> reservationRepo;
    std::shared_ptr<UserRepository> userRepo;

public:
    BookingAgent();
    BookingAgent(const std::string &name, const std::string &username, const std::string &password, 
                 const std::string &email);
    BookingAgent(const std::string &id, const std::string &name, const std::string &username, const std::string &password, 
                 const std::string &email);
    ~BookingAgent() noexcept;

    // Authorized Flight Operations
    void searchFlight();
    void bookFlight();
    void modifyReservation();
    void cancelReservation();


    friend std::ostream& operator<<(std::ostream &os, const BookingAgent &bookingAgent);
    friend std::istream& operator>>(std::istream &is, BookingAgent &bookingAgent);

};

#endif // BOOKING_AGENT_H