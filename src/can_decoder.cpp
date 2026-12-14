#include "can_decoder.hpp"
#include <cctype>
#include <cstdio>

namespace can {
namespace {
bool isHex(const std::string& s) {
    if (s.empty()) return false;
    for (char ch : s) if (!std::isxdigit(static_cast<unsigned char>(ch))) return false;
    return true;
}
std::uint16_t u16be(const std::vector<std::uint8_t>& d, std::size_t i) {
    return static_cast<std::uint16_t>((d[i] << 8) | d[i + 1]);
}
}  // namespace

std::optional<Frame> parseFrame(const std::string& text) {
    const auto hash = text.find('#');
    if (hash == std::string::npos) return std::nullopt;
    const std::string idPart = text.substr(0, hash);
    const std::string payload = text.substr(hash + 1);
    if (!isHex(idPart) || idPart.size() > 8) return std::nullopt;
    if (payload.size() % 2 != 0 || payload.size() > 16) return std::nullopt;
    if (!payload.empty() && !isHex(payload)) return std::nullopt;

    Frame frame;
    frame.id = static_cast<std::uint32_t>(std::stoul(idPart, nullptr, 16));
    if (frame.id > 0x1FFFFFFF) return std::nullopt;  // ID estendido máx. (29 bits)
    for (std::size_t i = 0; i < payload.size(); i += 2)
        frame.data.push_back(static_cast<std::uint8_t>(
            std::stoul(payload.substr(i, 2), nullptr, 16)));
    return frame;
}

std::optional<Decoded> Decoder::decode(const Frame& frame) const {
    switch (frame.id) {
    case 0x0C8: {  // Motor: RPM, velocidade, temperatura do líquido
        if (frame.data.size() < 5) return std::nullopt;
        Decoded out{"Powertrain (motor)", {}, {}};
        out.signals.emplace_back("engine_rpm", u16be(frame.data, 0) * 0.25);
        out.signals.emplace_back("vehicle_speed_kmh", frame.data[2]);
        out.signals.emplace_back("coolant_temp_c", frame.data[3] - 40.0);
        out.signals.emplace_back("throttle_pct", frame.data[4] * 100.0 / 255.0);
        return out;
    }
    case 0x320: {  // Chassi: freio e ângulo do volante
        if (frame.data.size() < 3) return std::nullopt;
        Decoded out{"Chassi (freio/direção)", {}, {}};
        out.signals.emplace_back("brake_pressed", (frame.data[0] & 0x01) ? 1.0 : 0.0);
        const auto raw = static_cast<std::int16_t>(u16be(frame.data, 1));
        out.signals.emplace_back("steering_angle_deg", raw * 0.1);
        return out;
    }
    case 0x7E8: {  // Diagnóstico: pares de bytes -> DTCs (ex.: P0301)
        if (frame.data.size() < 2 || frame.data.size() % 2 != 0) return std::nullopt;
        Decoded out{"Diagnóstico (DTCs)", {}, {}};
        const char systems[] = {'P', 'C', 'B', 'U'};
        for (std::size_t i = 0; i < frame.data.size(); i += 2) {
            const std::uint16_t code = u16be(frame.data, i);
            if (code == 0) continue;  // padding
            char buf[6];
            std::snprintf(buf, sizeof(buf), "%c%01X%03X",
                          systems[(code >> 14) & 0x3], (code >> 12) & 0x3, code & 0xFFF);
            out.trouble_codes.emplace_back(buf);
        }
        return out;
    }
    default:
        return std::nullopt;
    }
}
}  // namespace can
