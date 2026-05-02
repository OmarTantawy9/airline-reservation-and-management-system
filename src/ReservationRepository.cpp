/**
 * @author Omar Tantawy
 * @file   ReservationRepository.cpp
 * @brief  Provides access to Reservation Database
 */

#include "../include/ReservationRepository.h"
#include "../include/AppConfig.h"
#include <iostream>

std::shared_ptr<ReservationRepository> ReservationRepository::instance{nullptr};

ReservationRepository::ReservationRepository() = default;

ReservationRepository::~ReservationRepository() noexcept {
    if (ifs.is_open()) {
        ifs.close();
    }
    if (ofs.is_open()) {
        ofs.close();
    }
}

std::shared_ptr<ReservationRepository> ReservationRepository::getInstance() {
    if (!instance) {
        instance.reset(new ReservationRepository());
    }
    return instance;
}


void ReservationRepository::addReservation(const Reservation &reservation) {
    readFromDB();

    if(existsById(reservation.reservationId)){
        throw ReservationAlreadyExistsException("Reservation with ID \"" + reservation.reservationId + "\" already exists");
    }

    jsonParser.push_back(
        nlohmann::ordered_json {
            {"reservationId", reservation.reservationId},
            {"passengerId", reservation.passengerId},
            {"flightNumber", reservation.flightNumber},
            {"seatNumber", reservation.seatNumber},
            {"ticketPrice", reservation.ticketPrice},
            {"paymentMethod", reservation.paymentMethod},
            {"paymentDetails", reservation.paymentDetails},
            {"status", reservation.status}
        }
    );

    writeToDB();
}


bool ReservationRepository::existsById(const std::string &reservationId) {
    readFromDB();

    auto findReservationById = [&reservationId](const auto &reservation) {
        return reservation["reservationId"] == reservationId;
    };

    return std::find_if(jsonParser.begin(), jsonParser.end(), findReservationById) != jsonParser.end();
}


void ReservationRepository::updateReservation(const Reservation &reservation) {
    readFromDB();

    auto updateReservationById = [&reservation](const auto &res) {
        return res["reservationId"] == reservation.reservationId;
    };

    auto reservationIt = std::find_if(jsonParser.begin(), jsonParser.end(), updateReservationById);

    if (reservationIt == jsonParser.end()) {
        throw ReservationNotFoundException("Reservation with ID \"" + reservation.reservationId + "\" not found");
    }

    reservationIt->at("passengerId") = reservation.passengerId;
    reservationIt->at("flightNumber") = reservation.flightNumber;
    reservationIt->at("seatNumber") = reservation.seatNumber;
    reservationIt->at("ticketPrice") = reservation.ticketPrice;
    reservationIt->at("paymentMethod") = reservation.paymentMethod;
    reservationIt->at("status") = reservation.status;

    writeToDB();
}

void ReservationRepository::removeReservation(const std::string &reservationId) {
    readFromDB();

    auto removeReservationById = [&reservationId](const auto &reservation) {
        return reservation["reservationId"] == reservationId;
    };

    auto reservationIt = std::remove_if(jsonParser.begin(), jsonParser.end(), removeReservationById);

    if (reservationIt == jsonParser.end()) {
        throw ReservationNotFoundException("Reservation with ID \"" + reservationId + "\" not found");
    }

    jsonParser.erase(reservationIt, jsonParser.end());

    writeToDB();
}

Reservation ReservationRepository::getReservationById(const std::string &reservationId) {
    readFromDB();

    auto findReservationById = [&reservationId](const auto &reservation) {
        return reservation["reservationId"] == reservationId;
    };

    auto reservationIt = std::find_if(jsonParser.begin(), jsonParser.end(), findReservationById);

    if (reservationIt == jsonParser.end()) {
        throw ReservationNotFoundException("Reservation with ID \"" + reservationId + "\" not found");
    }

    return Reservation{
        reservationIt->at("reservationId").get<std::string>(),
        reservationIt->at("passengerId").get<std::string>(),
        reservationIt->at("flightNumber").get<std::string>(),
        reservationIt->at("seatNumber").get<std::string>(),
        reservationIt->at("ticketPrice").get<double>(),
        reservationIt->at("paymentMethod").get<std::string>(),
        reservationIt->at("paymentDetails").get<std::string>(),
        reservationIt->at("status").get<std::string>()
    };
}

