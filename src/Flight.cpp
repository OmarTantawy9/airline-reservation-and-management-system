/**
 * @author Omar Tantawy
 * @file   Flight.cpp
 * @brief  Flight Model
 */

#include "../include/Flight.h"
#include <limits>

Flight::Flight() : seats(20, std::vector<bool>(6, false)) {}


Flight::Flight(const std::string &number, const std::string &origin, const std::string &destination, 
    const std::string &departureDate, const std::string &arrivalDate, 
    const std::string &aircraftType, int seatsNumber, const std::string &status, 
    const std::vector<std::vector<bool>> &seats)
 : number(number), origin(origin), destination(destination), 
   departureDate(departureDate), arrivalDate(arrivalDate), 
   aircraftType(aircraftType), seatsNumber(seatsNumber),
   status(status), seats(seats) {}

Flight::Flight(const std::string &number, const std::string &origin, const std::string &destination, 
    const std::string &departureDate, const std::string &arrivalDate, 
    const std::string &aircraftType, int seatsNumber, int availableSeats, 
    double ticketPrice, const std::string &status, const std::vector<std::vector<bool>> &seats)
 : number(number), origin(origin), destination(destination), 
   departureDate(departureDate), arrivalDate(arrivalDate), 
   aircraftType(aircraftType), seatsNumber(seatsNumber), availableSeats(availableSeats),
   status(status), ticketPrice(ticketPrice), seats(seats) {}


Flight::~Flight() noexcept = default;

std::ostream& operator<<(std::ostream& os, const Flight &flight){
    
    os << "Flight: " << std::endl;
    os << "    Flight Number: " << flight.number << std::endl;
    os << "    Origin: " << flight.origin << std::endl;
    os << "    Destination: " << flight.destination << std::endl;
    os << "    Departure Date and Time (YYYY-MM-DD HH:MM): " << flight.departureDate << std::endl;
    os << "    Arrival Date and Time (YYYY-MM-DD HH:MM): " << flight.arrivalDate << std::endl;
    os << "    Aircraft Type: " << flight.aircraftType << std::endl;
    os << "    Total Seats: " << flight.seatsNumber << std::endl;
    os << "    Booked Seats: " << flight.availableSeats << std::endl;
    os << "    Status (Scheduled/Delayed/Canceled): " << flight.status << std::endl << std::endl;
    os << "    Ticket Price: $" << flight.ticketPrice << std::endl;
    
    return os;

}


std::istream& operator>>(std::istream &is, Flight &flight){

    std::string tempSeatNumber;
    std::string tempTicketPrice;

    is.sync();
    
    std::cout << "Enter Flight Number: " << std::flush;
    getline(is, flight.number);
    std::cout << "Enter Origin: " << std::flush;
    getline(is, flight.origin);
    std::cout << "Enter Destination: " << std::flush;
    getline(is, flight.destination);
    std::cout << "Enter Departure Date and Time (YYYY-MM-DD HH:MM): " << std::flush;
    getline(is, flight.departureDate);
    std::cout << "Enter Arrival Date and Time (YYYY-MM-DD HH:MM): " << std::flush;
    getline(is, flight.arrivalDate);
    std::cout << "Enter Aircraft Type: " << std::flush;
    getline(is, flight.aircraftType);
    std::cout << "Enter Total Seats: " << std::flush;
    getline(is, tempSeatNumber);
    flight.seatsNumber = std::atoi(tempSeatNumber.c_str());
    std::cout << "Enter Status (Scheduled/Delayed/Canceled): " << std::flush;
    getline(is, flight.status);
    std::cout << "Enter Ticket Price: " << std::flush;
    getline(is, tempTicketPrice);
    flight.ticketPrice = std::stod(tempTicketPrice);

    flight.availableSeats = flight.seatsNumber;

    std::cout << std::endl;
    
    return is;
}