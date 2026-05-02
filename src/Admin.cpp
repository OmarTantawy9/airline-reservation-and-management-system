/**
 * @author Omar Tantawy
 * @file   Admin.cpp
 * @brief  Implementation of User with Admin privileges.
 */

#include "../include/Admin.h"
#include "../include/SequenceRepository.h"
#include "../include/BookingAgent.h"
#include "../include/Passenger.h"
#include "../include/SHA256.h"

#include <iostream>

Admin::Admin() : userRepo(UserRepository::getInstance()),
                 flightRepo(FlightRepository::getInstance()),
                 pilotRepo(PilotRepository::getInstance()),
                 FlightAttendantRepo(FlightAttendantRepository::getInstance()) {}

Admin::Admin(const std::string &name, const std::string &username, const std::string &password, const std::string &email)
    : User("A" + std::to_string(SequenceRepository::getNextAdminId()), name, username, password, email), 
        userRepo(UserRepository::getInstance()),
        flightRepo(FlightRepository::getInstance()),
        pilotRepo(PilotRepository::getInstance()),
        FlightAttendantRepo(FlightAttendantRepository::getInstance()) {}

Admin::Admin(const std::string &id, const std::string &name, 
             const std::string &username, const std::string &password, const std::string &email)
    : User(id, name, username, password, email), 
        userRepo(UserRepository::getInstance()),
        flightRepo(FlightRepository::getInstance()),
        pilotRepo(PilotRepository::getInstance()),
        FlightAttendantRepo(FlightAttendantRepository::getInstance()) {}


Admin::~Admin() noexcept = default;


std::istream& operator>>(std::istream &is, Admin &admin) {
    
    is.sync();

    admin.id = "A" + std::to_string(SequenceRepository::getNextAdminId());

    std::cout << "Enter Name: ";
    std::getline(is, admin.name);
    std::cout << "Enter Username: ";
    std::getline(is, admin.username);
    std::cout << "Enter Password: ";
    std::getline(is, admin.password);
    std::cout << "Enter Email: ";
    std::getline(is, admin.email);
    return is;
}

void Admin::addFlight() {

    std::cin.sync();
    
    std::cout << std::endl << "--- Add New Flight ---" << std::endl;
    
    try{
        Flight flight;
        std::cin >> flight;
        flightRepo->addFlight(flight);
        std::cout << "Flight added successfully" << std::endl;
    }
    catch(const FlightAlreadyExistsException &e){
        std::cerr << e.what() << std::endl;
    }
    catch(...){
        std::cerr << "Other Exception from" << __PRETTY_FUNCTION__ << std::endl;
    }

}

void Admin::removeFlight() {

    std::cout << std::endl << "--- Remove a Flight ---" << std::endl;


    std::cin.sync();
    
    try {
        std::string flightNumber;
        std::cout << "Enter Flight Number: ";
        std::cin >> flightNumber;
        flightRepo->removeFlight(flightNumber);
        std::cout << "Flight " << flightNumber << " was removed successfully" << std::endl << std::endl;

    }
    catch(const FlightNotFoundException &e) {
         std::cerr << std::endl << e.what() << std::endl << std::endl; 
    }

}

void Admin::updateFlight(const Flight &flight) {
    flightRepo->updateFlight(flight);
}

void Admin::displayAllFlights() {
    flightRepo->displayAllFlights();
}

Flight Admin::getFlightById(const std::string& flightNumber) {
    return flightRepo->getFlightById(flightNumber);
}

bool Admin::existsByFlightId(const std::string& flightNumber) {
    return flightRepo->existsByFlightId(flightNumber);
}

void Admin::displayAvailablePilots() {
    pilotRepo->displayAvailablePilots();
}

void Admin::displayAvailableFlightAttendants() {
    FlightAttendantRepo->displayAvailableFlightAttendants();
}

void Admin::assignPilotToFlight(const std::string &pilotUsername, const std::string &flightNumber) {
     pilotRepo->assignPilotToFlight(pilotUsername, flightNumber);
}

