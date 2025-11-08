#ifndef LAB2_H
#define LAB2_H

#include <iostream>

constexpr size_t ROZMIAR_TXT = 200;
using text = char[ROZMIAR_TXT + 1];
using sztukiZlota = int;
using EfektMagiczny = const char*(*)(int);

enum class TypRzadkosci
{
	popspolita,
	niecodzienna,
	rzadka,
	unikatowa
};

struct Przedmiot
{
	text nazwa;
	sztukiZlota wartosc;
	TypRzadkosci rzadkosc;
	EfektMagiczny funkcja;
};

ostream& operator<<(ostream& str, const Przedmiot& p);
Przedmiot wypelnijPrzedmiot(const char* nazwa, sztukiZlota wartosc, TypRzadkosci typ);
const char* Spowolnienie(int mana);
const char* Skrzynka_zaopatrzenia(int mana);
#endif