#include "Wybor.h"

#ifdef GEOMETRIA

#include "geometria.h"

int Figure::width = 1920;
int Figure::height = 1080;

Figure* Figure::figureArr[arrSize] = { nullptr };
int Figure::numOfFigures = 0;

int Figure::findArrNum(Figure* figure) const {
	for (int i = 0; i < Figure::numOfFigures; i++)
		if (Figure::figureArr[i] == figure) return i;
	return -1;
}

void Figure::addToFigureArr(Figure* figure) const {
	Figure::numOfFigures++;
	if (Figure::numOfFigures == arrSize) throw Figure::numOfFigures; // Dopytaæ jaki wyj¹tek wyrzuciæ.
	Figure::figureArr[Figure::numOfFigures - 1] = figure;
}

void Figure::deleteFromFigureArr(Figure* figure) const {
	int indeks = findArrNum(figure);
	if (indeks != - 1) {
		Figure::numOfFigures--;
		figureArr[indeks] = figureArr[Figure::numOfFigures];
	}
	Figure::figureArr[Figure::numOfFigures] = nullptr;
}

void Figure::setWidth(int newWidth = 1920) {
	if (newWidth <= 0) newWidth = 1920;

	if (Figure::width > newWidth) {
		Figure::width = newWidth;

		Figure::resizeFigures();
	}
	else Figure::width = newWidth;
}

void Figure::setHeight(int newHeight = 1080) {
	if (newHeight <= 0) newHeight = 1080;

	if (Figure::height > newHeight) {
		Figure::height = newHeight;

		Figure::resizeFigures();
	}
	else Figure::height = newHeight;
}

int Figure::getHeight(void) { return Figure::height; }
int Figure::getWidth(void) { return Figure::width; }

bool Figure::isOnScreen() const { return false; }
double Figure::getArea() const { return -1.0; }
double Figure::getPerimeter() const { return -1.0; }

void Figure::displayFigureInfo() const { return; }
void Figure::displayFigure(int thickness) const { return; }

void Figure::resizeFigures() {
	for (int i = 0; i < Figure::numOfFigures; i++) {
		if (!figureArr[i]->isOnScreen()) {
			figureArr[i]->rescaleFigure();
		}
	}
}
void Figure::rescaleFigure() { return; }

#endif