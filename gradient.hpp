#pragma once
#include "image.hpp"
class Gradient {
public:
    static void draw(Image&, const std::vector<Color>& stops, int direction);
};
class ImageFilter {
public:
    static void apply(Image&, int mode, double contrast);
};