void Admin::assignFlightAttendantToFlight(const std::string &flightAttendantUsername, const std::string &flightNumber) {
    FlightAttendantRepo->assignFlightAttendantToFlight(flightAttendantUsername, flightNumber);
}

void Admin::addUser(){

    std::string choice;
    std::string role;
    
    while(true){

        std::cin.sync();

        std::cout << std::endl << "--- Add New User ---" << std::endl;
        std::cout << "1. Add Admin" << std::endl;
        std::cout << "2. Add Booking Agent" << std::endl;
        std::cout << "3. Add Passenger" << std::endl;
        std::cout << "4. Back to Manage Users" << std::endl << std::endl;

        std::cout << "Enter Choice: " << std::flush;
        
        std::getline(std::cin, choice);

        try {
            
            if(choice == "1"){
                Admin adminUser;
                std::cin >> adminUser;
                adminUser.setPassword(SHA256::hashPassword(adminUser.getPassword()));
                userRepo->addUser(adminUser, "admin");
            }
            else if(choice == "2"){
                BookingAgent agentUser;
                std::cin >> agentUser;
                agentUser.setPassword(SHA256::hashPassword(agentUser.getPassword()));
                userRepo->addUser(agentUser, "agent");
            }
            else if(choice == "3"){
                Passenger passengerUser;
                std::cin >> passengerUser;
                passengerUser.setPassword(SHA256::hashPassword(passengerUser.getPassword()));
                userRepo->addUser(passengerUser, "passenger");
            }
            else if(choice == "4"){
                return;
            }
            else{
                std::cout << "Invalid Choice. Please try Again." << std::endl;
            }
        }
        catch(const UserExistsException &e){
            std::cout << e.what() << std::endl;
        }
        catch(...){
            std::cout << "Other Exception from " << __PRETTY_FUNCTION__ << std::endl;
        }   
    }
}

void Admin::removeUser(){
    
    std::cin.sync();

    std::string userId;
    std::cout << "Enter User ID: ";
    std::cin >> userId;

    try {
        userRepo->removeUser(userId);
        std::cout << "User \"" << userId << "\" was removed successfully" << std::endl;
    }
    catch(const UserNotFoundException &e){
        std::cout << e.what() << std::endl;
    }

}

void Admin::updateUser(){
    std::cin.sync();

    std::string userId;
    std::cout << "Enter User ID: ";
    std::cin >> userId;

    try{
        auto user = userRepo->searchById(userId);

        std::cout << "Enter new user details:" << std::endl;
        std::cin >> *user;

        userRepo->updateUser(*user);
        std::cout << "User " << userId << " was updated successfully" << std::endl;
    }
    catch(const UserNotFoundException &e){
        std::cout << e.what() << std::endl;
    }
}

std::shared_ptr<User> Admin::searchByUsername(const std::string &userId){
    return userRepo->searchByUsername(userId);
}


void Admin::searchUserById(){

    std::cin.sync();

    std::string userId;
    std::cout << "Enter User ID: ";
    std::cin >> userId;

    try{
        auto user = userRepo->searchById(userId);
        std::cout << *user << std::endl;
    }
    catch(const UserNotFoundException &e){
        std::cout << e.what() << std::endl;
    }

}

void Admin::displayAllUsers(){
    userRepo->displayAllUsers();
}

void Admin::generateOperationalReport() {

    std::cin.sync();

    std::string date;

    std::cout << std::endl << "--- Operational Reports ---" << std::endl;
    std::cout << "Enter Month and Year for Report (YYYY-MM): " << std::flush;
    std::getline(std::cin, date);
    
    std::cout << std::endl << "Generating Operational Report for " << date << std::endl;

    try{
        flightRepo->generateOperationalReport(date);
    }
    catch(const FlightNotFoundException &e){
        std::cout << e.what() << std::endl;
    }

}
