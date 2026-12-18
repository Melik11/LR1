#include "image.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

static std::uint8_t byte(double v) {
    return static_cast<std::uint8_t>(std::lround(std::clamp(v, 0.0, 255.0)));
}
Color Color::rgb(double r, double g, double b, double a) {
    return {byte(r), byte(g), byte(b), byte(a)};
}
Color Color::operator+(Color c) const { return rgb(r+c.r, g+c.g, b+c.b, a); }
Color Color::operator*(double k) const { return rgb(r*k, g*k, b*k, a); }
int Color::gray() const { return byte(0.299*r + 0.587*g + 0.114*b); }
Color Color::lerp(Color c, double t) const {
    return rgb(r+(c.r-r)*t, g+(c.g-g)*t, b+(c.b-b)*t, a+(c.a-a)*t);
}
Color Color::blend(Color s, double coverage) const {
    double front = coverage * s.a / 255.0;
    double back = (1-front) * a / 255.0;
    double total = front + back;
    if (total == 0) return {0,0,0,0};
    return rgb((front*s.r + back*r)/total, (front*s.g + back*g)/total,
               (front*s.b + back*b)/total, 255*total);
}
Image::Image(int width, int height, Color bg) { resize(width, height, bg); }
void Image::resize(int width, int height, Color bg) {
    if (width < 1 || height < 1 || 1LL*width*height > 16777216)
        throw std::invalid_argument("Размер холста должен составлять от 1 до 16777216 пикселей.");
    std::vector<Color> next(static_cast<std::size_t>(width)*height, bg);
    pixels.swap(next);
    w = width;
    h = height;
}
void Image::clear(Color c) { std::fill(pixels.begin(), pixels.end(), c); }
bool Image::inside(int x, int y) const { return x>=0 && y>=0 && x<w && y<h; }
const Color& Image::at(int x, int y) const {
    if (!inside(x,y)) throw std::out_of_range("Точка находится за границей холста.");
    return pixels[static_cast<std::size_t>(y)*w+x];
}
Color& Image::at(int x, int y) {
    if (!inside(x,y)) throw std::out_of_range("Точка находится за границей холста.");
    return pixels[static_cast<std::size_t>(y)*w+x];
}
void Canvas::plot(int x, int y, double coverage) {
    if (image.inside(x,y)) {
        Color& pixel = image.at(x,y);
        pixel = pixel.blend(pen, coverage);
    }
}
static void exportImage(const Image& img, std::ostream& out, bool gray) {
    out << (gray ? "P2" : "P3") << '\n' << img.width() << ' ' << img.height() << "\n255\n";
    for (int y=0; y<img.height(); ++y) {
        for (int x=0; x<img.width(); ++x) {
            Color c = img.at(x,y);
            if (gray) out << c.gray();
            else out << int(c.r) << ' ' << int(c.g) << ' ' << int(c.b);
            // Пять RGB-троек занимают максимум 59 символов.
            out << ((x%5==4 || x+1==img.width()) ? '\n' : ' ');
        }
    }
    if (!out) throw std::runtime_error("Ошибка записи изображения.");
}
void P2Exporter::write(const Image& img, std::ostream& out) const { exportImage(img,out,true); }
void P3Exporter::write(const Image& img, std::ostream& out) const { exportImage(img,out,false); }
