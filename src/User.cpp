/**
 * @author Omar Tantawy
 * @file   User.cpp
 * @brief  Users Base Model 
 */

#include "../include/User.h"  
 #include <iostream> 
    
    User::User() = default;

    User::User(const std::string &id, const std::string &name, const std::string &username, 
               const std::string &password, const std::string &email) 
                : id(id), name(name), username(username), password(password), email(email) {}
    
    User::~User() noexcept = default;
    

    std::ostream& operator<<(std::ostream &os, const User &user){
        os << "User:" << std::endl;
        os << "    ID: " << user.id << std::endl;
        os << "    Name: " << user.name << std::endl;
        os << "    Username: " << user.username << std::endl;
        os << "    Password: " << user.password << std::endl;
        os << "    Email: " << user.email << std::endl;
        return os;
    }

    std::istream& operator>>(std::istream &is, User &user){
        
        std::cin.sync();

        std::cout << "Enter Name: " << std::flush;
        getline(is, user.name);
        std::cout << "Enter Username: " << std::flush;
        std::getline(is, user.username);
        std::cout << "Enter Password: " << std::flush;
        std::getline(is, user.password);
        std::cout << "Enter Email: " << std::flush;
        std::getline(is, user.email);
        return is;
    }