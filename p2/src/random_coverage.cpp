// part (b): seeded random vectors, cumulative fault coverage after each one
// coverage is out of all_net_faults() (undetectable faults not removed)
#include "fault_simulator.hpp"

#include <exception>
#include <fstream>
#include <iostream>
#include <random>
#include <stdexcept>
#include <string>

namespace
{
void usage(std::ostream& stream)
{
    stream << "Usage: random_coverage CIRCUIT_FILE MAX_VECTORS SEED OUTPUT_CSV\n";
}

// print the first vector count above a threshold (or not reached)
void report_threshold(int threshold, int first_count, int max_vectors)
{
    std::cout << "  > " << threshold << "%: ";
    if (first_count > 0)
    {
        std::cout << first_count << " vectors\n";
    }
    else
    {
        std::cout << "not reached within " << max_vectors << " vectors\n";
    }
}
} // namespace

int main(int argc, char* argv[])
{
    if (argc != 5)
    {
        usage(std::cerr);
        return 2;
    }
    try
    {
        const Circuit circuit = Circuit::read(argv[1]);
        const int max_vectors = std::stoi(argv[2]);
        const unsigned seed = std::stoul(argv[3]);
        const std::string csv_path = argv[4];
        if (max_vectors <= 0) throw std::invalid_argument("MAX_VECTORS must be positive");

        // fixed seed so every run is reproducible
        std::mt19937 rng(seed);
        std::uniform_int_distribution<int> bit(0, 1);

        const FaultSet universe = all_net_faults(circuit);
        // cumulative over all vectors so far
        FaultSet detected;
        // 0 until each threshold is passed
        int first_75 = 0;
        int first_90 = 0;

        // one CSV row per applied vector
        std::ofstream csv(csv_path);
        if (!csv) throw std::runtime_error("Cannot write output file: " + csv_path);
        csv << "vectors,detected,total,coverage_percent\n";

        for (int count = 1; count <= max_vectors; ++count)
        {
            // one random bit per primary input
            std::string vector;
            for (std::size_t i = 0; i < circuit.inputs.size(); ++i)
            {
                vector.push_back('0' + bit(rng));
            }

            const FaultSet current = detect_faults(circuit, vector, universe);
            detected.insert(current.begin(), current.end());

            const double coverage = 100.0 * detected.size() / universe.size();
            csv << count << ',' << detected.size() << ',' << universe.size()
                << ',' << coverage << '\n';

            // brief says "more than" 75% and 90%, so compare strictly
            if (first_75 == 0 && coverage > 75.0) first_75 = count;
            if (first_90 == 0 && coverage > 90.0) first_90 = count;
        }

        std::cout << argv[1] << " (seed " << seed << ", " << max_vectors << " vectors):\n";
        report_threshold(75, first_75, max_vectors);
        report_threshold(90, first_90, max_vectors);
    }
    catch (const std::exception& error)
    {
        std::cerr << "error: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
