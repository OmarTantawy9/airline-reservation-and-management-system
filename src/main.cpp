/**
 * @author Omar Tantawy
 * @file   main.cpp
 * @brief  Entry point for the Airline Management System
 */

#include "../include/AirlineManagementSystem.h"

int main(){

    /*
        Registered Users:
            1. Admin -> username = admin1, password = admin1
            2. Booking Agent -> username = agent1, password = agent1
            3. Passenger -> username = pass1, password = pass1
    */

    AirlineManagementSystem::start();
    
    return 0;
}