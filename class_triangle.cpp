#include "Wybor.h"

#ifdef GEOMETRIA

#include "geometria.h"

void Triangle::setXforce(int x, int whichVetrex) {
	m_vertex[whichVetrex - 1].setX(x);
}

void Triangle::setYforce(int y, int whichVetrex) {
	m_vertex[whichVetrex - 1].setY(y);
}

void Triangle::setVertex(int x, int y, int whichVertex) {
	setX(x, whichVertex);
	setY(y, whichVertex);
}

void Triangle::setX(int x, int whichVertex) {
	if (x < 0) x = std::abs(x);
	if (x > Triangle::width) x = Triangle::width / 2;
	if (whichVertex < 1 || whichVertex > 3) {
		std::cerr << "Podano nieprawidlowy numer wierzcholka!\n"; return;
	}
	m_vertex[whichVertex - 1].Point::setX(x);
}

void Triangle::setY(int y, int whichVertex) {
	if (y < 0) y = std::abs(y);
	if (y > Triangle::height) y = Triangle::height / 2;
	if (whichVertex < 1 || whichVertex > 3) {
		std::cerr << "Podano nieprawidlowy numer wierzcholka!\n"; return;
	}
	m_vertex[whichVertex - 1].Point::setY(y);
}
int Triangle::getX(int whichVertex) const {
	if (whichVertex > 3 || whichVertex < 1) whichVertex = 1;
	return m_vertex[whichVertex - 1].Point::getX();
}
int Triangle::getY(int whichVertex) const {
	if (whichVertex > 3 || whichVertex < 1) whichVertex = 1;
	return m_vertex[whichVertex - 1].Point::getX();
}

Point Triangle::getVertex(int whichVertex) const {
	if (whichVertex < 1 || whichVertex > 3) {
		std::cerr << "Podano nieprawidlowy numer wierzcholka! Podaje pierwszy wierzcholek!\n"; return m_vertex[1];;
	}
	return m_vertex[whichVertex - 1];
}

double Triangle::getSide(int whichSide) const {
	switch (whichSide) {
	case 0: return calculateLen(m_vertex[0], m_vertex[1]);
	case 1: return calculateLen(m_vertex[0], m_vertex[2]);
	case 2: return calculateLen(m_vertex[1], m_vertex[2]);
	default: return -1;
	}
}

double Triangle::getPerimeter(void) const { 
		return (m_sidesOfATriangle[0] + m_sidesOfATriangle[1] + m_sidesOfATriangle[2]); }

double Triangle::getArea(void) const {
	double halfPerimeter = getPerimeter() / 2;
	double area = std::sqrt(halfPerimeter * (halfPerimeter - m_sidesOfATriangle[0]) * (halfPerimeter - m_sidesOfATriangle[1]) * (halfPerimeter - m_sidesOfATriangle[2]));
	return area;
}

bool Triangle::isOnScreen(void) const {
	for (int i = 0; i < 3; i++) {
		if (m_vertex[i].Point::getX() > Triangle::width || m_vertex[i].Point::getX() < 0) return false;
		if (m_vertex[i].Point::getY() > Triangle::height || m_vertex[i].Point::getY() < 0) return false;
	}
	return true;
}



void Triangle::rescaleFigure(void) {
	int max = getVertex(1).Point::getX();
	int min = getVertex(1).Point::getY();
	int left = getVertex(1).Point::getX();
	int right = getVertex(1).Point::getX();

	for (int i = 2; i <= 3; i++) {
		int x = getVertex(i).Point::getX();
		int y = getVertex(i).Point::getY();

		if (y < min)
			min = y;
		else if (y > max)
			max = y;
		if (x < left)
			left = x;
		else if (x > right)
			right = x;
	}

	do {
		for (int i = 1; i <= 3; i++) {
			m_vertex[i - 1].Point::setX(getX(i - 1) * 0.8);
			m_vertex[i - 1].Point::setY(getY(i - 1) * 0.8);
		}
		min *= 0.8;
		max *= 0.8;
		left *= 0.8;
		right *= 0.8;
	} while (max - min > getHeight() || right - left > getWidth());
	if (!isOnScreen()) {
		std::cout << "Zmieniam polozenie trojkata!\n";
		Triangle::moveFigure();
	}
}

