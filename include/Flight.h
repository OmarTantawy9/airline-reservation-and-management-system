/**
 * @author Omar Tantawy
 * @file   Flight.h
 * @brief  Flight Model
 */

#ifndef FLIGHT_H
#define FLIGHT_H

#include <string>
#include <iostream>
#include <vector>

class Flight {
    std::string number;
    std::string origin;
    std::string destination;
    std::string departureDate;
    std::string arrivalDate;
    std::string aircraftType;
    int seatsNumber;
    int availableSeats;
    std::string status;
    double ticketPrice;

    std::vector<std::vector<bool>> seats;

public:
    Flight();

    ~Flight() noexcept; 
    
    Flight(const std::string &number, const std::string &origin, const std::string &destination, 
           const std::string &departureDate, const std::string &arrivalDate, 
           const std::string &aircraftType, int seatsNumber, const std::string &status, 
           const std::vector<std::vector<bool>> &seats);

    Flight(const std::string &number, const std::string &origin, const std::string &destination, 
           const std::string &departureDate, const std::string &arrivalDate, 
           const std::string &aircraftType, int seatsNumber, int availableSeats, 
           double ticketPrice, const std::string &status, const std::vector<std::vector<bool>> &seats);
    
    
    // Setters
    inline void setStatus(const std::string& status) {
        this->status = status;
    }

    inline void setAvailableSeats(int availableSeats) {
        this->availableSeats = availableSeats;
    }
    
    inline void setOrigin(const std::string &origin) {
        this->origin = origin;
    }

    inline void setDestination(const std::string &destination) {
        this->destination = destination;
    }

    inline void setDepartureDate(const std::string &departureDate) {
        this->departureDate = departureDate;
    }

    inline void setArrivalDate(const std::string &arrivalDate) {
        this->arrivalDate = arrivalDate;
    }

    inline void setAircraftType(const std::string &aircraftType) {
        this->aircraftType = aircraftType;
    }

    inline void setSeatsNumber(int seatsNumber) {
        this->seatsNumber = seatsNumber;
    }

    
    // Getters
    inline double getPrice() const {
        return ticketPrice;
    }

    inline std::string getOrigin() const {
        return origin;
    }

    inline std::string getDestination() const {
        return destination;
    }

    inline int getAvailableSeats() const {
        return availableSeats;
    }

    inline std::string getDepartureDate() const {
        return departureDate;
    }

    
    // Operations on seats;
    inline void decrementAvailableSeats() {
        --availableSeats;
    }

    inline void incrementAvailableSeats() {
        ++availableSeats;
    }

    inline bool isBookedSeat(int row, char col) const {
        return seats[row - 1][col - 'A'];
    }

    inline void bookSeat(int row, char col) {
        seats[row - 1][col - 'A'] = true;
    }

    inline void unbookSeat(int row, char col) {
        seats[row - 1][col - 'A'] = false;
    }

    

    friend std::ostream& operator<<(std::ostream& os, const Flight &flight);  
    friend std::istream& operator>>(std::istream& is, Flight &flight);

    friend class FlightRepository;
};

#endif // !FLIGHT_H