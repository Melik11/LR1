#include "gradient.hpp"
#include <algorithm>
#include <cmath>
void Gradient::draw(Image& img, const std::vector<Color>& stops, int direction) {
    int lastX = img.width() - 1;
    int lastY = img.height() - 1;
    double radius = std::hypot(lastX, lastY) / 2;

    for (int y = 0; y <= lastY; ++y) {
        for (int x = 0; x <= lastX; ++x) {
            double t = 0;
            if (direction == 1 && lastX > 0) {
                t = double(x) / lastX;
            } else if (direction == 2 && lastY > 0) {
                t = double(y) / lastY;
            } else if (direction == 3 && lastX + lastY > 0) {
                t = double(x + y) / (lastX + lastY);
            } else if (direction == 4 && radius > 0) {
                double distance = std::hypot(x - lastX / 2.0, y - lastY / 2.0);
                t = distance / radius;
            }

            // Умножаем долю пути на число промежутков между цветами.
            double position = std::clamp(t, 0.0, 1.0) * (stops.size() - 1);
            std::size_t left = static_cast<std::size_t>(position);
            if (left == stops.size() - 1) {
                img.at(x, y) = stops.back();
            } else {
                double part = position - left;
                img.at(x, y) = stops[left].lerp(stops[left + 1], part);
            }
        }
    }
}

void ImageFilter::apply(Image& img, int mode, double k) {
    for (int y = 0; y < img.height(); ++y) {
        for (int x = 0; x < img.width(); ++x) {
            Color& pixel = img.at(x, y);
            int r = pixel.r, g = pixel.g, b = pixel.b;

            if (mode == 1) {
                double red = 0.393 * r + 0.769 * g + 0.189 * b;
                double green = 0.349 * r + 0.686 * g + 0.168 * b;
                double blue = 0.272 * r + 0.534 * g + 0.131 * b;
                pixel = Color::rgb(red, green, blue);
            } else if (mode == 2) {
                pixel = Color::rgb(255 - r, 255 - g, 255 - b);
            } else if (mode == 3) {
                pixel = Color::rgb(128 + k * (r - 128),
                                   128 + k * (g - 128),
                                   128 + k * (b - 128));
            } else if (mode == 4) {
                int gray = pixel.gray();
                pixel = Color::rgb(gray, gray, gray);
            }
        }
    }
}
