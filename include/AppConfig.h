/**
 * @author Omar Tantawy
 * @file   AppConfig.h
 * @brief  Application Configuration Constants
 */

#ifndef APP_CONFIG_H
#define APP_CONFIG_H

#include <string>

struct AppConfig {

    inline static const std::string LOGGED_USER_DB_PATH = "./database/logged_user.json";
    inline static const std::string USER_DB_PATH = "./database/user.json";
    inline static const std::string FLIGHT_DB_PATH = "./database/flight.json";
    inline static const std::string PILOT_DB_PATH = "./database/pilot.json";
    inline static const std::string FLIGHT_ATTENDANT_DB_PATH = "./database/flight_attendant.json";
    inline static const std::string RESERVATION_DB_PATH = "./database/reservation.json";
    inline static const std::string SEQUENCE_DB_PATH = "./database/sequence_generator.json";

};

#endif // !APP_CONFIG_H