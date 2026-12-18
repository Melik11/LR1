CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Werror -pedantic -O2

raster.exe: main.cpp image.cpp shapes.cpp gradient.cpp image.hpp shapes.hpp gradient.hpp
	$(CXX) $(CXXFLAGS) main.cpp image.cpp shapes.cpp gradient.cpp -o raster.exe
