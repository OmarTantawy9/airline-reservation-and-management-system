/**
 * @author Omar Tantawy
 * @file   ReservationRepository.h
 * @brief  Provides access to Reservation Database
 */

#ifndef RESERVATION_REPOSITORY_H
#define RESERVATION_REPOSITORY_H

#include "Reservation.h"
#include "json.hpp"

#include <fstream>
#include <memory>

class ReservationRepository {

    static std::shared_ptr<ReservationRepository> instance; // Singleton Instance


    nlohmann::ordered_json jsonParser;
    std::ifstream ifs;
    std::ofstream ofs;

    ReservationRepository();

public:
    ReservationRepository(const ReservationRepository&) = delete;
    ReservationRepository& operator=(const ReservationRepository&) = delete;

    ~ReservationRepository() noexcept;

    static std::shared_ptr<ReservationRepository> getInstance();

    // Reservation DB Opearations
    void addReservation(const Reservation &reservation);
    void updateReservation(const Reservation &reservation);
    void removeReservation(const std::string &reservationId);
    void displayAllReservations();
    void displayReservation(const std::string &reservationId);
    void displayReservationsForFlight(const std::string &flightId);
    void displayReservationsForPassenger(const std::string &passengerId);
    Reservation getReservationById(const std::string &reservationId);
    bool existsById(const std::string &reservationId);

private:
    void readFromDB();
    void writeToDB();
};

class ReservationNotFoundException : public std::exception {
    std::string message;

public:
    ReservationNotFoundException(const std::string& message) : message(message) {}

    const char* what() const noexcept override {
        return message.c_str();
    }
};

class ReservationAlreadyExistsException : public std::exception {
    std::string message;

public:
    ReservationAlreadyExistsException(const std::string& message) : message(message) {}

    const char* what() const noexcept override {
        return message.c_str();
    }
};

#endif // RESERVATION_REPOSITORY_H