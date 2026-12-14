#include <cstdlib>
#include <cmath>
#include <iostream>
#include "can_decoder.hpp"

static bool near(double a, double b) { return std::fabs(a - b) < 1e-9; }

// CHECK próprio: CHECK() some em build Release (NDEBUG), teste não pode sumir.
#define CHECK(cond) do { if (!(cond)) { \
    std::cerr << "FALHOU linha " << __LINE__ << ": " #cond "\n"; std::abort(); } } while (0)

int main() {
    const can::Decoder decoder;

    // Parse válido e inválidos.
    CHECK(can::parseFrame("0C8#1F402A5A80").has_value());
    CHECK(!can::parseFrame("sem-hash").has_value());
    CHECK(!can::parseFrame("0C8#XYZ").has_value());
    CHECK(!can::parseFrame("0C8#123").has_value());        // payload ímpar
    CHECK(!can::parseFrame("0C8#001122334455667788").has_value());  // > 8 bytes

    // Motor: 0x1F40 * 0.25 = 2000 rpm; 0x2A = 42 km/h; 0x5A - 40 = 50 °C.
    const auto engine = decoder.decode(*can::parseFrame("0C8#1F402A5A80"));
    CHECK(engine && engine->signals.size() == 4);
    CHECK(near(engine->signals[0].second, 2000.0));
    CHECK(near(engine->signals[1].second, 42.0));
    CHECK(near(engine->signals[2].second, 50.0));

    // Chassi: freio pressionado e volante a 24,0 graus.
    const auto chassis = decoder.decode(*can::parseFrame("320#0100F0"));
    CHECK(chassis && near(chassis->signals[0].second, 1.0));
    CHECK(near(chassis->signals[1].second, 24.0));

    // Diagnóstico: 0x0301 -> P0301; padding 0x0000 é ignorado.
    const auto diag = decoder.decode(*can::parseFrame("7E8#03010000"));
    CHECK(diag && diag->trouble_codes.size() == 1);
    CHECK(diag->trouble_codes[0] == "P0301");

    // ID desconhecido e payload curto demais.
    CHECK(!decoder.decode(*can::parseFrame("123#00")).has_value());
    CHECK(!decoder.decode(*can::parseFrame("0C8#1F40")).has_value());

    std::cout << "Todos os testes passaram.\n";
    return 0;
}
