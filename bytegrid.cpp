#include <pybind11/pybind11.h>
#include <pybind11/stl.h>  // list <-> std::vector
#include <concepts>
#include <span>
#include <stdexcept>
#include <vector>

template <typename T>
concept Number = std::integral<T> || std::floating_point<T>;

template <Number T>
T add(T a, T b) { return a + b; }

double mean(std::span<const double> v) {
    if (v.empty()) throw std::invalid_argument("empty list");
    double sum = 0;
    for (double x : v) sum += x;
    return sum / v.size();
}

PYBIND11_MODULE(bytegrid, m) {
    m.def("add", &add<int>, "Add two numbers");
    m.def("add", &add<double>);
    m.def("mean", [](const std::vector<double>& v) { return mean(v); },
          "Mean of a list of numbers");
}