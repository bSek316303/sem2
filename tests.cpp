#include "Wybor.h"

#ifdef GEOMETRIA

#include "geometria.h"

constexpr double pi = 3.1415;
constexpr double epsilon = 1e-6;

// Trojkat

void testRescaleTriangle1() {
	std::cout << "Test rescale triangle 1: ";
	try {
		Triangle testTriangle(500, 1000, 1500, 700, 1900, 1000);
		std::cout << "\nPrzed Zmiana:\n";
		testTriangle.displayFigureInfo();
		Figure::setWidth(1000);
		std::cout << "\n\nPo zmianie:\n";
		testTriangle.displayFigureInfo();
		if (testTriangle.Triangle::isOnScreen()) std::cerr << "OK!\n";
		else std::cerr << "FAIL!\n";
		Figure::setWidth(1920);
		Figure::setHeight(1080);
	}
	catch (...) {
		std::cerr << "Interrupted!\n";
	}
}

void testRescaleTriangle2() {
	std::cout << "\n\n\nTest rescale triangle 2: ";
	try {
		Figure::setWidth(1920);
		Figure::setHeight(1080);

		Triangle testTriangle2(700, 1200, 1300, 800, 1700, 300);
		std::cout << "\nPrzed Zmiana:\n";
		testTriangle2.displayFigureInfo();
		Figure::setHeight(400);
		std::cout << "\n\nPo zmianie:\n";
		testTriangle2.displayFigureInfo();
		if (testTriangle2.Triangle::isOnScreen()) std::cerr << "OK!\n";
		else std::cerr << "FAIL!\n";
		Figure::setWidth(1920);
		Figure::setHeight(1080);
	}
	catch (...) {
		std::cerr << "Interrupted!\n";
	}
}

void testRescaleTriangle3() {
	std::cout << "\n\n\nTest rescale triangle 3: ";
	try {
		Figure::setWidth(1920);
		Figure::setHeight(1080);

		Triangle testTriangle3(500, 1000, 1500, 700, 1900, 1000);
		std::cout << "\nPrzed Zmiana:\n";
		testTriangle3.displayFigureInfo();
		Figure::setWidth(1000);
		Figure::setHeight(1000);
		std::cout << "\n\nPo zmianie:\n";
		testTriangle3.displayFigureInfo();
		if (testTriangle3.Triangle::isOnScreen()) std::cerr << "OK!\n";
		else std::cerr << "FAIL!\n";
		Figure::setWidth(1920);
		Figure::setHeight(1080);
	}
	catch (...) {
		std::cerr << "Interrupted!\n";
	}
}

// Kolo

void testRescaleCircle1() {
	std::cout << "Test rescale circle 1: ";
	try {
		Circle testCircle1(700, 400, 500);
		std::cout << "\nPrzed Zmiana:\n";
		testCircle1.displayFigureInfo();
		Figure::setWidth(1000);
		std::cout << "\n\nPo zmianie:\n";
		testCircle1.displayFigureInfo();
		if (testCircle1.isOnScreen()) std::cerr << "OK!\n";
		else std::cerr << "FAIL!\n";
		Figure::setWidth(1920);
		Figure::setHeight(1080);
	}
	catch (...) {
		std::cerr << "Interrupted!\n";
	}
}

void testRescaleCircle2() {
	std::cout << "\n\n\nTest rescale circle 2: ";
	try {
		Figure::setWidth(1920);
		Figure::setHeight(1080);

		Circle testCircle2(500, 500, 500);
		std::cout << "\nPrzed Zmiana:\n";
		testCircle2.displayFigureInfo();
		Figure::setHeight(800);
		std::cout << "\n\nPo zmianie:\n";
		testCircle2.displayFigureInfo();
		if (testCircle2.isOnScreen()) std::cerr << "OK!\n";
		else std::cerr << "FAIL!\n";
		Figure::setWidth(1920);
		Figure::setHeight(1080);
	}
	catch (...) {
		std::cerr << "Interrupted!\n";
	}
}

void testRescaleCircle3() {
	std::cout << "\n\n\nTest rescale circle 3: ";
	try {
		Figure::setWidth(1920);
		Figure::setHeight(1080);

		Circle testCircle3(800, 800, 200);
		std::cout << "\nPrzed Zmiana:\n";
		testCircle3.displayFigureInfo();
		Figure::setWidth(1000);
		Figure::setHeight(1000);
		std::cout << "\n\nPo zmianie:\n";
		testCircle3.displayFigureInfo();
		if (testCircle3.isOnScreen()) std::cerr << "OK!\n";
		else std::cerr << "FAIL!\n";
		Figure::setWidth(1920);
		Figure::setHeight(1080);
	}
	catch (...) {
		std::cerr << "Interrupted!\n";
	}
}

// Kwadrat 

