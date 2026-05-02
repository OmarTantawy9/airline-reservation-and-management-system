/**
 * @author Omar Tantawy
 * @file   SystemRegisrty.cpp
 * @brief  Allow the registry of new users to the system 
 */

#include "../include/SystemRegistry.h"
#include "../include/AppConfig.h"
#include "../include/Admin.h"
#include "../include/UserFactory.h"
#include "../include/BookingAgent.h"
#include "../include/Passenger.h"
#include "../include/SHA256.h"
#include <iostream>


SystemRegistry::SystemRegistry() : userRepo(UserRepository::getInstance()) {}

SystemRegistry::~SystemRegistry() noexcept {
    if(ifs.is_open()){
        ifs.close();
    }
    if(ofs.is_open()){
        ofs.close();
    }
}


void SystemRegistry::registerUser(){
    
    std::cin.sync();

    std::string role;
    std::cout << "Enter Role (admin/agent/passenger): ";
    std::getline(std::cin, role);

    if(role == "admin"){
        Admin admin;
        std::cin >> admin;
        admin.setPassword(SHA256::hashPassword(admin.getPassword()));
        userRepo->addUser(admin, role);
    }
    else if(role == "agent"){
        BookingAgent agent;
        std::cin >> agent;
        agent.setPassword(SHA256::hashPassword(agent.getPassword()));
        userRepo->addUser(agent, role);
    }
    else if(role == "passenger"){
        Passenger passenger;
        std::cin >> passenger;
        passenger.setPassword(SHA256::hashPassword(passenger.getPassword()));
        userRepo->addUser(passenger, role);
    }
    else{
        throw InvalidRoleException("Invalid Role: \"" + role + "\"");
    }
    
    std::cout << std::endl << "User Registered Successfully!" << std::endl;
}


std::shared_ptr<User> SystemRegistry::getLoggedInUser() {

    ifs.open(AppConfig::LOGGED_USER_DB_PATH);

    if(ifs.is_open()){
        ifs >> jsonParser;
        ifs.close();
    }

    if(jsonParser.empty()){
        throw NoLoggedInUserException("No User Logged In!");
    }

    return UserFactory::create(
                                jsonParser["id"],
                                jsonParser["name"], 
                                jsonParser["username"], 
                                jsonParser["password"], 
                                jsonParser["email"], 
                                jsonParser["role"]
                            );

}


void SystemRegistry::loginUser(const std::string &role) {
    
    std::cin.sync();

    std::string username;
    std::string password;
    std::cout << "Enter Username: ";
    std::getline(std::cin, username);
    std::cout << "Enter Password: ";
    std::getline(std::cin, password);

    std::shared_ptr<User> user;

    try{
        user = userRepo->searchByUsername(username);
    }
    catch(const UserNotFoundException &e){
        throw InvalidCredentialsException("Invalid Credentials");
    }

    if(user->getPassword() != SHA256::hashPassword(password)) {
        throw InvalidCredentialsException("Invalid Credentials");
    }

    if(role != "admin" && role != "agent" && role != "passenger"){
        throw InvalidRoleException("Invalid Role");
    }

    if((typeid(*user) == typeid(Admin) && role != "admin") ||
       (typeid(*user) == typeid(BookingAgent) && role != "agent") ||
       (typeid(*user) == typeid(Passenger) && role != "passenger")){

        throw UserNotFoundException("No user with username: \"" + username + "\" and role \"" + role +"\" was found");
    }
    

    ofs.open(AppConfig::LOGGED_USER_DB_PATH, std::ios::trunc);
    if(ofs.is_open()){
        ofs << nlohmann::ordered_json {
            {"id", user->getId()},
            {"name", user->getName()},
            {"username", user->getUsername()},
            {"password", user->getPassword()},
            {"email", user->getEmail()},
            {"role", role}
        }.dump(4);
        ofs.close();
    }

    std::cout << std::endl << "User Logged In Successfully!" << std::endl;
}


void SystemRegistry::logoutUser() {
    ofs.open(AppConfig::LOGGED_USER_DB_PATH, std::ios::trunc);
    if(ofs.is_open()){
        ofs.close();
    }
    std::cout << std::endl << "User Logged Out Successfully!" << std::endl;
}



