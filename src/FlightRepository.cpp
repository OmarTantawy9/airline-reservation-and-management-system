/**
 * @author Omar Tantawy
 * @file   FlightRepository.cpp
 * @brief  Provides access to Flight Database
 */

#include "../include/FlightRepository.h"
#include "../include/AppConfig.h"

std::shared_ptr<FlightRepository> FlightRepository::instance{nullptr};

FlightRepository::FlightRepository() = default;

FlightRepository::~FlightRepository() noexcept {
    if(ifs.is_open()){
        ifs.close();
    }
    if(ofs.is_open()){
        ofs.close();
    }
}

std::shared_ptr<FlightRepository> FlightRepository::getInstance(){
    if(!instance){
        instance.reset(new FlightRepository());
    }
    return instance;
}

void FlightRepository::addFlight(const Flight& flight) {

    readFromDB();

    if(existsByFlightId(flight.number)){
        throw FlightAlreadyExistsException("Flight with flight number \"" + flight.number +  "\" already exists");
    }

    jsonParser.push_back(
        nlohmann::ordered_json {
            {"flightNumber", flight.number},
            {"origin", flight.origin},
            {"destination", flight.destination},
            {"departureDate", flight.departureDate},
            {"arrivalDate", flight.arrivalDate},
            {"aircraftType", flight.aircraftType},
            {"seatsNumber", flight.seatsNumber},
            {"availableSeats", flight.availableSeats},
            {"price", flight.ticketPrice},
            {"status", flight.status},
            {"seats", flight.seats}
        }
    );

    writeToDB();
}


void FlightRepository::removeFlight(const std::string& flightNumber) {

    readFromDB();

    auto removeByFlightNumber = [&flightNumber](const nlohmann::ordered_json& flight) {
        return flight["flightNumber"] == flightNumber;
    };

    auto userIt = std::remove_if(jsonParser.begin(), jsonParser.end(), removeByFlightNumber);

    if(userIt == jsonParser.end()){
        throw FlightNotFoundException("Flight with flight number \"" + flightNumber +  "\" not found");
    }

    jsonParser.erase(userIt, jsonParser.end());

    writeToDB();
}

void FlightRepository::updateFlight(const Flight& flight) {

    readFromDB();

    auto updateByFlightNumber = [&flight](nlohmann::ordered_json& flightJson) {
        return flightJson["flightNumber"] == flight.number;
    };

    auto userIt = std::find_if(jsonParser.begin(), jsonParser.end(), updateByFlightNumber);

    if(userIt == jsonParser.end()){
        throw FlightNotFoundException("Flight with flight number \"" + flight.number +  "\" not found");
    }

    userIt->update(
        nlohmann::ordered_json {
            {"flightNumber", flight.number},
            {"origin", flight.origin},
            {"destination", flight.destination},
            {"departureDate", flight.departureDate},
            {"arrivalDate", flight.arrivalDate},
            {"seatsNumber", flight.seatsNumber},
            {"availableSeats", flight.availableSeats},
            {"status", flight.status},
            {"seats", flight.seats}
        }
    );

    writeToDB();

}

Flight FlightRepository::getFlightById(const std::string& flightNumber){

    readFromDB();

    auto findByFlightNumber = [&flightNumber](const nlohmann::ordered_json& flight) {
        return flight["flightNumber"] == flightNumber;
    };

    auto flightIt = std::find_if(jsonParser.begin(), jsonParser.end(), findByFlightNumber);

    if(flightIt == jsonParser.end()){
        throw FlightNotFoundException("Flight with flight number \"" + flightNumber +  "\" not found");
    }

    return Flight{
        flightIt->at("flightNumber").get<std::string>(),
        flightIt->at("origin").get<std::string>(),
        flightIt->at("destination").get<std::string>(),
        flightIt->at("departureDate").get<std::string>(),
        flightIt->at("arrivalDate").get<std::string>(),
        flightIt->at("aircraftType").get<std::string>(),
        flightIt->at("seatsNumber").get<int>(),
        flightIt->at("availableSeats").get<int>(),
        flightIt->at("price").get<double>(),
        flightIt->at("status").get<std::string>(),
        flightIt->at("seats").get<std::vector<std::vector<bool>>>()
    };

}

bool FlightRepository::existsByFlightId(const std::string& flightNumber){

    readFromDB();

    auto findByFlightNumber = [&flightNumber](const nlohmann::ordered_json& flight) {
        return flight["flightNumber"] == flightNumber;
    };

    auto flightIt = std::find_if(jsonParser.begin(), jsonParser.end(), findByFlightNumber);

    if(flightIt == jsonParser.end()){
        return false;
    }

    return true;
}


