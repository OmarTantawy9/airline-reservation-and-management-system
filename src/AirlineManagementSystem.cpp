/**
 * @author Omar Tantawy
 * @file   AirlineManagementSystem.cpp
 * @brief  Implementation of Airline Management System.
 */

#include "../include/AirlineManagementSystem.h"
#include <iostream>

using ams  = AirlineManagementSystem;

SystemRegistry ams::systemRegistry;

#define MAIN_MENU           0
#define ADMIN_MENU          1
#define AGENT_MENU          2
#define PASSENGER_MENU      4
#define EXIT                5

int ams::state = MAIN_MENU;

void ams::start(){

    while(true){
        switch(state){
            case MAIN_MENU:
                mainMenu();
                break;
            case ADMIN_MENU:
                adminMenu();
                break;
            case AGENT_MENU:
                agentMenu();
                break;
            case PASSENGER_MENU:
                passengerMenu();
                break;
            case EXIT:
                return;
        }
    }
}

void ams::mainMenu(){
    
    std::cout << "Welcome to the Airline Management System" << std::endl;

    std::string choice;
    
    while(true){
        std::cin.sync();
        std::cout << "1. Sign Up" << std::endl;
        std::cout << "2. Login" << std::endl;
        std::cout << "3. Exit" << std::endl;
        std::cout << "Enter your choice: " << std::flush;
        std::getline(std::cin, choice);
        switch(std::atoi(choice.c_str())){
            case 1:
                try{
                    systemRegistry.registerUser();
                }
                catch(const InvalidRoleException &e){
                    std::cout << std::endl << e.what() <<  ", Please try again!"  << std::endl << std::endl;
                } 
                catch(const UserExistsException &e){
                    std::cout << e.what() << std::endl << std::endl;
                }               
                return;
            case 2:
                loggin();
                return;
            case 3:
               state = EXIT;
               return;
            default:
                std::cout << "Invalid choice, Please try again" << std::endl;
                break;
        }
    }
}

void ams::loggin(){

    std::string role;
    bool isValid = false;

    while(!isValid){
        std::string choice;

        std::cout << std::endl << "Please select your role" << std::endl;
        std::cout << "1. Administrator" << std::endl;
        std::cout << "2. Booking Agent" << std::endl;
        std::cout << "3. Passenger" << std::endl;
        std::cout << "Enter your choice: ";

        std::cin.sync();
        std::getline(std::cin, choice);

        switch(std::atoi(choice.c_str())) {
            case 1:
                role = "admin";
                std::cout << std::endl << "--- Adminstartor Login ---" << std::endl;
                isValid = true;
                break;
            case 2:
                role = "agent";
                std::cout << std::endl << "--- Booking Agent Login ---" << std::endl;
                isValid = true;
                break;
            case 3:
                role = "passenger";
                std::cout << std::endl << "--- Passenger Login ---" << std::endl;
                isValid = true;
                break;
            default:
               std::cout << "Invalid choice, Please try again" << std::endl;
               break;
        }
    }

    try{
        systemRegistry.loginUser(role);

        if(role == "admin"){
            state = ADMIN_MENU;
        }
        else if(role == "agent"){
            state = AGENT_MENU;
        }
        else {
            state = PASSENGER_MENU;
        }

    }
    catch(const InvalidCredentialsException &e){
        std::cout << std::endl << e.what() << std::endl << std::endl;
    }
    catch(const UserNotFoundException &e){
        std::cout << e.what() << std::endl;
    }
    catch(...){
        std::cout << "Other Exception from " << __PRETTY_FUNCTION__ << std::endl;
    }
}