void Triangle::moveFigure(void) {
	for (int i = 1; i <= 3; i++) {
		int x = getVertex(i).Point::getX();
		int y = getVertex(i).Point::getY();
		if (x < 0) {
			int rescaleX = std::abs(getVertex(i).Point::getX());
			Triangle::setAllVertex(&Triangle::getX, &Triangle::setXforce, rescaleX);
		}
		else if (x > getWidth()) {
			int rescaleX = (x - getWidth()) * -1;
			Triangle::setAllVertex(&Triangle::getX, &Triangle::setXforce, rescaleX);
		}
		if (y < 0) {
			int rescaleY = std::abs(getVertex(i).Point::getY());
			Triangle::setAllVertex(&Triangle::getY, &Triangle::setYforce, rescaleY);
		}
		else if (y > getHeight()) {
			int rescaleY = (y - getHeight()) * -1;
			Triangle::setAllVertex(&Triangle::getY, &Triangle::setYforce, rescaleY);
		}
	}
}

void Triangle::setAllVertex(int (Triangle::* getVal)(int whichVertex) const, void (Triangle::* setValForce)(int val, int whichVertex), int rescaleVal) {
	(this->*setValForce)((this->*getVal)(1) + rescaleVal, 1);
	(this->*setValForce)((this->*getVal)(2) + rescaleVal, 2);
	(this->*setValForce)((this->*getVal)(3) + rescaleVal, 3);
}

bool Triangle::isEquilateral(void) const {
	if (m_sidesOfATriangle[0] == m_sidesOfATriangle[1] && m_sidesOfATriangle[0] == m_sidesOfATriangle[2] && m_sidesOfATriangle[1] == m_sidesOfATriangle[2]) return true;
	return false;
}

bool Triangle::isIsosceles(void) const {
	if (m_sidesOfATriangle[0] == m_sidesOfATriangle[1] || m_sidesOfATriangle[0] == m_sidesOfATriangle[2] || m_sidesOfATriangle[1] == m_sidesOfATriangle[2]) return true;
	return false;
}

bool Triangle::isSimple(void) const {
	int index = 0;
	for (int i = 0; i < 2; i++)
		if (m_sidesOfATriangle[i] < m_sidesOfATriangle[i + 1])	index = i + 1;
	switch (index) {
	case 0: return (m_sidesOfATriangle[0] * m_sidesOfATriangle[0] == m_sidesOfATriangle[1] * m_sidesOfATriangle[1] + m_sidesOfATriangle[2] * m_sidesOfATriangle[2]);
	case 1: return (m_sidesOfATriangle[1] * m_sidesOfATriangle[1] == m_sidesOfATriangle[0] * m_sidesOfATriangle[0] + m_sidesOfATriangle[2] * m_sidesOfATriangle[2]);
	case 2: return (m_sidesOfATriangle[2] * m_sidesOfATriangle[2] == m_sidesOfATriangle[1] * m_sidesOfATriangle[1] + m_sidesOfATriangle[0] * m_sidesOfATriangle[0]);
	default: return false;
	}
}

Triangle::Triangle(int x1 = 10, int y1 = 10, int x2 = 20, int y2 = 10, int x3 = 10, int y3 = 20) 
{
	setVertex(x1, y1, 1);
	setVertex(x2, y2, 2);
	setVertex(x3, y3, 3);
	if (!isOnScreen()) {
		setVertex(100, 100, 1);
		setVertex(200, 100, 2);
		setVertex(100, 200, 3);
	}
	m_sidesOfATriangle[0] = calculateLen(m_vertex[0], m_vertex[1]);
	m_sidesOfATriangle[1] = calculateLen(m_vertex[0], m_vertex[2]);
	m_sidesOfATriangle[2] = calculateLen(m_vertex[1], m_vertex[2]);
	Figure::addToFigureArr(this);
}

Triangle::Triangle(Point p1, Point p2, Point p3)
	: m_vertex{p1, p2, p3}
{}

Triangle::~Triangle(void) {
	Figure::deleteFromFigureArr(this);
}

void Triangle::displayFigureInfo(void) const {
	std::cout << "wierzcholek 1: " << getX(1) << " || " << getY(1) <<
		"\nwierzcholek 2: " << getX(2) << " || " << getY(2) <<
		"\nwierzcholek 3: " << getX(3) << " || " << getY(3) << "\n";
}

void Triangle::displayFigure(int thickness) const {
	ALLEGRO_COLOR blue = al_map_rgb(0, 0, 255);
	al_draw_line(getX(1), getY(1), getX(2), getY(2), blue, thickness);
	al_draw_line(getX(2), getY(2), getX(3), getY(3), blue, thickness);
	al_draw_line(getX(3), getY(3), getX(1), getY(1), blue, thickness);
	al_flip_display();
}

#endif