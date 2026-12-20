#include "model.hpp"
#include <cmath>

double linear(double y, double u, double a, double b) {
    return a * y + b * u;
}

double nonlinear(double y, double prevY, double u, double prevU,
                 double a, double b, double c, double d) {
    return a * y - b * prevY * prevY + c * u + d * std::sin(prevU);
}

std::vector<Sample> simulate(double initial, const std::vector<double>& inputs) {
    std::vector<Sample> result{{initial, initial}};
    // До первого шага температура та же, нагрев выключен.
    double prevY = initial;
    double prevU = 0;
    for (double u : inputs) {
        const Sample current = result.back();
        const double nextLinear = linear(current.linearY, u, 0.9, 0.5);
        const double nextNonlinear = nonlinear(current.nonlinearY, prevY, u, prevU,
                                               0.9, 0.001, 0.5, 0.45);
        result.push_back({nextLinear, nextNonlinear});
        // Сохраняем значения для следующего шага.
        prevY = current.nonlinearY;
        prevU = u;
    }
    return result;
}
