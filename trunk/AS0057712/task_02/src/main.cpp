#include "model.hpp"
#include <iomanip>
#include <iostream>

int main() {
    // Первые 15 шагов греем, потом выключаем нагрев.
    std::vector<double> inputs(30, 6.0);
    for (std::size_t i = 15; i < inputs.size(); ++i) {
        inputs[i] = 0.0;
    }
    const auto data = simulate(20.0, inputs);
    std::cout << "step,linear,nonlinear\n" << std::fixed << std::setprecision(6);
    for (std::size_t i = 0; i < data.size(); ++i) {
        std::cout << i << ',' << data[i].linearY << ',' << data[i].nonlinearY << '\n';
    }
}
