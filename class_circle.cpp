#include "Wybor.h"

#ifdef GEOMETRIA

#include "geometria.h"

void Circle::setXforce(int x) {
	m_middleOfACircle.Point::setX(x);
}

void Circle::setYforce(int y) {
	m_middleOfACircle.Point::setY(y);
}

void Circle::setRadiusForce(double radius) {
	m_radius = radius;
}

int Circle::getX(void) const { return m_middleOfACircle.Point::getX(); }
int Circle::getY(void) const { return m_middleOfACircle.Point::getY(); }

void Circle::setRadius(double radius) {
	if (radius <= 0) {
		std::cerr << "Podano bledna wartosc!\n"; return;
	}

	if (getMiddleOfACircle().getY() + radius > Figure::getHeight() || getMiddleOfACircle().getY() - radius < 0) {
		std::cerr << "Podano bledna wartosc!\n"; return;
	}

	if (getMiddleOfACircle().getX() + radius > Figure::getWidth() || getMiddleOfACircle().getX() - radius < 0) {
		std::cerr << "Podano bledna wartosc!\n"; return;
	}

	m_radius = radius;
}

void Circle::setMiddleOfACircle(int x, int y) {
	if (x > Figure::getWidth()) x = Figure::getWidth() / 2;
	if (x < 0) x = 0;
	if (x > Figure::getHeight()) x = Figure::getHeight() / 2;
	if (x < 0) x = 0;
	m_middleOfACircle.setXY(x,y);
}

bool Circle::isOnScreen() const {
	double radius = getRadius();
	if (getMiddleOfACircle().Point::getX() + radius > Figure::getWidth() || getMiddleOfACircle().Point::getX() - radius < 0 
		|| getMiddleOfACircle().Point::getY() + radius > Figure::getHeight() || getMiddleOfACircle().Point::getY() - radius < 0) {
		return false;
	}
	return true;
}

void Circle::rescaleFigure(void) {
	while (2 * getRadius() > Figure::getWidth() || 2 * getRadius() > Figure::getHeight()) {
		setRadiusForce(getRadius() * 0.8);
		setRadiusForce(getRadius() * 0.8);
	}
	if (!isOnScreen()) {
		setXforce(Figure::getWidth() - getRadius());
		setYforce(Figure::getHeight() - getRadius());
	}
}

double Circle::getRadius(void) const { return m_radius; }
double Circle::getArea(void) const { return m_PI * m_radius * m_radius; }
double Circle::getPerimeter(void) const { return m_PI * 2 * m_radius; }
Point Circle::getMiddleOfACircle(void) const { return m_middleOfACircle; }
int Circle::getWidth(void) const { return width; }
int Circle::getHeight(void) const { return height; }

Circle::Circle(int x = Figure::getWidth() / 2, int y = Figure::getHeight() / 2, double radius = 10) {
	setMiddleOfACircle(x, y);
	setRadius(radius);
	if (!isOnScreen()) {
		setMiddleOfACircle(Figure::getWidth() / 2, Figure::getHeight() / 2);
		setRadius(100);
	}
	Figure::addToFigureArr(this);
}

Circle::Circle(Point p1, double radius)
	: m_middleOfACircle(p1)
{
	setRadius(radius);
}

Circle::~Circle() {
	Figure::deleteFromFigureArr(this);
}

void Circle::displayFigureInfo(void) const {
	std::cout << "x srodka: " << getX() << " y srodka: " << getY() << " promien: " << getRadius() << "\n";
}

void Circle::displayFigure(int thickness) const {
	ALLEGRO_COLOR red = al_map_rgb(255, 0, 0);
	al_draw_circle(getX(), getY(), getRadius(), red, thickness);
	al_flip_display();
}

#endif