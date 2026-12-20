#pragma once
#include <vector>

double linear(double y, double u, double a, double b);
double nonlinear(double y, double prevY, double u, double prevU,
                 double a, double b, double c, double d);

struct Sample { double linearY, nonlinearY; };
std::vector<Sample> simulate(double initial, const std::vector<double>& inputs);