void FlightRepository::displayAllFlights() {

    readFromDB();

    if(jsonParser.empty()){
        std::cout << "No flights found." << std::endl;
        return;
    }

    for (const auto& flight : jsonParser) {
        std::cout << "Flight Number: " << flight["flightNumber"].get<std::string>() << std::endl;
        std::cout << "Origin: " << flight["origin"].get<std::string>() << std::endl;
        std::cout << "Destination: " << flight["destination"].get<std::string>() << std::endl;
        std::cout << "Departure Date: " << flight["departureDate"].get<std::string>() << std::endl;
        std::cout << "Arrival Date: " << flight["arrivalDate"].get<std::string>() << std::endl;
        std::cout << "Seats Number: " << flight["seatsNumber"].get<int>() << std::endl;
        std::cout << "Status: " << flight["status"].get<std::string>() << std::endl;
        std::cout << std::endl;
        std::cout << "-------------------------------------------------------" << std::endl; 

    }

}

void FlightRepository::searchFlight(const std::string &origin, const std::string &destination, const std::string &date) {
    readFromDB();

    auto removeByOriginDestinationDate = [&origin, &destination, &date](const nlohmann::ordered_json& flight) {
        return !(flight["origin"] == origin && flight["destination"] == destination && flight["departureDate"].get<std::string>().find(date) != std::string::npos);
    };
    
    auto flightIt = std::remove_if(jsonParser.begin(), jsonParser.end(), removeByOriginDestinationDate);

    jsonParser.erase(flightIt, jsonParser.end());

    if(jsonParser.empty()){
        throw FlightNotFoundException("No flights found with given criteria.");
    }

    std::cout << std::endl << "Available Flights: " << std::endl;
    for (const auto& flight : jsonParser) {
        std::cout << "Flight Number: " << flight["flightNumber"].get<std::string>() << std::endl;
        std::cout << "Departure: " << flight["departureDate"].get<std::string>() << std::endl;
        std::cout << "Arrival: " << flight["arrivalDate"].get<std::string>() << std::endl;
        std::cout << "Aircraft: " << flight["aircraftType"].get<std::string>() << std::endl;
        std::cout << "Available Seats: " << flight["availableSeats"] << std::endl;
        std::cout << "Price: $" << flight["price"] << std::endl;
        std::cout << std::endl;
    }

}

void FlightRepository::generateOperationalReport(const std::string &date) {
    readFromDB();

    auto removeByDate = [&date](const nlohmann::ordered_json& flight) {
        return flight["departureDate"].get<std::string>().find(date) == std::string::npos;
    };
    
    auto flightIt = std::remove_if(jsonParser.begin(), jsonParser.end(), removeByDate);

    jsonParser.erase(flightIt, jsonParser.end());

    if(jsonParser.empty()){
        throw FlightNotFoundException("No flights found with given criteria.");
    }

    auto totalFlights = jsonParser.size();
    auto flightsScheduled = std::count_if(jsonParser.begin(), jsonParser.end(), [](const nlohmann::ordered_json& flight) {
        return flight["status"] == "Scheduled";
    });
    auto flightsDelayed = std::count_if(jsonParser.begin(), jsonParser.end(), [](const nlohmann::ordered_json& flight) {
        return flight["status"] == "Delayed";
    });
    auto flightsCanceled = std::count_if(jsonParser.begin(), jsonParser.end(), [](const nlohmann::ordered_json& flight) {
        return flight["status"] == "Canceled";
    });

    auto totalReservations = std::accumulate(jsonParser.begin(), jsonParser.end(), 0, [](int total, const nlohmann::ordered_json& flight) {
        return total + flight["seatsNumber"].get<int>() - flight["availableSeats"].get<int>();
    });

    auto totalRevenue = std::accumulate(jsonParser.begin(), jsonParser.end(), 0, [](double total, const nlohmann::ordered_json& flight) {
        if(flight["status"] != "Canceled"){
            total += (flight["seatsNumber"].get<int>() - flight["availableSeats"].get<int>()) * flight["price"].get<double>();
        }
        return total;
    });

    std::cout << "Report Summary:" << std::endl;
    std::cout << "- Total Flights Scheduled: " << totalFlights << std::endl;
    std::cout << "- Flights Completed: " << flightsScheduled << std::endl;
    std::cout << "- Flights Delayed: " << flightsDelayed<< std::endl;
    std::cout << "- Flights Canceled: " << flightsCanceled << std::endl;
    std::cout << "- Total Reservations Made: " << totalReservations << std::endl;
    std::cout << "- Total Revenue: $" << totalRevenue << std::endl;

}
    

void FlightRepository::readFromDB() {
    ifs.open(AppConfig::FLIGHT_DB_PATH);
    if(ifs.is_open()){
        ifs >> jsonParser;
        ifs.close();
    }
}

void FlightRepository::writeToDB() {
    ofs.open(AppConfig::FLIGHT_DB_PATH, std::ios::trunc);
    if(ofs.is_open()){
        ofs << jsonParser.dump(4);
        ofs.close();
    }
}