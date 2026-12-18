#include "Shape.h"

void Shape::draw() const {
    for (const Point& p : points) {
        p.draw();
    }
}

void Shape::erase() const {
    for (const Point& p : points) {
        p.draw(' ');
    }
}

void Shape::move(Direction dir) {
    for (Point& p : points) {
        p.move(dir);
    }
}
