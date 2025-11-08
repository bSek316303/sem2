#include "Wybor.h"

#ifdef GEOMETRIA

#include "geometria.h"


void Point::setXY(int x, int y)
{
	m_x = x;
	m_y = y;
}
void Point::setX(int x) { m_x = x; }
void Point::setY(int y) { m_y = y; }

int Point::getX() const { return m_x; }
int Point::getY() const { return m_y; }

Point::Point() {
	m_x = 0;
	m_y = 0;
}

Point::Point(int x, int y)
	:m_x(x), m_y(y)
{}

#endif