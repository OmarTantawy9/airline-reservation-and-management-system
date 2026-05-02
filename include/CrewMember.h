/**
 * @author Omar Tantawy
 * @file   CrewMember.h
 * @brief  Crew Members Base Model
 */

#ifndef CREW_MEMBER_H
#define CREW_MEMBER_H

#include <string>
#include <optional>

class CrewMember {
protected:
    std::string id;
    std::string firstName;
    std::string lastName;
    std::optional<std::string> assignedFlightId;

public:
    CrewMember();

    CrewMember(const std::string& id, 
               const std::string& firstName, 
               const std::string& lastName, 
               std::optional<std::string> assignedFlightId = std::nullopt);

    virtual ~CrewMember() noexcept;
};


class NoAvailableCrewMembers : public std::exception {
    std::string message;

public:
    NoAvailableCrewMembers(const std::string &message) : message(message) {}

    const char* what() const noexcept override {
        return message.c_str();
    }
};

#endif