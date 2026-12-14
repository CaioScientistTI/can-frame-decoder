#pragma once
// Decodificador de frames CAN clássico (diagnóstico veicular simplificado).
// Formato de entrada textual: "0C8#1F402A..." (ID hex + '#' + payload hex).
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace can {

struct Frame {
    std::uint32_t id{};
    std::vector<std::uint8_t> data;  // 0..8 bytes (CAN clássico)
};

struct Decoded {
    std::string description;
    std::vector<std::pair<std::string, double>> signals;  // nome, valor
    std::vector<std::string> trouble_codes;               // DTCs, se houver
};

// Faz o parse de "ID#PAYLOAD" em hexadecimal; nullopt se inválido.
std::optional<Frame> parseFrame(const std::string& text);

class Decoder {
public:
    // Decodifica IDs conhecidos; nullopt para IDs desconhecidos/inválidos.
    std::optional<Decoded> decode(const Frame& frame) const;
};

}  // namespace can