void ams::adminMenu() {

    std::string choice;

    std::shared_ptr<User> user;

    try{
        user = systemRegistry.getLoggedInUser();
    }
    catch(const NoLoggedInUserException &e){
        std::cout << e.what() << " Please login first!" << std::endl;
        state = MAIN_MENU;
        return;
    }


    auto admin = std::dynamic_pointer_cast<Admin>(user);

    if(!admin){
        throw UnauthorizedAccessException("Unauthorized Access");
    }

    while(true){

        std::cin.sync();
        
        std::cout << std::endl << "--- Administrator Menu ---" << std::endl;
        std::cout << "1. Manage Flights" << std::endl;
        std::cout << "2. Manage Aircraft [Unsupported]" << std::endl;
        std::cout << "3. Manage Users" << std::endl;
        std::cout << "4. Generate Reports" << std::endl;
        std::cout << "5. Logout" << std::endl << std::endl;

        std::cout << "Enter Choice: ";
        std::getline(std::cin, choice);

        switch(std::atoi(choice.c_str())) {
            case 1:
                adminManageFlights(admin);
                break;
            case 2:
                // adminManageAircraft(admin);
                std::cout << "Unsupported :(" << std::endl;
                break;
            case 3:
                adminManageUsers(admin);
                break;
            case 4:
                adminGenerateReports(admin);
                break;
            case 5:
                systemRegistry.logoutUser();
                state = MAIN_MENU;
                return;
            default:
                std::cout << "Invalid choice, Please try again" << std::endl;
                break;
        }
    }

}


void ams::adminManageFlights(const std::shared_ptr<Admin> &admin) {
    
    std::string choice;
    
    while(true){

        std::cin.sync();

        std::cout << std::endl << "--- Manage Flights ---" << std::endl;
        std::cout << "1. Add New Flight" << std::endl;
        std::cout << "2. Update Existing Flight" << std::endl;
        std::cout << "3. Remove Flight" << std::endl;
        std::cout << "4. View All Flights" << std::endl;
        std::cout << "5. Back to Admin Menu" << std::endl << std::endl;

        std::cout << "Enter Choice: " << std::flush;
        
        std::getline(std::cin, choice);

        switch(std::atoi(choice.c_str())){
            case 1:
                admin->addFlight();
                break;
            case 2:
                adminUpdateFlight(admin);
                break;
            case 3:
                admin->removeFlight();
                break;
            case 4:
                admin->displayAllFlights();
                break;
            case 5:
                state = ADMIN_MENU;
                return;
            default:
               std::cout << "Invalid Choice. Please try Again." << std::endl;
               break;
        }
    }
    
}


void ams::adminUpdateFlight(const std::shared_ptr<Admin> &admin) {

    std::cin.sync();

    std::string flightId;
    std::string choice;

    std::cout << std::endl << "--- Update Existing Flight ---" << std::endl;
    
    std::cout << "Enter Flight Number to Update: " << std::flush;
    std::getline(std::cin, flightId);

    if(!admin->existsByFlightId(flightId)){
        std::cout << "Flight with Flight ID \"" << flightId << "\" was not found" << std::endl;
        return;
    }

    while(true){

        std::cin.sync();

        std::cout << "Select information to update:" << std::endl;
        std::cout << "1. Flight Details" << std::endl;
        std::cout << "2. Crew Assignments" << std::endl;
        std::cout << "3. Status" << std::endl;
        std::cout << "4. Back to Manage Flights" << std::endl << std::endl;
        std::cout << "Enter choice: " << std::flush;
        std::getline(std::cin, choice);

        switch(std::atoi(choice.c_str())){
            case 1:
                adminUpdateFlightDetails(admin, flightId);
                break;
            case 2:
                adminUpdateCrewAssignments(admin, flightId);
                break;
            case 3:
                adminUpdateFlightStatus(admin, flightId);
                break;
            case 4:
                return;
            default:
               std::cout << "Invalid choice. Please try again." << std::endl;
                break;
        }
    }

}

