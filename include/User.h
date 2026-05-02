/**
 * @author Omar Tantawy
 * @file   User.h
 * @brief  Users Base Model 
 */

#ifndef USER_H
#define USER_H

#include <string>
#include <cstdint>

class User {
    
protected: 
    std::string id;
    std::string name;
    std::string username;
    std::string password;
    std::string email;

public:
    User();
    User(const std::string &id, const std::string &name, 
         const std::string &username, const std::string &password, const std::string &email);
    virtual ~User() noexcept;

    
    // Getters
    inline std::string getId() const {
        return id;
    }

    inline std::string getName() const {
        return name;
    }

    inline std::string getUsername() const {
        return username;
}

    inline std::string getPassword() const {
        return password;
    }

    inline std::string getEmail() const {
        return email;
    }

    // Setters
    inline void setPassword(const std::string &password) {
        this->password = password;
    }


    friend std::ostream& operator<<(std::ostream &os, const User &user);
    friend std::istream& operator>>(std::istream &is, User &user);

    friend class UserRepository;
};

class InvalidRoleException : public std::exception {
    std::string message;

public:
    InvalidRoleException(const std::string &message) : message(message) {}

    const char* what() const noexcept override {
        return message.c_str();
    }
};

class UnauthorizedAccessException : public std::exception {
    std::string message;

public:
    UnauthorizedAccessException(const std::string &message) : message(message) {}

    const char* what() const noexcept override {
        return message.c_str();
    }
};


#endif // !USER_H