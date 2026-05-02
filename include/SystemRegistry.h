/**
 * @author Omar Tantawy
 * @file   SystemRegisrty.h
 * @brief  Allow the registry of new users to the system 
 */

#ifndef SYSTEM_REGISTRY_H
#define SYSTEM_REGISTRY_H

#include "UserRepository.h"
#include <fstream>

class SystemRegistry {

    std::shared_ptr<UserRepository> userRepo;  
    nlohmann::ordered_json jsonParser;
    std::ifstream ifs;
    std::ofstream ofs;

public:
    SystemRegistry();
    ~SystemRegistry() noexcept;

    void registerUser();
    std::shared_ptr<User> getLoggedInUser();
    void loginUser(const std::string &role);
    void logoutUser();

};

class NoLoggedInUserException : public std::exception {
    std::string message;
public:

    NoLoggedInUserException(const std::string &message) : message(message) {}
    const char* what() const noexcept override {
        return message.c_str();
    }
};

class InvalidCredentialsException : public std::exception {
    std::string message;
public:

InvalidCredentialsException(const std::string &message) : message(message) {}
    const char* what() const noexcept override {
        return message.c_str();
    }
};

#endif // !SYSTEM_REGISTRY_H