void ReservationRepository::displayAllReservations() {
    readFromDB();

    if (jsonParser.empty()) {
        std::cout << "Empty" << std::endl;
        throw ReservationNotFoundException("No Reservations Found");
    }

    std::cout << "Reservations:" << std::endl;
    for (const auto &reservation : jsonParser) {
        std::cout << "Reservation ID: " << reservation["reservationId"].get<std::string>() << " - "
                  << "Passenger ID: " << reservation["passengerId"].get<std::string>() << " - "
                  << "Flight Number: " << reservation["flightNumber"].get<std::string>() << " - "
                  << "Seat Number: " << reservation["seatNumber"].get<std::string>() << " - "
                  << "Ticket Price: " << reservation["ticketPrice"].get<double>() << " - "
                  << "Payment Method: " << reservation["paymentMethod"].get<std::string>() << std::endl;
    }
}

void ReservationRepository::displayReservation(const std::string &reservationId) {
    readFromDB();

    auto findReservationById = [&reservationId](const auto &reservation) {
        return reservation["reservationId"] == reservationId;
    };

    auto reservationIt = std::find_if(jsonParser.begin(), jsonParser.end(), findReservationById);

    if (reservationIt == jsonParser.end()) {
        throw ReservationNotFoundException("Reservation with ID \"" + reservationId + "\" not found");
    }

    std::cout << "Reservation ID: " << reservationIt->at("reservationId").get<std::string>() << std::endl
              << "Passenger ID: " << reservationIt->at("passengerId").get<std::string>() << std::endl
              << "Flight Number: " << reservationIt->at("flightNumber").get<std::string>() << std::endl
              << "Seat Number: " << reservationIt->at("seatNumber").get<std::string>() << std::endl
              << "Ticket Price: " << reservationIt->at("ticketPrice").get<double>() << std::endl
              << "Payment Method: " << reservationIt->at("paymentMethod").get<std::string>() << std::endl;
}

void ReservationRepository::displayReservationsForFlight(const std::string &flightId) {
    readFromDB();

    auto findReservationsByFlightId = [&flightId](const auto &reservation) {
        return reservation["flightNumber"] == flightId;
    };

    auto reservationIt = std::find_if(jsonParser.begin(), jsonParser.end(), findReservationsByFlightId);

    if (reservationIt == jsonParser.end()) {
        throw ReservationNotFoundException("No Reservations Found for Flight with ID \"" + flightId + "\"");
    }

    std::cout << "Reservations for Flight with ID \"" << flightId << "\":" << std::endl;
    for (const auto &reservation : jsonParser) {
        if (reservation["flightNumber"] == flightId) {
            std::cout << "Reservation ID: " << reservation["reservationId"].get<std::string>() << std::endl
                      << "Passenger ID: " << reservation["passengerId"].get<std::string>() << std::endl
                      << "Seat Number: " << reservation["seatNumber"].get<std::string>() << std::endl
                      << "Ticket Price: " << reservation["ticketPrice"].get<double>() << std::endl
                      << "Payment Method: " << reservation["paymentMethod"].get<std::string>() << std::endl;
        }
    }
}

void ReservationRepository::displayReservationsForPassenger(const std::string &passengerId) {
    readFromDB();

    auto findReservationsByPassengerId = [&passengerId](const auto &reservation) {
        return reservation["passengerId"] == passengerId;
    };

    auto reservationIt = std::find_if(jsonParser.begin(), jsonParser.end(), findReservationsByPassengerId);

    if (reservationIt == jsonParser.end()) {
        throw ReservationNotFoundException("No Reservations Found for Passenger with ID \"" + passengerId + "\"");
    }

    std::cout << "Reservations for Passenger with ID \"" << passengerId << "\":" << std::endl;
    for (const auto &reservation : jsonParser) {
        if (reservation["passengerId"] == passengerId) {
            std::cout << "Reservation ID: " << reservation["reservationId"].get<std::string>() << std::endl
                      << "Flight Number: " << reservation["flightNumber"].get<std::string>() << std::endl
                      << "Seat Number: " << reservation["seatNumber"].get<std::string>() << std::endl
                      << "Ticket Price: " << reservation["ticketPrice"].get<double>() << std::endl
                      << "Payment Method: " << reservation["paymentMethod"].get<std::string>() << std::endl
                      << "Status: " << reservation["status"].get<std::string>() << std::endl;
        }
        std::cout << std::endl;
    }
}

void ReservationRepository::readFromDB(){
    ifs.open(AppConfig::RESERVATION_DB_PATH);
    if (ifs.is_open()) {
        ifs >> jsonParser;
        ifs.close();
    }
}

void ReservationRepository::writeToDB(){
    ofs.open(AppConfig::RESERVATION_DB_PATH);
    if (ofs.is_open()) {
        ofs << jsonParser.dump(4);
        ofs.close();
    }
}
