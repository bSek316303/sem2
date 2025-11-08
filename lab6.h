#pragma once
#include<iostream>

class Punkt
{
	static Punkt** wskDoPunktow;
	int m_x, m_y;
	mutable char m_symbol;
	static int m_szerokosc, m_wysokosc;
	static int iloscInstancji;
	static int znajdzMiejsceWTablicy(Punkt* instancja);

public:
	void setX(int x);
	void setY(int y);
	static void setSzerIWys(int szer, int wys);
	void setSymbol(char sym) const;
	static void reskalujPunkty(void);
	static int getSzer(void);
	static int getWys(void);
	int getX() const;
	int getY() const;
	char getSymbol() const;
	static void wyswietlPunkty();
	Punkt(int x, int y, char symbol);
	~Punkt();
};
