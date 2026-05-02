/**
 * @author Omar Tantawy
 * @file   Admin.h
 * @brief  Declaration of User with Admin privileges.
 */

#ifndef ADMIN_H
#define ADMIN_H

#include "User.h"
#include "UserRepository.h"
#include "FlightRepository.h"
#include "PilotRepository.h"
#include "FlightAttendantRepository.h"

class Admin : public User {

    std::shared_ptr<UserRepository> userRepo;
    std::shared_ptr<FlightRepository> flightRepo;
    std::shared_ptr<PilotRepository> pilotRepo;
    std::shared_ptr<FlightAttendantRepository> FlightAttendantRepo;

public:
    Admin();
    Admin(const std::string &name, const std::string &username, const std::string &password, const std::string &email);
    Admin(const std::string &id, const std::string &name, 
          const std::string &username, const std::string &password, const std::string &email);
    ~Admin() noexcept;

    // Authorized User Operations
    void addUser();
    void removeUser();
    void updateUser();
    std::shared_ptr<User> searchByUsername(const std::string &username);
    void searchUserById();
    void displayAllUsers();

    // Authorized Flight Operations
    void addFlight();
    void removeFlight();
    void updateFlight(const Flight &flight);
    void displayAllFlights();
    Flight getFlightById(const std::string& flightNumber);
    bool existsByFlightId(const std::string& flightNumber);
    void generateOperationalReport();


    // Authorized Crew Operations
    void displayAvailablePilots();
    void displayAvailableFlightAttendants();
    void assignPilotToFlight(const std::string &pilotUsername, const std::string &flightNumber);
    void assignFlightAttendantToFlight(const std::string &flightAttendantUsername, const std::string &flightNumber);
    

    friend std::istream& operator>>(std::istream &is, Admin &admin);
};

#endif // !ADMIN_H