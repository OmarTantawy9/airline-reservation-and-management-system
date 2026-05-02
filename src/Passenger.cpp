/**
 * @author Omar Tantawy
 * @file   Passenger.cpp
 * @brief  Implementation of User with Passenger privileges.
 */

#include "../include/Passenger.h"
#include "../include/SequenceRepository.h"
#include <sstream>

Passenger::Passenger() 
    : flightRepo(FlightRepository::getInstance()), 
    reservationRepo(ReservationRepository::getInstance()),
    userRepo(UserRepository::getInstance()) {}

Passenger::Passenger(const std::string &name, 
                     const std::string &username, const std::string &password, const std::string &email)
    : User("P" + std::to_string(SequenceRepository::getNextPassengerId()), name, username, password, email),
      flightRepo(FlightRepository::getInstance()), 
      reservationRepo(ReservationRepository::getInstance()),
      userRepo(UserRepository::getInstance()) {}

Passenger::Passenger(const std::string &id, const std::string &name, const std::string &username, const std::string &password, const std::string &email)
    : User(id, name, username, password, email),
    flightRepo(FlightRepository::getInstance()), 
    reservationRepo(ReservationRepository::getInstance()),
    userRepo(UserRepository::getInstance()) {}

Passenger::~Passenger() noexcept = default;


void Passenger::searchFlights() {
    std::cin.sync();
    std::string origin, destination, date;
    std::string seatNumber, paymentMethod, paymentDetails;
    std::string flightNumber;

    std::cout << "--- Search Flights ---" << std::endl;

    std::cout << "Enter origin: " << std::flush;
    std::getline(std::cin, origin);
    std::cout << "Enter destination: " << std::flush;
    std::getline(std::cin, destination);
    std::cout << "Enter date (yyyy-mm-dd): " << std::flush;
    std::getline(std::cin, date);

    try {
        flightRepo->searchFlight(origin, destination, date);
    }
    catch(const FlightNotFoundException &e) {
        std::cerr << e.what() << std::endl;
        return;
    }

    std::cout << "Enter the Flight Number you wish to book (or '0' to cancel):  " << std::flush;
    std::getline(std::cin, flightNumber);

    if(flightNumber == "0") return;

    std::cout << "Enter Seat Number: " << std::flush;
    std::getline(std::cin, seatNumber);
    std::cout << "Enter Payment Method: " << std::flush;
    std::getline(std::cin, paymentMethod);
    std::cout << "Enter Payment Details: " << std::flush;
    std::getline(std::cin, paymentDetails);

    auto col = seatNumber.substr(seatNumber.size() - 1)[0];
    int row;

    try{
        row = std::stoi(seatNumber.substr(0, seatNumber.size() - 1));
    }
    catch(const std::invalid_argument &e) {
        std::cerr << "Invalid seat number. Please enter a valid seat number." << std::endl; // throws InvalidSeatNumberException
        return;
    }

    if(!(col >= 'A' && col <= 'F') || row < 1 || row > 20) {
        std::cerr << "Invalid seat number. Please enter a valid seat number." << std::endl; // throws InvalidSeatNumberException
        return;
    }


    try{
        
        auto flight = flightRepo->getFlightById(flightNumber); // throws FlightNotFoundException

        if(flight.getAvailableSeats() == 0) {
            std::cerr << "No available seats for flight " << flightNumber << std::endl; // throws FlightFullyBookedException    
            return;
        }
        if(flight.isBookedSeat(row, col)) {
            std::cerr << "Seat " << seatNumber << " is already booked." << std::endl; // throws SeatAlreadyBookedException
            return;
        }
        
        flight.bookSeat(row, col);
        flight.decrementAvailableSeats();
        flightRepo->updateFlight(flight);
        
        Reservation reservation(id, flightNumber, seatNumber, flight.getPrice(), paymentMethod, paymentDetails);
        reservationRepo->addReservation(reservation);

        std::cout << std::endl << "Flight Booked Successfully!" << std::endl;
        std::cout << "Reservation ID: " << reservation.getId() << std::endl;
        std::cout << "Passenger: " << name << std::endl;
        std::cout << "Flight: " << flightNumber << " from " << flight.getOrigin() << " to " << flight.getDestination() << std::endl;
        std::cout << "Seat Number: " << seatNumber << std::endl;
        std::cout << "Total Cost: $" << flight.getPrice() << std::endl;
        std::cout << "Payment Method: " << paymentMethod << std::endl;
    }
    catch(const FlightNotFoundException &e){
        std::cerr << e.what() << std::endl;
    }
    catch(const ReservationAlreadyExistsException &e){
        std::cerr << e.what() << std::endl;
    }

    

}

