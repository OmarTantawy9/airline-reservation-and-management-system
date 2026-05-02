/**
 * @author Omar Tantawy
 * @file   UserRepository.cpp
 * @brief  Provides access to User Database
 */

#include "../include/UserRepository.h"
#include "../include/AppConfig.h"
#include "../include/UserFactory.h"
#include "../include/User.h"
#include <iostream>

std::shared_ptr<UserRepository> UserRepository::instance{nullptr};

UserRepository::UserRepository() = default;

UserRepository::~UserRepository() noexcept {
    if(ifs.is_open()){
        ifs.close();
    }
    if(ofs.is_open()){
        ofs.close();
    }
}


std::shared_ptr<UserRepository> UserRepository::getInstance() {
    if(!instance){
        instance.reset(new UserRepository());
    }
    return instance;
}


void UserRepository::addUser(const User &user, const std::string &role) {

    readFromDB();

    if(existsById(user.id)){
        throw UserExistsException("User with ID: \"" + user.id + "\" already exists");
    }
    if(existsByEmail(user.email)){
        throw UserExistsException("User with email: \"" + user.email + "\" already exists");
    }
    if(existsByUsername(user.username)){
        throw UserExistsException("User with username: \"" + user.username + "\" already exists");
    }


    jsonParser.push_back(
            nlohmann::ordered_json {
                {"id", user.id},
                {"name", user.name},
                {"username", user.username},
                {"password", user.password},
                {"email", user.email},
                {"role", role}
            }
    );

    writeToDB();
}


std::shared_ptr<User> UserRepository::searchByUsername(const std::string &userName) {

    readFromDB();

    auto searchByUsername = [&userName](const nlohmann::json &json){
        return json["username"] == userName;

    };

    auto userIt = std::find_if(jsonParser.begin(), jsonParser.end(), searchByUsername);

    if(userIt == jsonParser.end()){
        throw UserNotFoundException("No user with username: \"" + userName + "\" as found");
    }

    return UserFactory::create(
                                (*userIt)["id"],
                                (*userIt)["name"], 
                                (*userIt)["username"], 
                                (*userIt)["password"], 
                                (*userIt)["email"], 
                                (*userIt)["role"]
                            );
                        
}


std::shared_ptr<User> UserRepository::searchById(const std::string &userId) {

    readFromDB();

    auto searchByUsername = [&userId](const nlohmann::json &user){
        return user["id"] == userId;
    };

    auto userIt = std::find_if(jsonParser.begin(), jsonParser.end(), searchByUsername);

    if(userIt == jsonParser.end()){
        throw UserNotFoundException("No user with User ID: \"" + userId + "\" was found");
    }

    return UserFactory::create( 
                                (*userIt)["id"],
                                (*userIt)["name"], 
                                (*userIt)["username"], 
                                (*userIt)["password"], 
                                (*userIt)["email"], 
                                (*userIt)["role"]
                            );
                        
}


bool UserRepository::existsById(const std::string &userId) {
    
    readFromDB();

    auto searchById = [&userId](const nlohmann::json &user){
        return user["id"] == userId;

    };

    auto userIt = std::find_if(jsonParser.begin(), jsonParser.end(), searchById);

    return userIt != jsonParser.end();
}


bool UserRepository::existsByEmail(const std::string &email) {
    
    readFromDB();

    auto searchByEmail = [&email](const nlohmann::json &user){
        return user["email"] == email;

    };

    auto userIt = std::find_if(jsonParser.begin(), jsonParser.end(), searchByEmail);

    return userIt != jsonParser.end();
}


bool UserRepository::existsByUsername(const std::string &username) {
    
    readFromDB();

    auto searchByUsername = [&username](const nlohmann::json &user){
        return user["username"] == username;

    };

    auto userIt = std::find_if(jsonParser.begin(), jsonParser.end(), searchByUsername);

    return userIt != jsonParser.end();
}


void UserRepository::removeUser(const std::string &userId) {
    
    readFromDB();

    auto removeByUsername = [&userId](const nlohmann::json &json){
        return json["id"] == userId;

    };

    auto userIt = std::remove_if(jsonParser.begin(), jsonParser.end(), removeByUsername);

    if(userIt == jsonParser.end()){
        throw UserNotFoundException("No user with User ID: \"" + userId + "\" was found");
    }

    jsonParser.erase(userIt, jsonParser.end());

    writeToDB();
}


void UserRepository::updateUser(const User &user, const std::string &role) {
    
    readFromDB();

    auto updateByUsername = [&user](const nlohmann::json &json){
        return json["id"] == user.getId();

    };
    
    auto userIt = std::find_if(jsonParser.begin(), jsonParser.end(), updateByUsername);

    if(userIt == jsonParser.end()){
        throw UserNotFoundException("No user with username: \"" + user.getId() + "\" was found");
    }

    userIt.value()["name"] = user.name;
    userIt.value()["username"] = user.username;
    userIt.value()["password"] = user.password;
    userIt.value()["email"] = user.email;
    if(!role.empty()){
        userIt.value()["role"] = role;
    }

    writeToDB();

}


void UserRepository::displayAllUsers() {

    readFromDB();

    if(jsonParser.empty()){
        std::cout << "No users found." << std::endl;
        return;
    }

    for(auto &user : jsonParser){
        std::cout << "ID: " << user["id"] << std::endl;
        std::cout << "Name: " << user["name"] << std::endl;
        std::cout << "Username: " << user["username"] << std::endl;
        std::cout << "Password: " << user["password"] << std::endl;
        std::cout << "Email: " << user["email"] << std::endl;
        std::cout << "Role: " << user["role"] << std::endl;
        std::cout << std::endl << std::endl;
    }
}


void UserRepository::readFromDB() {
    ifs.open(AppConfig::USER_DB_PATH);
    if(ifs.is_open()){
        ifs >> jsonParser;
        ifs.close();
    }
}


void UserRepository::writeToDB() {
    ofs.open(AppConfig::USER_DB_PATH, std::ios::trunc);
    if(ofs.is_open()){
        ofs << jsonParser.dump(4);
        ofs.close();
    }
    
}