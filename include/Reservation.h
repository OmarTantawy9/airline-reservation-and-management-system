/**
 * @author Omar Tantawy
 * @file   Reservation.h
 * @brief  Reservation Model 
 */

#ifndef RESERVATION_H
#define RESERVATION_H

#include <string>

class Reservation {

    std::string reservationId;
    std::string passengerId;
    std::string flightNumber;
    std::string seatNumber;
    double ticketPrice;
    std::string paymentMethod;
    std::string paymentDetails;
    std::string status;

public:
    Reservation();
    Reservation(const std::string &passengerId, 
                const std::string &flightNumber, 
                const std::string &seatNumber, 
                const double ticketPrice, 
                const std::string &paymentMethod,
                const std::string &paymentDetails,
                const std::string &status = "Confirmed"
            );

    Reservation(const std::string &reservationId,
                const std::string &passengerId, 
                const std::string &flightNumber, 
                const std::string &seatNumber, 
                const double ticketPrice, 
                const std::string &paymentMethod,
                const std::string &paymentDetails,
                const std::string &status);

    ~Reservation() noexcept;

    // Getters
    inline std::string getId() const {
        return reservationId;
    }

    inline std::string getPaymentMethod() const {
        return paymentMethod;
    }

    inline std::string getPaymentDetails() const {
        return paymentDetails;
    }

    inline double getPrice() const {
        return ticketPrice;
    }

    inline std::string getFlightNumber() {
        return flightNumber;
    }

    inline std::string getSeatNumber() {
        return seatNumber;
    }

    inline std::string getPassengerId() {
        return passengerId;
    }

    inline std::string getStatus() const {
        return status;
    }

    // Setters
    inline void setStatus(const std::string &status) {
        this->status = status;
    }


    inline void setSeatNumber(const std::string &seatNumber) {
        this->seatNumber = seatNumber;
    }

    friend std::ostream& operator<<(std::ostream &os, const Reservation &reservation);
    friend std::istream& operator>>(std::istream &is, Reservation &reservation);

    friend class ReservationRepository;
};

#endif //  RESERVATION_H