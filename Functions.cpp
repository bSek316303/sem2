#include "Wybor.h"

#ifdef GEOMETRIA

#include "geometria.h"

double calculateLen(Point v1, Point v2) {
	int x = v1.getX() - v2.getX();
	int y = v1.getY() - v2.getY();
	return std::sqrt(x * x + y * y);
}

#endif