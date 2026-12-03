#include <array>
#include <iomanip>
#include <iostream>
#include <thread>

int main() {
    constexpr int HILOS = 4;
    constexpr int TERMINOS = 10000000;
    std::array<double, HILOS> parciales{};
    std::array<std::thread, HILOS> hilos;

    for (int id = 0; id < HILOS; ++id) {
        hilos[id] = std::thread([&, id] {
            int inicio = id * TERMINOS / HILOS;
            int fin = (id + 1) * TERMINOS / HILOS;
            double suma = 0.0;

            // Serie de Leibniz: 1 - 1/3 + 1/5 - 1/7 + ...
            for (int k = inicio; k < fin; ++k) {
                double signo = (k % 2 == 0) ? 1.0 : -1.0;
                suma += signo / (2.0 * k + 1.0);
            }
            parciales[id] = suma;
        });
    }

    double total = 0.0;
    std::cout << std::setprecision(12);
    for (int id = 0; id < HILOS; ++id) {
        hilos[id].join();
        total += parciales[id];
        std::cout << "Hilo " << id + 1
                  << " | suma parcial = " << parciales[id] << '\n';
    }

    std::cout << "Terminos utilizados: " << TERMINOS << '\n';
    std::cout << "Pi aproximado: " << 4.0 * total << '\n';
}
