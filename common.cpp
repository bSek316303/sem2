#include "Wybor.h"

#ifdef GEOMETRIA

#include "geometria.h"



int main() {
	/*
	testRescaleTriangle1();
    testRescaleTriangle2();
	testRescaleTriangle3();

	testRescaleCircle1();
	testRescaleCircle2();
	testRescaleCircle3();

	testRescaleSquare1();
	testRescaleSquare2();
	testRescaleSquare3();
	*/

	testAreaTriangle();
	testAreaSquare();
	testAreaCircle();

	testPerimeterTriangle();
	testPerimeterSquare();
	testPerimeterCircle();

	al_init();
	al_init_primitives_addon();

	ALLEGRO_DISPLAY* display = al_create_display(1280, 960);

	Circle circle1(500, 500, 300);
	Square square1(100, 400, 400, 100);
	Triangle triangle1(300, 400, 800, 700, 200, 100);
	circle1.displayFigure();
	square1.displayFigure();
	triangle1.displayFigure();
	system("pause");
	al_destroy_display(display);
}

#endif