void testRescaleSquare1() {
	std::cout << "Test rescale square 1: ";
	try {
		Square testSquare1(1400, 400, 1800, 800);
		std::cout << "\nPrzed Zmiana:\n";
		testSquare1.displayFigureInfo();
		Figure::setWidth(1000);
		std::cout << "\n\nPo zmianie:\n";
		testSquare1.displayFigureInfo();
		if (testSquare1.isOnScreen()) std::cerr << "OK!\n";
		else std::cerr << "FAIL!\n";
		Figure::setWidth(1920);
		Figure::setHeight(1080);
	}
	catch (...) {
		std::cerr << "Interrupted!\n";
	}
}

void testRescaleSquare2() {
	std::cout << "\n\n\nTest rescale square 2: ";
	try {
		Figure::setWidth(1920);
		Figure::setHeight(1080);

		Square testSquare2(1000, 600, 1400, 1000);
		std::cout << "\nPrzed Zmiana:\n";
		testSquare2.displayFigureInfo();
		Figure::setHeight(800);
		std::cout << "\n\nPo zmianie:\n";
		testSquare2.displayFigureInfo();
		if (testSquare2.isOnScreen()) std::cerr << "OK!\n";
		else std::cerr << "FAIL!\n";
		Figure::setWidth(1920);
		Figure::setHeight(1080);
	}
	catch (...) {
		std::cerr << "Interrupted!\n";
	}
}

void testRescaleSquare3() {
	std::cout << "\n\n\nTest rescale square 3: ";
	try {
		Figure::setWidth(1920);
		Figure::setHeight(1080);

		Square testSquare3(1000, 400, 1400, 800);
		std::cout << "\nPrzed Zmiana:\n";
		testSquare3.displayFigureInfo();
		Figure::setWidth(1000);
		Figure::setHeight(500);
		std::cout << "\n\nPo zmianie:\n";
		testSquare3.displayFigureInfo();
		if (testSquare3.isOnScreen()) std::cerr << "OK!\n";
		else std::cerr << "FAIL!\n";
		Figure::setWidth(1920);
		Figure::setHeight(1080);
	}
	catch (...) {
		std::cerr << "Interrupted!\n";
	}
}

void testAreaTriangle() {
	std::cout << "test triangle area: ";
	try {
		Triangle testTriangle4(2, 2, 4, 4, 6, 2);
		if (std::abs(testTriangle4.getArea() - 4 ) < epsilon) {
			std::cerr << "OK!\n";
		}
		else {
			std::cerr << "FAIL!\n";
		}
	}
	catch (...) {
		std::cerr << "Interrupted!\n";
	}
}

void testPerimeterTriangle() {
	std::cout << "test triangle perimeter: ";
	try {
		Triangle testTriangle5(2, 2, 4, 4, 6, 2);
		if (std::abs(testTriangle5.getPerimeter() - (4 * std::sqrt(2) + 4)) < epsilon) {
			std::cerr << "OK!\n";
		}
		else {
			std::cerr << "FAIL!\n";
		}
	}
	catch (...) {
		std::cerr << "Interrupted!\n";
	}
}

void testAreaSquare() {
	std::cout << "test square area: ";
	try {
		Square testSquare4(2, 2, 4, 4);
		if (testSquare4.getArea() == 4) {
			std::cerr << "OK!\n";
		}
		else {
			std::cerr << "FAIL!\n";
		}
	}
	catch (...) {
		std::cerr << "Interrupted!\n";
	}
}

void testPerimeterSquare() {
	std::cout << "test square perimeter: ";
	try {
		Square testSquare5(2, 2, 4, 4);
		std::cout << "wychodzi: " << testSquare5.getPerimeter() << "\n";
		if (testSquare5.getPerimeter() == 8) {
			std::cerr << "OK!\n";
		}
		else {
			std::cerr << "FAIL!\n";
		}
	}
	catch (...) {
		std::cerr << "Interrupted!\n";
	}
}

void testAreaCircle() {
	std::cout << "test circle area: ";
	try {
		Circle testCircle4(10, 10, 5);
		if (std::abs(testCircle4.getArea() - 25 * 3.1415) < 1e-6) {
			std::cerr << "OK!\n";
		}
		else {
			std::cerr << "FAIL!\n";
		}
	}
	catch (...) {
		std::cerr << "Interrupted!\n";
	}
}

void testPerimeterCircle() {
	std::cout << "test circle perimeter: ";
	try {
		Circle testCircle5(10, 10, 5);
		if (std::abs(testCircle5.getPerimeter() - (2* pi * 5)) < epsilon) {
			std::cerr << "OK!\n";
		}
		else {
			std::cerr << "FAIL!\n";
		}
	}
	catch (...) {
		std::cerr << "Interrupted!\n";
	}
}


#endif