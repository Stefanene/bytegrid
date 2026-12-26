#include <nanobind/nanobind.h>

#include <system_error>

namespace nb = nanobind;
// using namespace bytegrid;
using NoGil = nb::call_guard<nb::gil_scoped_release>;

int add(int a, int b) {
    return a + b;
}

NB_MODULE(_core, m) {
    m.doc() = "example module build";
    m.def("add", &add, "add two integers nig");
}