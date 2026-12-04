// deductive simulator checks: hand-derived small circuits + serial cross-check
// prints PASS or FAIL per check, exits nonzero on any failure
#include "dst/fault_simulator.hpp"

#include <functional>
#include <iostream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace
{
void expect_faults(const Circuit& circuit, const std::string& vector,
                   const FaultSet& expected)
{
    const FaultSet actual = detect_faults(circuit, vector, all_net_faults(circuit));
    if (actual != expected)
    {
        throw std::runtime_error("Wrong detected faults for vector " + vector);
    }
}

Circuit two_input(const std::string& kind)
{
    Circuit circuit;
    circuit.inputs = {1, 2};
    circuit.outputs = {3};
    circuit.gates = {{kind, {1, 2}, 3}};
    return circuit;
}

// hand-derived results for single gates and a reconvergent circuit
void check_gates()
{
    expect_faults(two_input("AND"), "11", {{1, 0}, {2, 0}, {3, 0}});
    expect_faults(two_input("AND"), "01", {{1, 1}, {3, 1}});
    expect_faults(two_input("AND"), "00", {{3, 1}});
    expect_faults(two_input("OR"), "11", {{3, 0}});
    expect_faults(two_input("OR"), "00", {{1, 1}, {2, 1}, {3, 1}});
    expect_faults(two_input("NAND"), "11", {{1, 0}, {2, 0}, {3, 1}});
    expect_faults(two_input("NOR"), "11", {{3, 1}});

    // gates listed before their drivers; an input fault reaches both OR inputs
    // and must cancel there
    Circuit reconvergent;
    reconvergent.inputs = {1};
    reconvergent.outputs = {4};
    reconvergent.gates = {{"OR", {2, 3}, 4}, {"INV", {1}, 3}, {"BUF", {1}, 2}};
    expect_faults(reconvergent, "0", {{3, 0}, {4, 0}});
    expect_faults(reconvergent, "1", {{2, 0}, {4, 0}});
}

// an AND gate has three nets, two faults each
void check_enumeration()
{
    const FaultSet faults = all_net_faults(two_input("AND"));
    if (faults.size() != 6) throw std::runtime_error("Expected 6 faults for 3 nets");
}

// tests/data/sample.faults: a heading row and three faults
void check_fault_file()
{
    const FaultSet faults = read_fault_list("tests/data/sample.faults");
    if (faults != FaultSet{{1, 0}, {3, 1}, {4, 0}})
    {
        throw std::runtime_error("Wrong faults read from tests/data/sample.faults");
    }
}

// real nets accepted, net 99 does not exist and must be rejected
void check_validation()
{
    const Circuit circuit = two_input("AND");
    validate_fault_list(circuit, {{1, 0}, {3, 1}});
    try
    {
        validate_fault_list(circuit, {{99, 0}});
    }
    catch (const std::exception&)
    {
        return;
    }
    throw std::runtime_error("Fault on missing net 99 was accepted");
}

// only requested faults are reported, even if others are detected
void check_selection()
{
    const FaultSet filtered = detect_faults(two_input("AND"), "11", {{1, 0}, {3, 0}});
    if (filtered != FaultSet{{1, 0}, {3, 0}}) throw std::runtime_error("Selection failed");
}

// "11" detects {1,0},{2,0},{3,0}; "00" detects {3,1}; union has all four
void check_vector_union()
{
    const Circuit circuit = two_input("AND");
    const FaultSet detected =
        detect_over_vectors(circuit, {"11", "00"}, all_net_faults(circuit));
    if (detected != FaultSet{{1, 0}, {2, 0}, {3, 0}, {3, 1}})
    {
        throw std::runtime_error("Wrong union over vectors 11 and 00");
    }
}

// output bit of one gate, kept apart from the library on purpose
// (the serial reference shares no code with the deductive one)
int serial_gate(const std::string& kind, int a, int b)
{
    if (kind == "INV") return !a;
    if (kind == "BUF") return a;
    if (kind == "AND") return a && b;
    if (kind == "OR") return a || b;
    if (kind == "NAND") return !(a && b);
    if (kind == "NOR") return !(a || b);
    throw std::runtime_error("Unsupported gate operation: " + kind);
}

// circuit outputs with one fault forced (nullptr = fault-free)
// sweeps gates until all have values, so no gate order is needed
std::string serial_outputs(const Circuit& circuit, const std::string& vector,
                           const Fault* fault)
{
    std::unordered_map<int, int> values;
    for (std::size_t i = 0; i < circuit.inputs.size(); ++i)
    {
        values[circuit.inputs[i]] = vector[i] - '0';
    }
    // a faulty PI is stuck before any gate reads it
    if (fault != nullptr && values.count(fault->net) != 0)
    {
        values[fault->net] = fault->stuck_at;
    }

    std::vector<bool> evaluated(circuit.gates.size(), false);
    std::size_t done = 0;
    while (done < circuit.gates.size())
    {
        bool progress = false;
        for (std::size_t i = 0; i < circuit.gates.size(); ++i)
        {
            const Gate& gate = circuit.gates[i];
            if (evaluated[i]) continue;

            // skip this gate until all its sources have values
            bool ready = true;
            for (int source : gate.sources)
            {
                if (values.count(source) == 0) ready = false;
            }
            if (!ready) continue;

            const int a = values.at(gate.sources[0]);
            const int b = gate.sources.size() > 1 ? values.at(gate.sources[1]) : 0;
            int out = serial_gate(gate.kind, a, b);
            // a faulty gate output ignores what the gate computed
            if (fault != nullptr && fault->net == gate.destination) out = fault->stuck_at;

            values[gate.destination] = out;
            evaluated[i] = true;
            ++done;
            progress = true;
        }
        if (!progress) throw std::runtime_error("Serial simulation stalled");
    }

    std::string result;
    for (int output : circuit.outputs)
    {
        result.push_back(static_cast<char>('0' + values.at(output)));
    }
    return result;
}

// detected = forcing the fault changes any output bit
FaultSet serial_detect(const Circuit& circuit, const std::string& vector)
{
    const std::string good = serial_outputs(circuit, vector, nullptr);
    FaultSet detected;
    for (const Fault& fault : all_net_faults(circuit))
    {
        if (serial_outputs(circuit, vector, &fault) != good) detected.insert(fault);
    }
    return detected;
}

// deductive and serial must match on eight reference vectors
// and all 128 s27 vectors (benchmark circuits are in circuits/)
void check_against_serial()
{
    const std::vector<std::pair<std::string, std::vector<std::string>>> cases = {
        {"circuits/s27.txt", {"1101101", "0101001"}},
        {"circuits/s298f_2.txt", {"10101011110010101", "11101110101110111"}},
        {"circuits/s344f_2.txt", {"101010101010111101111111", "111010111010101010001100"}},
        {"circuits/s349f_2.txt", {"101000000010101011111111", "111111101010101010001111"}},
    };
    for (const auto& [path, vectors] : cases)
    {
        const Circuit circuit = Circuit::read(path);
        for (const std::string& vector : vectors)
        {
            if (detect_faults(circuit, vector, all_net_faults(circuit)) !=
                serial_detect(circuit, vector))
            {
                throw std::runtime_error("Deductive and serial differ: " + path + " " + vector);
            }
        }
    }

    // s27 has 7 inputs, so checking every vector is cheap (128)
    const Circuit s27 = Circuit::read("circuits/s27.txt");
    for (int n = 0; n < 128; ++n)
    {
        std::string vector;
        for (int bit = 6; bit >= 0; --bit)
        {
            vector.push_back(static_cast<char>('0' + ((n >> bit) & 1)));
        }
        if (detect_faults(s27, vector, all_net_faults(s27)) != serial_detect(s27, vector))
        {
            throw std::runtime_error("Deductive and serial differ: s27 " + vector);
        }
    }
}

int run(const std::string& name, const std::function<void()>& check)
{
    try
    {
        check();
        std::cout << "PASS     " << name << '\n';
        return 0;
    }
    catch (const std::exception& error)
    {
        std::cout << "FAIL     " << name << " (" << error.what() << ")\n";
        return 1;
    }
}
} // namespace

int main()
{
    int failures = 0;
    failures += run("all-net fault enumeration", check_enumeration);
    failures += run("fault file parsing", check_fault_file);
    failures += run("fault list validation", check_validation);
    failures += run("gate rules and reconvergence", check_gates);
    failures += run("selected-fault filtering", check_selection);
    failures += run("union over vectors", check_vector_union);
    failures += run("serial cross-check on benchmarks", check_against_serial);
    return failures == 0 ? 0 : 1;
}
