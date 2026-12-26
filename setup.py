from setuptools import setup
from pybind11.setup_helpers import Pybind11Extension

setup(ext_modules=[
    Pybind11Extension("bytegrid", ["bytegrid.cpp"], cxx_std=20),
])