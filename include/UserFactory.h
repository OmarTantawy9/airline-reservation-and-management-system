/**
 * @author Omar Tantawy
 * @file   UserFactory.h
 * @brief  Provides a Factory Method for User Creation
 */

#ifndef USER_FACTORY_H
#define USER_FACTORY_H

#include "User.h"
#include <memory>

class UserFactory {
public:
    static std::shared_ptr<User> create(
                const std::string &id,
                const std::string &name, 
                const std::string &username, 
                const std::string &password, 
                const std::string &email,
                const std::string &role
            );

};


#endif // !USER_FACTORY_H