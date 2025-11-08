#include "Wybor.h"

#ifdef GEOMETRIA

#pragma once
#include <iostream>
#include<allegro5/allegro.h>
#include<allegro5/allegro_font.h>
#include<cstdio>
#include<allegro5/allegro_primitives.h>

constexpr int arrSize = 100;

class Point
{
	int m_x = 0.0, m_y = 0.0;
public:
	void setXY(int x, int y);
	void setX(int x);
	void setY(int y);

	int getX() const;
	int getY() const;

	Point();

	Point(int x, int y);
};

double calculateLen(Point v1, Point v2);


class Figure {
protected:
	static int width;
	static int height;
	static int numOfFigures;
	static Figure* figureArr[arrSize];
	int findArrNum(Figure* figure) const;
	void addToFigureArr(Figure* figure) const;
	void deleteFromFigureArr(Figure* figure) const;
public:
	static void setWidth(int newWidth);
	static void setHeight(int newHeight);
	static int getHeight(void);
	static int getWidth(void);

	virtual bool isOnScreen() const;
	virtual double getArea() const;
	virtual double getPerimeter() const;

	static void resizeFigures();
	virtual void rescaleFigure();

	virtual void displayFigureInfo() const;
	virtual void displayFigure(int thickness = 2) const;
};

class Triangle : public Figure
{
private:
	Point m_vertex[3];
	double m_sidesOfATriangle[3];

	void setXforce(int x, int whichVertex);
	void setYforce(int y, int whichVertex);

	using Figure::findArrNum;
	using Figure::addToFigureArr;
public:
	void setVertex(int x, int y, int whichVertex);
	void setX(int x, int whichVertex);
	void setY(int y, int whichVertex);
	int getX(int whichVertex) const;
	int getY(int whichVertex) const;
	Point getVertex(int whichVertex) const;
	double getSide(int whichSide) const;
	double getPerimeter(void) const override;
	double getArea(void) const override;

	bool isOnScreen(void) const override;
	void setAllVertex(int (Triangle::* getVal)(int whichVertex) const, void (Triangle::* setValForce)(int val, int whichVertex), int rescaleVal);
	void rescaleFigure(void) override;
	void moveFigure(void);

	bool isEquilateral(void) const;
	bool isIsosceles(void) const;
	bool isSimple(void) const;
	void displayFigureInfo(void) const override;
	void displayFigure(int thickness = 2) const override;
	Triangle(int x1, int y1, int x2, int y2, int x3, int y3);
	Triangle(Point p1, Point p2, Point p3);
	~Triangle();
};

class Square : public Figure
{
private:
	Point m_vertex[2];

	void setXforce(int x, int whichVertex);
	void setYforce(int y, int whichVertex);

	using Figure::findArrNum;
	using Figure::addToFigureArr;
public:
	void setX(int y, int whichVertex);
	void setY(int y, int whichVertex);
	int getX(int whichVertex) const;
	int getY(int whichVertex) const;
	void setVertex(int x, int y, int whichVertex);
	Point getVertex(int whichVertex) const;
	bool isOnScreen(void) const;
	void rescaleFigure(void) override;
	void setAllVertex(int (Square::* getVal)(int whichVertex) const, void (Square::* setValForce)(int val, int whichVertex), int rescaleVal);
	double getPerimeter(void) const override;
	double getArea(void) const override;
	void displayFigureInfo(void) const override;
	void displayFigure(int thickness = 2) const override;
	Square(int x1, int y1, int x2, int y2);
	Square(Point p1, Point p2);
	~Square();
};


class Circle : public Figure
{
private:
	const double m_PI = 3.1415;
	double m_radius;
	Point m_middleOfACircle;

	void setXforce(int x);
	void setYforce(int y);
	void setRadiusForce(double radius);

	using Figure::findArrNum;
	using Figure::addToFigureArr;
public:
	int getX(void) const;
	int getY(void) const;
	void setRadius(double radius);
	void setMiddleOfACircle(int x, int y);
	bool isOnScreen(void) const;
	void rescaleFigure() override;
	double getRadius(void) const;
	double getArea(void) const override;
	double getPerimeter(void) const override;
	int getWidth(void) const;
	int getHeight(void) const;
	Point getMiddleOfACircle(void) const;
	void displayFigureInfo(void) const override;
	void displayFigure(int thickness = 2) const override;
	Circle(int x, int y, double radius);
	Circle(Point p1, double radius);
	~Circle();
};



void testRescaleTriangle1();
void testRescaleTriangle2();
void testRescaleTriangle3();

void testRescaleCircle1();
void testRescaleCircle2();
void testRescaleCircle3();

void testRescaleSquare1();
void testRescaleSquare2();
void testRescaleSquare3();

void testAreaTriangle();
void testPerimeterTriangle();

void testAreaSquare();
void testPerimeterSquare();

void testAreaCircle();
void testPerimeterCircle();

#endif