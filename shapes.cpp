#include "shapes.hpp"
#include <algorithm>
#include <cmath>
#include <stack>

void Rectangle::draw(Canvas& c) const {
    int left=center.x-width/2, top=center.y-height/2;
    for (int y=std::max(0,top); y<std::min(c.image.height(),top+height); ++y) {
        for (int x=std::max(0,left); x<std::min(c.image.width(),left+width); ++x) {
            int edge=std::min({x-left, left+width-1-x, y-top, top+height-1-y});
            if (edge<thickness || filled) {
                c.setPen(edge<thickness ? border : fill);
                c.plot(x,y);
            }
        }
    }
}
void NestedSquares::draw(Canvas& c) const {
    Rectangle square;
    square.center=center;
    square.filled=true;
    for (int i=0, size=side; i<count && size>0; ++i, size-=2*step) {
        square.width=square.height=size;
        square.fill=square.border=start.lerp(end, count==1 ? 0.0 : double(i)/(count-1));
        square.draw(c);
    }
}
void LineSegment::draw(Canvas& c) const {
    c.setPen(color);
    Point a=first, b=last;
    bool steep=std::abs(b.y-a.y)>std::abs(b.x-a.x);
    if (steep) { std::swap(a.x,a.y); std::swap(b.x,b.y); }
    if (a.x>b.x) std::swap(a,b);
    auto plot=[&](int x,int y,double weight) {
        if (steep) c.plot(y,x,weight);
        else c.plot(x,y,weight);
    };
    int dx=b.x-a.x, dy=b.y-a.y;
    if (dx==0) {
        int size=smooth ? 1 : thickness;
        Rectangle dot;
        dot.center=first;
        dot.width=dot.height=size;
        dot.border=dot.fill=color;
        dot.filled=true;
        dot.draw(c);
        return;
    }
    int major=steep ? c.image.height() : c.image.width();
    int minor=steep ? c.image.width() : c.image.height();
    if (smooth) {
        for (int x=std::max(0,a.x); x<=std::min(major-1,b.x); ++x) {
            double y=a.y+double(x-a.x)*dy/dx;
            int base=static_cast<int>(std::floor(y));
            double f=y-base;
            double endWeight=(x==a.x || x==b.x) ? 0.5 : 1.0;
            plot(x,base,(1-f)*endWeight);
            plot(x,base+1,f*endWeight);
        }
        return;
    }
    int y=a.y, error=dx/2, sign=dy<0 ? -1 : 1;
    double length=std::hypot(dx,dy);
    // Расстояние между соседними строками по нормали равно dx / length.
    double half=0.5*thickness*length/dx;
    for (int x=a.x; x<=b.x; ++x) {
        if (x>=0 && x<major) {
            if (thickness==1) plot(x,y,1);
            else {
                double offset=double(x-a.x)*dy/dx-(y-a.y);
                int low=y+static_cast<int>(std::ceil(offset-half));
                int high=y+static_cast<int>(std::ceil(offset+half))-1;
                for (int row=std::max(0,low); row<=std::min(minor-1,high); ++row)
                    plot(x,row,1);
            }
        }
        error-=std::abs(dy);
        if (error<0) { y+=sign; error+=dx; }
    }
}
void Polygon::draw(Canvas& c) const {
    LineSegment edge;
    edge.color=color;
    for (std::size_t i=0; i<vertices.size(); ++i) {
        edge.first=vertices[i];
        edge.last=vertices[(i+1)%vertices.size()];
        edge.draw(c);
    }
}
void FloodFill::apply(Image& img, Point seed, Color replacement, double tolerance) {
    Color target=img.at(seed.x,seed.y);
    std::stack<Point> pending;
    std::vector<bool> visited(static_cast<std::size_t>(img.width())*img.height());
    auto add=[&](Point p) {
        if (!img.inside(p.x,p.y)) return;
        auto index=static_cast<std::size_t>(p.y)*img.width()+p.x;
        if (visited[index]) return;
        visited[index]=true;
        Color col=img.at(p.x,p.y);
        int r=col.r-target.r, g=col.g-target.g, b=col.b-target.b;
        if (r*r+g*g+b*b<=tolerance*tolerance) {
            pending.push(p);
            img.at(p.x,p.y)=replacement;
        }
    };
    add(seed);
    while (!pending.empty()) {
        Point p=pending.top();
        pending.pop();
        add({p.x-1,p.y}); add({p.x+1,p.y});
        add({p.x,p.y-1}); add({p.x,p.y+1});
    }
}
