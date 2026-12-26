#include <nanobind/nanobind.h>

#include <system_error>

#include "core/file.hpp"

namespace nb = nanobind;
// using namespace bytegrid;
using NoGil = nb::call_guard<nb::gil_scoped_release>;

int add(int a, int b) {
    return a + b;
}

NB_MODULE(_core, m) {
    nb::class_<File>(m, "File");
}