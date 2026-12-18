#pragma once
#include <cstdint>
#include <ostream>
#include <vector>

struct Color {
    std::uint8_t r = 0, g = 0, b = 0, a = 255;
    static Color rgb(double r, double g, double b, double a = 255);
    int gray() const;
    Color lerp(Color other, double t) const;
    Color blend(Color source, double coverage) const;
    Color operator+(Color other) const;
    Color operator*(double k) const;
};

class Image {
    int w = 0, h = 0;
    std::vector<Color> pixels;
public:
    Image(int width, int height, Color background);
    int width() const { return w; }
    int height() const { return h; }
    bool inside(int x, int y) const;
    Color& at(int x, int y);
    const Color& at(int x, int y) const;
    void resize(int width, int height, Color background);
    void clear(Color color);
    Color* data() { return pixels.data(); }
    const Color* data() const { return pixels.data(); }
};

class Canvas {
    Color pen;
public:
    Image image;
    Canvas(int w, int h, Color bg) : image(w, h, bg) {}
    void setPen(Color c) { pen = c; }
    void plot(int x, int y, double coverage = 1);
};

class IPNMExporter {
public:
    virtual ~IPNMExporter() = default;
    virtual void write(const Image& image, std::ostream& out) const = 0;
};
class P2Exporter : public IPNMExporter {
public:
    void write(const Image&, std::ostream&) const override;
};
class P3Exporter : public IPNMExporter {
public:
    void write(const Image&, std::ostream&) const override;
};