void ams::adminUpdateFlightDetails(const std::shared_ptr<Admin> &admin, const std::string &flightId) {

    std::string origin, destination, departureDate, arrivalDate, aircraftType, seatsNumber, status;

    std::cin.sync();

    std::cout << "Enter new flight details:" << std::endl;
    std::cout << "Enter Origin: " << std::flush;
    std::getline(std::cin, origin);
    std::cout << "Enter Destination: " << std::flush;
    std::getline(std::cin, destination);
    std::cout << "Enter Departure Date and Time (YYYY-MM-DD HH:MM): " << std::flush;
    std::getline(std::cin, departureDate);
    std::cout << "Enter Arrival Date and Time (YYYY-MM-DD HH:MM): " << std::flush;
    std::getline(std::cin, arrivalDate);
    std::cout << "Enter Aircraft Type: " << std::flush;
    std::getline(std::cin, aircraftType);
    std::cout << "Enter Total Seats: " << std::flush;
    std::getline(std::cin, seatsNumber);
    std::cout << "Enter Status (Scheduled/Delayed/Canceled): " << std::flush;
    std::getline(std::cin, status);
    
    try{

        auto flight = admin->getFlightById(flightId);

        flight.setOrigin(origin);
        flight.setDestination(destination);
        flight.setDepartureDate(departureDate);
        flight.setArrivalDate(arrivalDate);
        flight.setAircraftType(aircraftType);
        flight.setSeatsNumber(std::atoi(seatsNumber.c_str()));
        flight.setStatus(status);

        admin->updateFlight(flight);

        std::cout << "Flight " << flightId << " Details Updated Successfully" << std::endl << std::endl;    
    }
    catch(const FlightNotFoundException &e){
        std::cout << e.what() << std::endl;
    }
    catch(...){
        std::cout << "Other Exception from " << __PRETTY_FUNCTION__ << std::endl;
    }

}

void ams::adminUpdateCrewAssignments(const std::shared_ptr<Admin> &admin, const std::string &flightId) {
    
    std::cin.sync();

    std::cout << std::endl << "--- Crew Assignments ---" << std::endl;

    try{        
        admin->displayAvailablePilots();

        std::string pilotId;
        std::cout << "Select Pilot by ID (or '0' to skip): " << std::flush;
        std::getline(std::cin, pilotId);
        std::cout << std::endl;
    
        admin->assignPilotToFlight(pilotId, flightId);
    }
    catch(const NoAvailableCrewMembers &e) {
        std::cout << e.what() << std::endl << std::endl;
    }
    catch(const PilotNotFoundException &e){
        std::cout << e.what() << std::endl << std::endl;
    }
    catch(const PilotAlreadyAssignedException &e){
        std::cout << e.what() << std::endl << std::endl;
    }
    

    try {

        admin->displayAvailableFlightAttendants();

        std::string attendantId;
        std::cout << "Select Flight Attendant by ID (or '0' to skip): " << std::flush;
        std::getline(std::cin, attendantId);
        std::cout << std::endl;

        admin->assignFlightAttendantToFlight(attendantId, flightId);

    }
    catch(const NoAvailableCrewMembers &e) {
        std::cout << e.what() << std::endl << std::endl;
        return;
    }
    catch(const FlightAttendantNotFoundException &e){
        std::cout << e.what() << std::endl << std::endl;
        return;
    }
    catch(const FlightAttendantAlreadyAssignedException &e){
        std::cout << e.what() << std::endl << std::endl;
        return;
    }
   
    std::cout << std::endl << "Crew assigned successfully to Flight " << flightId << std::endl << std::endl;

}

void ams::adminUpdateFlightStatus(const std::shared_ptr<Admin> &admin, const std::string &flightId) {

    std::cin.sync();

    try{
        auto flight = admin->getFlightById(flightId);

        std::string status;    

        std::cout << "Enter Status (Scheduled/Delayed/Canceled): " << std::flush;
        std::getline(std::cin, status);

        flight.setStatus(status);

        admin->updateFlight(flight);

        std::cout << "Flight " << flightId << " Status was Updated Successfully" << std::endl << std::endl;
    }
    catch(const FlightNotFoundException &e){
        std::cout << e.what() << std::endl;
    }
    catch(...){
        std::cout << "Other Exception from " << __PRETTY_FUNCTION__ << std::endl;
    }
    
}


void ams::adminManageUsers(const std::shared_ptr<Admin> &admin) {

    std::string choice;
    
    while(true){

        std::cin.sync();

        std::cout << std::endl << "--- Manage Users ---" << std::endl;
        std::cout << "1. Add New User" << std::endl;
        std::cout << "2. Update Existing User" << std::endl;
        std::cout << "3. Remove User" << std::endl;
        std::cout << "4. View All Users" << std::endl;
        std::cout << "5. Search User By ID" << std::endl;
        std::cout << "6. Back to Admin Menu" << std::endl << std::endl;

        std::cout << "Enter Choice: " << std::flush;
        
        std::getline(std::cin, choice);

        switch(std::atoi(choice.c_str())){
            case 1:
                admin->addUser();
                break;
            case 2:
                admin->updateUser();
                break;
            case 3:
                admin->removeUser();
                break;
            case 4:
                admin->displayAllUsers();
                break;
            case 5:
                admin->searchUserById();
                break;
            case 6:
                state = ADMIN_MENU;
                return;
            default:
               std::cout << "Invalid Choice. Please try Again." << std::endl;
               break;
        }
    }
}