void Passenger::viewReservations() {
    std::cin.sync();

    std::cout << "--- Reservations ---" << std::endl;
    try {
        reservationRepo->displayReservationsForPassenger(id);
    }
    catch(const ReservationNotFoundException &e){
        std::cout << e.what() << std::endl;
    }
    
}

std::string decrementTime(const std::string& time, const std::string& decrement) {
    int hours, minutes, decHours, decMinutes;

    // Parse the input time
    sscanf(time.c_str(), "%d:%d", &hours, &minutes);
    sscanf(decrement.c_str(), "%d:%d", &decHours, &decMinutes);

    // Convert both times to total minutes
    int totalMinutes = hours * 60 + minutes;
    int decrementMinutes = decHours * 60 + decMinutes;

    // Perform the subtraction
    totalMinutes -= decrementMinutes;
    
    // Handle negative time (wrap around or set to zero)
    if (totalMinutes < 0) {
        totalMinutes = 0;  // You can change this behavior as needed
    }

    // Convert back to HH:MM format
    int newHours = totalMinutes / 60;
    int newMinutes = totalMinutes % 60;

    // Format output
    std::ostringstream result;
    result << std::setw(2) << std::setfill('0') << newHours << ":"
           << std::setw(2) << std::setfill('0') << newMinutes;

    return result.str();
}

void Passenger::checkIn() {
    
    std::cin.sync();

    std::string reservationId;

    std::cout << std::endl << "--- Check-In ---" << std::endl;
    std::cout << "Enter Reservation ID: " << std::flush;
    std::getline(std::cin, reservationId);

    try{
        auto reservation = reservationRepo->getReservationById(reservationId);
        
        if(reservation.getPassengerId() != id) {
            std::cout << "Passenger ID must match the one on the Reservation" << std::endl;
            return;
        }

        if(reservation.getStatus() == "Cancelled"){
            std::cout << "Reservation is Cancelled! You Cannot Check-In!" << std::endl;
            return;
        }

        auto flight = flightRepo->getFlightById(reservation.getFlightNumber());

        std::cout << std::endl << "Check-In Successful!" << std::endl;
        std::cout << "Boarding Pass: " << std::endl;
        std::cout << "-----------------------------" << std::endl;
        std::cout << "Reservation ID: " << reservationId << std::endl;
        std::cout << "Passenger: " << name << std::endl;
        std::cout << "Flight: " << reservation.getFlightNumber() << std::endl;
        std::cout << "Origin: " << flight.getOrigin() << std::endl;
        std::cout << "Destination: " << flight.getDestination() << std::endl;
        std::cout << "Departure: " << flight.getDepartureDate() << std::endl;
        std::cout << "Seat: " << reservation.getSeatNumber() << std::endl;
        auto date = flight.getDepartureDate();
        std::cout << "Boarding Time: " << decrementTime(date.substr(date.size() - 5), "01:30") << std::endl;
        std::cout << "-----------------------------" << std::endl;

    }
    catch(const ReservationNotFoundException &e){
        std::cout << e.what() << std::endl;
    }
    catch(const UserNotFoundException &e){
        std::cout << e.what() << std::endl;
    }
    catch(const FlightNotFoundException &e){
        std::cout << e.what() << std::endl;
        
    }

}


std::istream& operator>>(std::istream &is, Passenger &passenger) {
    
    is.sync();

    passenger.id = "P" + std::to_string(SequenceRepository::getNextPassengerId());

    std::cout << "Enter Name: ";
    std::getline(is, passenger.name);
    std::cout << "Enter Username: ";
    std::getline(is, passenger.username);
    std::cout << "Enter Password: ";
    std::getline(is, passenger.password);
    std::cout << "Enter Email: ";
    std::getline(is, passenger.email);
    return is;
}

