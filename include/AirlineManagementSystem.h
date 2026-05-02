/**
 * @author Omar Tantawy
 * @file   AirlineManagementSystem.h
 * @brief  Declaration of Airline Management System.
 */

#ifndef AIRLINE_MANAGEMENT_SYSTEM_H
#define AIRLINE_MANAGEMENT_SYSTEM_H

#include "SystemRegistry.h"
#include "Admin.h"
#include "BookingAgent.h"
#include "Passenger.h"

class AirlineManagementSystem {

    static SystemRegistry systemRegistry;
    static int state;
    
public:

    static void start();
    static void mainMenu();
    static void loggin();


    /************************** ADMIN *******************************/
    static void adminMenu();

    static void adminManageFlights(const std::shared_ptr<Admin> &admin);
    static void adminManageAircraft(const std::shared_ptr<Admin> &admin);
    static void adminManageUsers(const std::shared_ptr<Admin> &admin);
    static void adminGenerateReports(const std::shared_ptr<Admin> &admin);

    static void adminUpdateFlight(const std::shared_ptr<Admin> &admin);

    static void adminUpdateFlightDetails(const std::shared_ptr<Admin> &admin, const std::string &flightId);
    static void adminUpdateCrewAssignments(const std::shared_ptr<Admin> &admin, const std::string &flightId);
    static void adminUpdateFlightStatus(const std::shared_ptr<Admin> &admin, const std::string &flightId);

    /************************** Booking Agent *******************************/
    static void agentMenu();


    /************************** Passenger *******************************/ 
    static void passengerMenu();
    


};


#endif // !AIRLINE_MANAGEMENT_SYSTEM_H