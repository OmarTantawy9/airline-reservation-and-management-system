/**
 * @author Omar Tantawy
 * @file   UserRepository.h
 * @brief  Provides access to User Database
 */

#ifndef USER_REPOSITORY_H
#define USER_REPOSITORY_H

#include "User.h"
#include "json.hpp"

#include <fstream>
#include <memory>

class UserRepository {

    static std::shared_ptr<UserRepository> instance; // Singleton Instance

    nlohmann::ordered_json jsonParser;
    std::ifstream ifs;
    std::ofstream ofs;
    
    UserRepository();

public:
    ~UserRepository() noexcept;

    UserRepository(const UserRepository&) = delete;
    UserRepository& operator=(const UserRepository&) = delete;

    static std::shared_ptr<UserRepository> getInstance();

    // User DB Operations
    void addUser(const User &user, const std::string &role = "passenger");
    void removeUser(const std::string &userId);
    void updateUser(const User &user, const std::string &role = "");
    std::shared_ptr<User> searchByUsername(const std::string &userName);
    std::shared_ptr<User> searchById(const std::string &userId);
    void displayAllUsers();
    void displayUser();
    bool existsById(const std::string &userId);
    bool existsByEmail(const std::string &email);
    bool existsByUsername(const std::string &username);

private:
    void readFromDB();
    void writeToDB();

};


class UserNotFoundException : std::exception {
    std::string message;

public:
    UserNotFoundException(const std::string &message) : message(message) {}

    const char* what() const noexcept override {
        return message.c_str();
    }
};

class UserExistsException : std::exception {
    std::string message;

public:
    UserExistsException(const std::string &message) : message(message) {}

    const char* what() const noexcept override {
        return message.c_str();
    }
};



#endif // !USER_REPOSITORY_H