void ams::adminGenerateReports(const std::shared_ptr<Admin> &admin) {

    std::cin.sync();
    std::string choice;
    
    while(true){

        std::cout << std::endl << "--- Generate Reports ---" << std::endl;
        std::cout << "1. Operational Reports" << std::endl;
        std::cout << "2. Maintenance Reports [Unsupported]" << std::endl;
        std::cout << "3. User Activity Reports [Unsupported]" << std::endl;
        std::cout << "4. Back to Admin Menu" << std::endl << std::endl;

        std::cout << "Enter Choice: " << std::flush;
        
        std::getline(std::cin, choice);

        switch(std::atoi(choice.c_str())){
            case 1:
                admin->generateOperationalReport();
                break;
            case 2:
                // adminGenerateMaintenanceReport(admin);
                std::cout << "Unsupported :(" << std::endl;
                break;
            case 3:
                // adminGenerateUserActivityReport(admin);
                std::cout << "Unsupported :(" << std::endl;
                break;
            case 4:
                state = ADMIN_MENU;
                return;
            default:
               std::cout << "Invalid Choice. Please try Again." << std::endl;
               break;
        }
    }
}


void ams::agentMenu() {
    std::string choice;

    std::shared_ptr<User> user;

    try{
        user = systemRegistry.getLoggedInUser();
    }
    catch(const NoLoggedInUserException &e){
        std::cout << e.what() << " Please login first!" << std::endl;
        state = MAIN_MENU;
        return;
    }


    auto agent = std::dynamic_pointer_cast<BookingAgent>(user);

    if(!agent){
        throw UnauthorizedAccessException("Unauthorized Access");
    }

    while(true){

        std::cin.sync();
        
        std::cout << std::endl << "--- Booking Agent Menu ---" << std::endl;
        std::cout << "1. Search Flights" << std::endl;
        std::cout << "2. Book a Flight" << std::endl;
        std::cout << "3. Modify Reservation" << std::endl;
        std::cout << "4. Cancel Reservation" << std::endl;
        std::cout << "5. Logout" << std::endl << std::endl;

        std::cout << "Enter Choice: ";
        std::getline(std::cin, choice);

        switch(std::atoi(choice.c_str())) {
            case 1:
                agent->searchFlight();
                break;
            case 2:
                agent->bookFlight();
                break;
            case 3:
                agent->modifyReservation();
                break;
            case 4:
                agent->cancelReservation();
                break;
            case 5:
                systemRegistry.logoutUser();
                state = MAIN_MENU;
                return;
            default:
                std::cout << "Invalid choice, Please try again" << std::endl;
                break;
        }
    }
}


void ams::passengerMenu() {
    std::string choice;

    std::shared_ptr<User> user;

    try{
        user = systemRegistry.getLoggedInUser();
    }
    catch(const NoLoggedInUserException &e){
        std::cout << e.what() << " Please login first!" << std::endl;
        state = MAIN_MENU;
        return;
    }

    auto passenger = std::dynamic_pointer_cast<Passenger>(user);

    if(!passenger){
        throw UnauthorizedAccessException("Unauthorized Access");
    }

    while(true){

        std::cin.sync();
        
        std::cout << std::endl << "--- Passenger Menu ---" << std::endl;
        std::cout << "1. Search Flights" << std::endl;
        std::cout << "2. View My Reservations" << std::endl;
        std::cout << "3. Check-In" << std::endl;
        std::cout << "4. Logout" << std::endl << std::endl;

        std::cout << "Enter Choice: ";
        std::getline(std::cin, choice);

        switch(std::atoi(choice.c_str())) {
            case 1:
                passenger->searchFlights();
                break;
            case 2:
                passenger->viewReservations();
                break;
            case 3:
                passenger->checkIn();
                break;
            case 4:
                systemRegistry.logoutUser();
                state = MAIN_MENU;
                return;
            default:
                std::cout << "Invalid choice, Please try again" << std::endl;
                break;
        }
    }
}
