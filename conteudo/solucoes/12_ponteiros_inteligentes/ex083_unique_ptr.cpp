// Exercício 83: Ponteiro que se limpa
//
// Lembrar de cada delete é difícil. Um std::unique_ptr é dono do objeto e o
// apaga sozinho quando some. Em C++ moderno, você quase nunca escreve new e
// delete. No lugar deles:
//   auto p = std::make_unique<Tipo>(argumentos);
//
// Use make_unique para criar o sensor.

#include <memory>

#include "teste.hpp"

class Sensor {
public:
    Sensor(int t) : temperatura(t) {}

    int temperatura;
};

int main() {
    std::unique_ptr<Sensor> sensor = std::make_unique<Sensor>(25);

    teste::igual("temperatura", sensor->temperatura, 25);
}
