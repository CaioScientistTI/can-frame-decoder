# Decodificador de Frames CAN / Diagnóstico Veicular (C++17)

> **Disclaimer:** projeto independente de estudo, criado para portfólio. Não é afiliado, patrocinado ou endossado pela Bosch.

## Problema
Veículos trocam dados entre ECUs pelo barramento CAN. Ferramentas de
diagnóstico precisam validar frames e traduzir bytes crus em sinais
físicos (RPM, velocidade, temperatura) e códigos de falha (DTCs).

## O que demonstra
- C++17 moderno: `std::optional`, structured bindings, RAII, namespaces
- Parse e validação de frames `ID#PAYLOAD` (hex, DLC ≤ 8, ID ≤ 29 bits)
- Decodificação de sinais com fatores de escala e offsets
- Decodificação de DTCs no padrão letra + dígitos (ex.: `P0301`)
- Build com CMake e testes registrados no CTest

## Como rodar
```bash
cmake -S . -B build && cmake --build build
./build/can_demo                        # frames de exemplo
./build/can_demo "0C8#1F402A5A80" "7E8#03010000"
```

## Como testar
```bash
ctest --test-dir build --output-on-failure
```

## Próximos passos
- Ler um arquivo de log (formato candump) e gerar estatísticas por ID
- Suporte a CAN FD (payloads maiores) e a arquivos DBC simplificados
- Interface SocketCAN no Linux para capturar frames reais

## Resultado verificável
Frames de exemplo decodificados: `0C8#1F402A5A80` → 2000 rpm,
42 km/h, 50 °C; `7E8#03010000` → DTC **P0301** (falha de ignição
no cilindro 1). Suíte registrada no CTest: **100% passando**.

## O que aprendi
- Validar DLC e faixa de ID antes de decodificar evita ler lixo como
  se fosse sinal — em diagnóstico, dado inválido precisa ser recusado,
  não interpretado.
- `std::optional` expressa "frame inválido" sem exceção nem valor mágico.
