#include "gradient.hpp"
#include "shapes.hpp"
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

std::string line(const char* prompt) {
    std::cout << prompt << " > ";
    std::string s;
    if (!std::getline(std::cin,s)) throw std::runtime_error("Ввод завершён.");
    return s;
}
void checkInput(std::istringstream& input) {
    if (input.fail()) {
        throw std::invalid_argument("Проверьте количество и формат чисел.");
    }
    input >> std::ws;
    if (!input.eof()) {
        throw std::invalid_argument("После чисел остались лишние символы.");
    }
}
int number(const char* prompt, int low, int high) {
    int v;
    std::istringstream input(line(prompt));
    input >> v;
    checkInput(input);
    if (v<low || v>high) throw std::invalid_argument("Число вне допустимого диапазона.");
    return v;
}
double factor(const char* prompt, double high) {
    double v;
    std::istringstream input(line(prompt));
    input >> v;
    checkInput(input);
    if (!std::isfinite(v) || v<0 || v>high)
        throw std::invalid_argument("Недопустимый коэффициент.");
    return v;
}
Point point(const char* prompt) {
    Point p;
    std::istringstream input(line(prompt));
    input >> p.x >> p.y;
    checkInput(input);
    if (p.x < -100000 || p.x > 100000 || p.y < -100000 || p.y > 100000)
        throw std::invalid_argument("Координата должна быть от -100000 до 100000.");
    return p;
}
Color color(const char* prompt) {
    int r,g,b;
    std::istringstream input(line(prompt));
    input >> r >> g >> b;
    checkInput(input);
    if (r<0 || r>255 || g<0 || g>255 || b<0 || b>255)
        throw std::invalid_argument("Введите три канала RGB от 0 до 255.");
    return Color::rgb(r,g,b);
}
void rectangles(Canvas& c) {
    Rectangle r;
    r.center=point("Центр прямоугольника (x y)");
    r.width=number("Ширина прямоугольника",1,100000);
    r.height=number("Высота прямоугольника",1,100000);
    r.border=color("Цвет рамки RGB");
    r.thickness=number("Толщина рамки",1,100000);
    r.filled=number("Закрасить прямоугольник? 1 — да, 0 — нет",0,1);
    if (r.filled) r.fill=color("Цвет заливки RGB");
    NestedSquares s;
    s.center=point("Центр квадратов (x y)");
    s.side=number("Сторона первого квадрата",1,100000);
    s.count=number("Число квадратов",1,100000);
    s.step=number("Шаг уменьшения с каждой стороны",1,100000);
    s.start=color("Начальный цвет RGB");
    s.end=color("Конечный цвет RGB");
    r.draw(c);
    s.draw(c);
}
void segment(Canvas& c) {
    LineSegment l;
    l.first=point("Начало отрезка (x y)");
    l.last=point("Конец отрезка (x y)");
    l.smooth=number("1 — Ву, 2 — Брезенхем",1,2)==1;
    if (!l.smooth) l.thickness=number("Толщина линии",1,100000);
    l.color=color("Цвет линии RGB");
    l.draw(c);
}
void polygon(Canvas& c) {
    Polygon p;
    int n=number("Количество вершин",3,100000);
    for (int i=0; i<n; ++i) p.vertices.push_back(point("Вершина (x y)"));
    p.color=color("Цвет границы RGB");
    Point seed=point("Точка начала заливки (x y)");
    Color fill=color("Цвет заливки RGB");
    double tolerance=factor("Допуск RGB (0..442)",442);
    p.draw(c);
    FloodFill::apply(c.image,seed,fill,tolerance);
}
void gradient(Canvas& c) {
    int n=number("Количество опорных цветов",2,100000);
    std::vector<Color> stops;
    for (int i=0; i<n; ++i) stops.push_back(color("Опорный цвет RGB"));
    int dir=number("Направление: 1 — вправо, 2 — вниз, 3 — по диагонали, 4 — от центра",1,4);
    int mode=number("Фильтр: 0 — без фильтра, 1 — сепия, 2 — инверсия, 3 — контраст, 4 — серый",0,4);
    double k=mode==3 ? factor("Коэффициент контраста (0..100)",100) : 1;
    Gradient::draw(c.image,stops,dir);
    if (mode!=0) ImageFilter::apply(c.image,mode,k);
}
void generate(int menu) {
    int width, height;
    std::istringstream input(line("Размер холста (ширина высота)"));
    input >> width >> height;
    checkInput(input);
    Color bg{};
    if (menu!=4) bg=color("Фон RGB");
    Canvas canvas(width, height, bg);
    switch (menu) {
        case 1: rectangles(canvas); break;
        case 2: segment(canvas); break;
        case 3: polygon(canvas); break;
        case 4: gradient(canvas); break;
    }
    int format=number("Формат: 1 — PPM P3, 2 — PGM P2",1,2);
    std::string name=line("Имя файла с расширением");
    if (name.empty()) throw std::invalid_argument("Пустое имя файла.");
    std::ofstream out(std::filesystem::u8path(name),std::ios::binary);
    if (!out) throw std::runtime_error("Не удалось открыть файл для записи.");
    P3Exporter ppm;
    P2Exporter pgm;
    const IPNMExporter* writer = &ppm;
    if (format == 2) {
        writer = &pgm;
    }
    writer->write(canvas.image, out);
    out.close();
    if (!out) throw std::runtime_error("Не удалось завершить запись файла.");
    std::cout << "Сохранено: " << name << '\n';
}
int main() {
    while (std::cin) {
        try {
            std::cout << "\n1. Прямоугольник и квадраты\n2. Отрезок\n3. Заливка многоугольника\n"
                         "4. Градиент и фильтры (вариант 1)\n0. Выход\n";
            int menu=number("Пункт меню",0,4);
            if (menu==0) break;
            generate(menu);
        } catch (const std::exception& e) {
            std::cerr << "Ошибка: " << e.what() << '\n';
        }
    }
}
