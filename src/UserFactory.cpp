/**
 * @author Omar Tantawy
 * @file   UserFactory.cpp
 * @brief  Provides a Factory Method for User Creation
 */

#include "../include/UserFactory.h"
#include "../include/Admin.h"
#include "../include/BookingAgent.h"
#include "../include/Passenger.h"


std::shared_ptr<User> UserFactory::create(
        const std::string &id,
        const std::string &name, 
        const std::string &username, 
        const std::string &password, 
        const std::string &email,
        const std::string &role
    ){
        if(role == "admin"){
            return std::make_shared<Admin>(id, name, username, password, email);
        }
        else if(role == "agent"){
            return std::make_shared<BookingAgent>(id, name, username, password, email);
        }
        else if(role == "passenger"){
            return std::make_shared<Passenger>(id, name, username, password, email);
        }
        else{
            throw InvalidRoleException("Invalid Role: " + role);
        }
        
    }