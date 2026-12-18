#pragma once
#include "image.hpp"
struct Point { int x, y; };
class IShape {
public:
    virtual ~IShape() = default;
    virtual void draw(Canvas& canvas) const = 0;
};
class Rectangle : public IShape {
public:
    Point center{};
    int width=1, height=1, thickness=1;
    Color border, fill;
    bool filled=false;
    void draw(Canvas&) const override;
};
class NestedSquares : public IShape {
public:
    Point center{};
    int side=1, count=1, step=1;
    Color start, end;
    void draw(Canvas&) const override;
};
class LineSegment : public IShape {
public:
    Point first{}, last{};
    int thickness=1;
    Color color;
    bool smooth=false;
    void draw(Canvas&) const override;
};
class Polygon : public IShape {
public:
    std::vector<Point> vertices;
    Color color;
    void draw(Canvas&) const override;
};
class FloodFill {
public:
    static void apply(Image&, Point seed, Color replacement, double tolerance);
};
