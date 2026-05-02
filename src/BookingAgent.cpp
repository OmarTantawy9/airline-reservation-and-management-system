/**
 * @author Omar Tantawy
 * @file   BookingAgent.cpp
 * @brief  Implementation of User with Booking Agent privileges.
 */

#include "../include/BookingAgent.h"
#include "../include/SequenceRepository.h"

BookingAgent::BookingAgent() 
: flightRepo(FlightRepository::getInstance()), 
  reservationRepo(ReservationRepository::getInstance()),
  userRepo(UserRepository::getInstance()) {}

BookingAgent::BookingAgent(const std::string &name, const std::string &username, const std::string &password, const std::string &email)
    : User("BA" + std::to_string(SequenceRepository::getNextAgentId()), name, username, password, email), 
    flightRepo(FlightRepository::getInstance()),
    reservationRepo(ReservationRepository::getInstance()),
    userRepo(UserRepository::getInstance()) {}

BookingAgent::BookingAgent(const std::string &id, const std::string &name, const std::string &username, const std::string &password, const std::string &email)
: User(id, name, username, password, email), 
    flightRepo(FlightRepository::getInstance()),
    reservationRepo(ReservationRepository::getInstance()),
    userRepo(UserRepository::getInstance()) {}

BookingAgent::~BookingAgent() noexcept = default;


void BookingAgent::searchFlight() {
    
    std::cin.sync();
    std::string origin, destination, date;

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
    }


}

void BookingAgent::bookFlight() {

    std::cin.sync();
    std::string passengerId, flightNumber, seatNumber, paymentMethod, paymentDetails;

    std::cout << "--- Book a Flight ---" << std::endl;
    std::cout << "Enter Passenger ID: " << std::flush;
    std::getline(std::cin, passengerId);
    std::cout << "Enter Flight Number: " << std::flush;
    std::getline(std::cin, flightNumber);
    std::cout << "Enter Seat Number ([1-20][A-F] e.g. 12A): " << std::flush;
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
    
    try {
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

        auto passenger = userRepo->searchById(passengerId); // throws UserNotFoundException
        Reservation reservation(passengerId, flightNumber, seatNumber, flight.getPrice(), paymentMethod, paymentDetails);
        reservationRepo->addReservation(reservation);

        std::cout << std::endl << "Flight Booked Successfully!" << std::endl;
        std::cout << "Reservation ID: " << reservation.getId() << std::endl;
        std::cout << "Passenger: " << passenger->getName() << std::endl;
        std::cout << "Flight: " << flightNumber << " from " << flight.getOrigin() << " to " << flight.getDestination() << std::endl;
        std::cout << "Seat Number: " << seatNumber << std::endl;
        std::cout << "Total Cost: $" << flight.getPrice() << std::endl;
        std::cout << "Payment Method: " << paymentMethod << std::endl;
        
    }
    catch(const FlightNotFoundException &e) {
        std::cerr << e.what() << std::endl;
    }
    catch(const UserNotFoundException &e) {
        std::cerr << e.what() << std::endl;
    }
    catch(const ReservationAlreadyExistsException &e) {
        std::cerr << e.what() << std::endl;
    }

    
}

void BookingAgent::modifyReservation() {

    std::cin.sync();
    std::string reservationId;
    std::string seatNumber;

    std::cout << "--- Modify Reservation ---" << std::endl;
    std::cout << "Enter Reservation ID: " << std::flush;
    std::getline(std::cin, reservationId);
    std::cout << "Enter New Seat Number ([1-20][A-F] e.g. 12A): " << std::flush;
    std::getline(std::cin, seatNumber);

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

    try {
        auto reservation = reservationRepo->getReservationById(reservationId); // throws ReservationNotFoundException
        auto flight = flightRepo->getFlightById(reservation.getFlightNumber()); // throws FlightNotFoundException

        if(flight.isBookedSeat(row, col)) {
            std::cerr << "Seat " << seatNumber << " is already booked." << std::endl; // throws SeatAlreadyBookedException
            return;
        }
        
        auto oldSeatNumber = reservation.getSeatNumber();
        auto oldCol = oldSeatNumber.substr(oldSeatNumber.size() - 1)[0];
        auto oldRow = std::stoi(oldSeatNumber.substr(0, oldSeatNumber.size() - 1));
        flight.unbookSeat(oldRow, oldCol);

        flight.bookSeat(row, col);
        flightRepo->updateFlight(flight);

        reservation.setSeatNumber(seatNumber);
        reservationRepo->updateReservation(reservation);

        std::cout << "Reservation with ID " << reservationId << " has been successfully modified." << std::endl;
        std::cout << "New Seat Number: " << seatNumber << std::endl;
    }
    catch(const ReservationNotFoundException &e) {
        std::cerr << e.what() << std::endl;
    }
    catch(const FlightNotFoundException &e) {
        std::cerr << e.what() << std::endl;
    }
    
}

void BookingAgent::cancelReservation() {

    std::cin.sync();

    std::string reservationId;
    std::string confirmation;

    std::cout << "--- Cancel Reservation ---" << std::endl;
    std::cout << "Enter Reservation ID: " << std::flush;
    std::getline(std::cin, reservationId);

    std::cout << "Are you sure you want to cancel the reservation? (yes/no): " << std::flush;
    std::getline(std::cin, confirmation);

    if(confirmation != "yes") {
        std::cout << "Reservation with ID " << reservationId << " has not been cancelled." << std::endl;
        return;
    }


    try {
        auto reservation = reservationRepo->getReservationById(reservationId);
        reservation.setStatus("Cancelled");
        
        auto flight = flightRepo->getFlightById(reservation.getFlightNumber());
        auto seatNumber = reservation.getSeatNumber();
        auto col = seatNumber.substr(seatNumber.size() - 1)[0];
        auto row = std::stoi(seatNumber.substr(0, seatNumber.size() - 1));
        flight.unbookSeat(row, col);
        flight.incrementAvailableSeats();
        flightRepo->updateFlight(flight);

        std::cout << "Processing refund to " << reservation.getPaymentMethod() << ": " << reservation.getPaymentDetails() << std::endl;  
        reservationRepo->updateReservation(reservation);
        std::cout << "Reservation with ID " << reservationId << " has been successfully cancelled." << std::endl;
        std::cout << "Refund Amount: $" << reservation.getPrice()  << std::endl;
    }
    catch(const ReservationNotFoundException &e) {
        std::cerr << e.what() << std::endl;
    }
    catch(const FlightNotFoundException &e) {
        std::cerr << e.what() << std::endl;
    }

}

std::istream& operator>>(std::istream &is, BookingAgent &bookingAgent) {

    is.sync();

    bookingAgent.id = "BA" + std::to_string(SequenceRepository::getNextAgentId());

    std::cout << "Enter Name: ";
    std::getline(is, bookingAgent.name);
    std::cout << "Enter Username: ";
    std::getline(is, bookingAgent.username);
    std::cout << "Enter Password: ";
    std::getline(is, bookingAgent.password);
    std::cout << "Enter Email: ";
    std::getline(is, bookingAgent.email);

    return is;

}