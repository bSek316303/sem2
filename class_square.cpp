#include "Wybor.h"

#ifdef GEOMETRIA

#include "geometria.h"

void Square::setXforce(int x, int whichVertex) {
	m_vertex[whichVertex - 1].Point::setX(x);
}
void Square::setYforce(int y, int whichVertex) {
	m_vertex[whichVertex - 1].Point::setY(y);
}

void Square::setX(int x, int whichVertex) {
	if (x < 0) x = std::abs(x);
	if (x > Square::width) x = Square::width / 2;
	if (whichVertex < 1 || whichVertex > 2) {
		std::cerr << "Podano nieprawidlowy numer wierzcholka!\n"; return;
	}
	m_vertex[whichVertex - 1].Point::setX(x);
}

void Square::setY(int y, int whichVertex) {
	if (y < 0) y = std::abs(y);
	if (y > Square::height) y = Square::height / 2;
	if (whichVertex < 1 || whichVertex > 2) {
		std::cerr << "Podano nieprawidlowy numer wierzcholka!\n"; return;
	}
	m_vertex[whichVertex - 1].Point::setY(y);
}

int Square::getX(int whichVertex) const {
	if (whichVertex < 1 || whichVertex > 2) {
		std::cerr << "Podano nieprawidlowy numer wierzcholka!\n";
	}
	return m_vertex[whichVertex - 1].Point::getX();
}


int Square::getY(int whichVertex) const {
	if (whichVertex < 1 || whichVertex > 2) {
		std::cerr << "Podano nieprawidlowy numer wierzcholka!\n";
	}
	return m_vertex[whichVertex - 1].Point::getY();
}

void Square::setVertex(int x, int y, int whichVertex) {
	if (x < 0) x = std::abs(x);
	if (y < 0) y = std::abs(y);
	if (whichVertex < 1 || whichVertex > 2) {
		std::cerr << "Podano nieprawidlowy numer wierzcholka!\n"; return;
	}
	m_vertex[whichVertex - 1].setXY(x,y);
}

Point Square::getVertex(int whichVertex) const {
	if (whichVertex < 1 || whichVertex > 2) {
		std::cerr << "Podano nieprawidlowy numer wierzcholka! Podaje pierwszy wierzcholek!\n"; return m_vertex[1];;
	}
	return m_vertex[whichVertex - 1];
}

bool Square::isOnScreen(void) const {
	for (int i = 0; i < 2; i++) {
		if (m_vertex[i].Point::getX() > Square::getWidth() || m_vertex[i].Point::getX() < 0) return false;
		if (m_vertex[i].Point::getY() > Square::getHeight() || m_vertex[i].Point::getY() < 0) return false;
	}
	return true;
}

void Square::rescaleFigure(void) {
	int max;
	int min;
	if (getVertex(1).getX() > getVertex(2).getY()) {
		max = getVertex(1).Point::getY();
		min = getVertex(2).Point::getY();
	}
	else {
		max = getVertex(2).Point::getY();
		min = getVertex(1).Point::getY();
	}

	int left;
	int right;
	if (getVertex(1).Point::getX() > getVertex(2).Point::getX()) {
		right = getVertex(1).Point::getX();
		left = getVertex(2).Point::getX();
	}
	else {
		right = getVertex(2).Point::getX();
		left = getVertex(1).Point::getX();
	}

	do {
		for (int i = 1; i <= 2; i++) {
			setVertex(getVertex(i).Point::getX() * 0.5, getVertex(i).Point::getY() * 0.5, i);
		}
		min *= 0.5;
		max *= 0.5;
		left *= 0.5;
		right *= 0.5;
	} while (max - min > getHeight() || right - left > getWidth());

	for (int i = 1; i <= 2; i++) {
		int x = getVertex(i).Point::getX();
		int y = getVertex(i).Point::getX();
		if (x < 0) {
			int rescaleX = std::abs(getVertex(i).Point::getX());
			Square::setAllVertex(&Square::getX, &Square::setXforce, rescaleX);
		}
		else if (x > getWidth()) {
			int rescaleX = (x - getWidth()) * -1;
			Square::setAllVertex(&Square::getX, &Square::setXforce, rescaleX);
		}
		if (y < 0) {
			int rescaleY = std::abs(getVertex(i).Point::getY());
			Square::setAllVertex(&Square::getY, &Square::setYforce, rescaleY);
		}
		else if (y > getHeight()) {
			int rescaleY = (y - getHeight()) * -1;
			Square::setAllVertex(&Square::getY, &Square::setYforce, rescaleY);
		}
	}
}

void Square::setAllVertex(int (Square::* getVal)(int whichVertex) const, void (Square::* setValForce)(int val, int whichVertex), int rescaleVal) {
	(this->*setValForce)((this->*getVal)(1) + rescaleVal, 1);
	(this->*setValForce)((this->*getVal)(2) + rescaleVal, 2);
}

double Square::getPerimeter(void) const { return (calculateLen(m_vertex[0], m_vertex[1]) / std::sqrt(2)) * 4; }
double Square::getArea(void) const { return calculateLen(m_vertex[0], m_vertex[1]) / std::sqrt(2) * calculateLen(m_vertex[0], m_vertex[1]) / std::sqrt(2); }

Square::Square(int x1 = 10, int y1 = 10, int x2 = 100, int y2 = 100) {
	setVertex(x1, y1, 1);
	setVertex(x2, y2, 2);

	if (x1 == x2 || y1 == y2 || !isOnScreen()) {
		setVertex(10, 10, 1);
		setVertex(100, 100, 2);
	}

	addToFigureArr(this);
}

Square::Square(Point p1, Point p2)
	: m_vertex{ p1, p2 }
{}

Square::~Square(void) {
	deleteFromFigureArr(this);
}

void Square::displayFigureInfo(void) const {
	std::cout << "wierzcholek 1: " << getX(1) << " , " << getY(1) << " wierzcholek 2: " << getX(2) << " , " << getY(2) << "\n";
}

void Square::displayFigure(int thickness) const {
	ALLEGRO_COLOR green = al_map_rgb(0, 255, 0);
	al_draw_rectangle(getX(1), getY(1), getX(2), getY(2), green, thickness);
	al_flip_display();
}

#endif