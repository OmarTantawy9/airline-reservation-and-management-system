/**
 * @author Omar Tantawy
 * @file   Reservation.cpp
 * @brief  Reservation Model 
 */

#include "../include/Reservation.h"
#include "../include/SequenceRepository.h"

#include <iostream>

Reservation::Reservation() : reservationId("R" + std::to_string(SequenceRepository::getNextReservationId())) {}

Reservation::Reservation(const std::string &passengerId, 
                const std::string &flightNumber, 
                const std::string &seatNumber, 
                const double ticketPrice, 
                const std::string &paymentMethod,
                const std::string &paymentDetails,
                const std::string &status)
    : reservationId("R" + std::to_string(SequenceRepository::getNextReservationId())), 
        passengerId(passengerId), 
        flightNumber(flightNumber), 
        seatNumber(seatNumber), 
        ticketPrice(ticketPrice), 
        paymentMethod(paymentMethod),
        paymentDetails(paymentDetails),
        status(status) {}

Reservation::Reservation(const std::string &reservationId,
                    const std::string &passengerId, 
                    const std::string &flightNumber, 
                    const std::string &seatNumber, 
                    const double ticketPrice, 
                    const std::string &paymentMethod,
                    const std::string &paymentDetails,
                    const std::string &status)
        : reservationId(reservationId), 
            passengerId(passengerId), 
            flightNumber(flightNumber), 
            seatNumber(seatNumber), 
            ticketPrice(ticketPrice), 
            paymentMethod(paymentMethod),
            paymentDetails(paymentDetails),
            status(status) {}

Reservation::~Reservation() noexcept = default;

std::ostream& operator<<(std::ostream &os, const Reservation &reservation) {
    os << "Reservation:" << std::endl;
    os << "    Reservation ID: " << reservation.reservationId << std::endl;
    os << "    Passenger ID: " << reservation.passengerId << std::endl;
    os << "    Flight Number: " << reservation.flightNumber << std::endl;
    os << "    Seat Number: " << reservation.seatNumber << std::endl;
    os << "    Ticket Price: " << reservation.ticketPrice << std::endl;
    os << "    Payment Method: " << reservation.paymentMethod << std::endl;
    os << "    Payment Details: " << reservation.paymentDetails << std::endl;
    return os;
}

std::istream& operator>>(std::istream &is, Reservation &reservation) {

    is.sync();

    std::string price;

    std::cout << "Enter Passenger ID: ";
    std::getline(is, reservation.passengerId);
    std::cout << "Enter Flight Number: ";
    std::getline(is, reservation.flightNumber);
    std::cout << "Enter Seat Number: ";
    std::getline(is, reservation.seatNumber);
    std::cout << "Enter Ticket Price: ";
    std::getline(is, price);
    reservation.ticketPrice = std::stod(price);
    std::cout << "Enter Payment Method: ";
    std::getline(is, reservation.paymentMethod);
    std::cout << "Enter Payment Details: ";
    std::getline(is, reservation.paymentDetails);

    return is;
}