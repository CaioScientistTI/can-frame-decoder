#include <iostream>
#include "can_decoder.hpp"

int main(int argc, char* argv[]) {
    const std::vector<std::string> samples = {
        "0C8#1F402A5A80",  // motor
        "320#0100F0",      // chassi
        "7E8#03010000",    // DTC P0301
    };
    const std::vector<std::string> inputs =
        argc > 1 ? std::vector<std::string>(argv + 1, argv + argc) : samples;

    const can::Decoder decoder;
    for (const auto& text : inputs) {
        const auto frame = can::parseFrame(text);
        if (!frame) { std::cout << text << " -> frame inválido\n"; continue; }
        const auto decoded = decoder.decode(*frame);
        if (!decoded) { std::cout << text << " -> ID desconhecido\n"; continue; }
        std::cout << text << " -> " << decoded->description << "\n";
        for (const auto& [name, value] : decoded->signals)
            std::cout << "    " << name << " = " << value << "\n";
        for (const auto& dtc : decoded->trouble_codes)
            std::cout << "    DTC " << dtc << "\n";
    }
    return 0;
}
