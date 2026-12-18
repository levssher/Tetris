#include "Shape.h"

void Shape::draw() const {
    for (const Point& p : points_vec) {
        p.draw(symbol);
    }
}

void Shape::erase() const {
    for (const Point& p : points_vec) {
        p.draw(' ');
    }
}

void Shape::move(Direction dir) {
    for (Point& p : points_vec) {
        p.move(dir);
    }
}
