/**
 * @author Omar Tantawy
 * @file SequenceRepository.cpp
 * @brief Provides access to Sequence Database used for unique ID Generation
 */

#ifndef SEQUENCE_REPOSITORY_H
#define SEQUENCE_REPOSITORY_H

#include "json.hpp"

#include <fstream>

class SequenceRepository {

    static nlohmann::ordered_json jsonParser;
    static std::ifstream ifs;
    static std::ofstream ofs;

public:
    SequenceRepository() = delete;
    SequenceRepository(const SequenceRepository&) = delete;
    SequenceRepository& operator=(const SequenceRepository&) = delete;

    ~SequenceRepository() noexcept = default;

    // Sequence Generators for Unqiue Identifiers
    static uint64_t getNextAdminId();
    static uint64_t getNextAgentId();
    static uint64_t getNextPassengerId();
    static uint64_t getNextFlightId();
    static uint64_t getNextReservationId();
    static uint64_t getNextPilotId();
    static uint64_t getNextFlightAttendantId();

    private:
        static void readFromDB();
        static void writeToDB();
};


#endif // !SEQUENCE_REPOSITORY_H