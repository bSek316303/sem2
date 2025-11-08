#include "Wybor.h"

using namespace std;

/*
* Uwaga: Zadania kod rozwiazania zaania umieszczaæ pomiêdzy #ifdef a #endif.
*/

#ifdef Zad_6_1

enum class TypPaczki
{
	zwykla,
	priorytetowa,
	ekspresowa,
};

class Paczka
{
	static int iloscPaczekPowyzej10kg;
	double m_waga;
	double m_wymiary[3];
	char m_adres[400];
	TypPaczki m_typ;
	double nieUjemna(double wart)
	{
		return (wart > 0) ? wart : 0;
	}
public:
	void setWaga(double w)
	{
		if (m_waga < 10 && w > 10)
			iloscPaczekPowyzej10kg++;
		else if (m_waga > 10 && w < 10)
			iloscPaczekPowyzej10kg--;
		m_waga = nieUjemna(w);
	}
	void setWymiary(double w, double sz, double dl)
	{
		m_wymiary[0] = nieUjemna(w);
		m_wymiary[1] = nieUjemna(sz);
		m_wymiary[2] = nieUjemna(dl);
	}
	void setAdres(const char* adr)
	{
		strncpy(m_adres, adr, 400);
	}
	void setTyp(TypPaczki typ)
	{
		m_typ = typ;
	}

	Paczka()
		: m_waga(1.0), m_wymiary{1.0, 1.0, 1.0}, m_typ(TypPaczki::zwykla)
	{
		setAdres("");
	}

	Paczka(TypPaczki typ) 
		: m_waga(1.0), m_wymiary{ 1.0, 1.0, 1.0 }, m_typ(typ)
	{
		setAdres("");
	}

	Paczka(double waga, double w, double sz, double dl, const char* adr, TypPaczki typ)
		: m_waga(nieUjemna(waga)), m_wymiary{ nieUjemna(w), nieUjemna(sz), nieUjemna(dl )}, m_typ(typ)
	{ 
		if (waga > 10)
			iloscPaczekPowyzej10kg++;
		setAdres(adr);
	}

	~Paczka(void) {
		if (m_waga > 10 && iloscPaczekPowyzej10kg > 0)
			iloscPaczekPowyzej10kg--;
	}
};

int Paczka::iloscPaczekPowyzej10kg = 0;

int main()
{

}

#endif

#ifdef Zad_6_2

enum class TypNagrody
{
	okolicznosciowa,
	projakoœciowa,
	okresowa,
};

class Osoba;

class Nagroda
{
	static int nagrodyNieokolicznosciowe;
	Osoba* m_beneficjent;
	Osoba* m_fundator;
	double m_wysokosc;
	TypNagrody m_typ;
	bool m_czyOdebrana = false;
public:
	void setBeneficient(Osoba* ben)
	{
		m_beneficjent = ben;
	}
	void setFundator(Osoba* fun)
	{
		m_fundator = fun;
	}
	void setWysokosc(double wys)
	{
		m_wysokosc = (wys > 0) ? wys : 0;
	}
	void setTyp(TypNagrody typ)
	{
		if (typ != TypNagrody::okolicznosciowa && m_typ == TypNagrody::okolicznosciowa)
			nagrodyNieokolicznosciowe++;
		else if (m_typ != TypNagrody::okolicznosciowa && typ == TypNagrody::okolicznosciowa)
			nagrodyNieokolicznosciowe--;
		m_typ = typ;
	}
	void Odebrano()
	{
		m_czyOdebrana = true;
	}

	int getNagrodyNieokolicznosciowe(void) const { return nagrodyNieokolicznosciowe; }

	Nagroda(void)
		: m_beneficjent(nullptr), m_fundator(nullptr), m_wysokosc(100), m_typ(TypNagrody::okolicznosciowa)
	{}

	Nagroda(Osoba* beneficjent, Osoba* fundator, double wysokosc = 100, TypNagrody typ = TypNagrody::okolicznosciowa)
		: m_beneficjent(beneficjent), m_typ(typ)
	{
		if (typ != TypNagrody::okolicznosciowa)
			nagrodyNieokolicznosciowe++;
		setFundator(fundator); setWysokosc(wysokosc);
	}

	~Nagroda(void)
	{
		if (m_typ != TypNagrody::okolicznosciowa && nagrodyNieokolicznosciowe > 0)
			nagrodyNieokolicznosciowe--;
	}
};

int Nagroda::nagrodyNieokolicznosciowe = 0;

int main()
{

}

#endif

#ifdef Zad_6_3
int rozmTab = 100;

class GraPlanszowa;

GraPlanszowa** wskDoGier = new GraPlanszowa*[rozmTab];

GraPlanszowa** powiekszTab(GraPlanszowa** tab, int* rozmTab) {
	*rozmTab *= 2;
	GraPlanszowa** temp = new GraPlanszowa*[*rozmTab];
	for (int i = 0; i < *rozmTab / 2; i++) {
		temp[i] = tab[i];
	}
	delete[] tab;
	return temp;
}

struct doTestow 
{
	int gryOcenione;
	int gryNieocenione;
};

enum class TypGry
{
	strategiczna,
	ekonomiczna,
	przygodowa,
};

class GraPlanszowa
{
protected:
	static int iloscGier;
	char m_tytul[400];
	int m_liczbaGraczy;
	int m_czasTrwania;
	TypGry m_typ;
	double m_ocenaGraczy = 0.0;
	int m_liczbaOcen = 0;
	double ograniczenie(double wart, double dolne, double gorne)
	{
		if (wart > gorne) return gorne;
		else if (wart < dolne) return dolne;
		else return wart;
	}
public:
	void setTytul(const char* tyt) { strncpy(m_tytul, tyt, 400); }
	void setLiczbaGraczy(int lg) { m_liczbaGraczy = (int)ograniczenie(lg, 1, 10); }
	void setCzasTrwania(int czas) { m_czasTrwania = (int)ograniczenie(czas, 10, 720); }
	void setTypGry(TypGry typ) { m_typ = typ; }

	void ocena(double nowaOcena)
	{
		nowaOcena = ograniczenie(nowaOcena, 0.0, 5.0);
		m_ocenaGraczy *= m_liczbaOcen++;
		m_ocenaGraczy += nowaOcena;
		m_ocenaGraczy /= m_liczbaOcen;
	}

	static doTestow statystykaOcen(void) {
		int gryNieocenione = 0;
		int gryOcenione = 0;
		int tablicaOcen[5] = { 0, 0, 0, 0, 0 };
		for (int i = 0; i < GraPlanszowa::iloscGier; i++) {
			if (wskDoGier[i] == nullptr || wskDoGier[i]->m_liczbaOcen == 0) {
				gryNieocenione++;
				continue;
			}
			gryOcenione++;
			if (wskDoGier[i]->m_ocenaGraczy <= 1.0)
				tablicaOcen[0]++;
			else if (wskDoGier[i]->m_ocenaGraczy <= 2.0)
				tablicaOcen[1]++;
			else if (wskDoGier[i]->m_ocenaGraczy <= 3.0)
				tablicaOcen[2]++;
			else if (wskDoGier[i]->m_ocenaGraczy <= 4.0)
				tablicaOcen[3]++;
			else if (wskDoGier[i]->m_ocenaGraczy <= 5.0)
				tablicaOcen[4]++;
		}
		std::cout << "Podaje statystyke ocen:\n" << "<0,0; 1,0>: \t" << tablicaOcen[0]
			                                     << "\n(1,0; 2,0>: \t" << tablicaOcen[1]
		                                     	 << "\n(2,0; 3,0>: \t" << tablicaOcen[2]
			                                     << "\n(3,0; 4,0>: \t" << tablicaOcen[3]
			                                     << "\n(4,0; 5,0>: \t" << tablicaOcen[4] 
			                                     << "\nGry nieocenione: "<< gryNieocenione << "\n";
		return { gryOcenione, gryNieocenione };
	}

	GraPlanszowa(const char* tyt, int liczbaGraczy, int czasTrwania, TypGry typ)
		: m_liczbaGraczy((int)ograniczenie(liczbaGraczy, 1, 10)), m_czasTrwania((int)ograniczenie(czasTrwania, 10, 720)), m_typ(typ)
	{
		setTytul(tyt);
		wskDoGier[iloscGier] = this;
		iloscGier++;
		if (iloscGier == rozmTab) {
			wskDoGier = powiekszTab(wskDoGier, &rozmTab);
		}
	}

	GraPlanszowa(void)
		: GraPlanszowa("Nowa Gra", 2, 60, TypGry::przygodowa)
	{}

	int znajdzMiejsceWTablicy(GraPlanszowa** wskDoGier, int rozmTab, GraPlanszowa* gra) {
		for (int i = 0; i < rozmTab; i++) {
			if (wskDoGier[i] == gra)
				return i;
		}
		return -1;
	}

	~GraPlanszowa(void) {
		int index = znajdzMiejsceWTablicy(wskDoGier, GraPlanszowa::iloscGier, this);
		if (index != -1) {
			if (index != iloscGier - 1) {
				wskDoGier[index] = wskDoGier[iloscGier - 1];
			}
			wskDoGier[iloscGier - 1] = nullptr;
			iloscGier--;
		};
	}
};

int GraPlanszowa::iloscGier = 0;


void testNieocenione(void){
	GraPlanszowa gra1("gra1", 4, 120, TypGry::przygodowa);
	GraPlanszowa gra2("gra2", 5, 120, TypGry::przygodowa);
	GraPlanszowa gra3("gra3", 6, 120, TypGry::strategiczna);
	GraPlanszowa gra4("gra4", 7, 120, TypGry::ekonomiczna);
	GraPlanszowa gra5("gra5", 8, 120, TypGry::ekonomiczna);
	gra1.ocena(3.0);
	gra2.ocena(4.0);
	try {
		if (GraPlanszowa::statystykaOcen().gryNieocenione == 3)
			std::cout << "OK!\n";
		else
			std::cout << "FAIL!\n";
	}
	catch (...) {
		std::cout << "INTERRUPTED!\n";
	}
}

void testOcenione(void) {
	GraPlanszowa gra1("gra1", 4, 120, TypGry::przygodowa);
	GraPlanszowa gra2("gra2", 5, 120, TypGry::przygodowa);
	GraPlanszowa gra3("gra3", 6, 120, TypGry::strategiczna);
	GraPlanszowa gra4("gra4", 7, 120, TypGry::ekonomiczna);
	GraPlanszowa gra5("gra5", 8, 120, TypGry::ekonomiczna);
	gra1.ocena(0.5);
	gra2.ocena(1.2);
	gra3.ocena(5.5);
	try {
		if (GraPlanszowa::statystykaOcen().gryOcenione == 3)
			std::cout << "OK!\n";
		else
			std::cout << "FAIL!\n";
	}
	catch (...) {
		std::cout << "INTERRUPTED!\n";
	}
}

int main()
{
	testNieocenione();
	testOcenione();
	delete[] wskDoGier;
}

#endif

#ifdef Zad_6_4
#include "lab6.h"



constexpr int limitInstancji = 1000;
Punkt** Punkt::wskDoPunktow = new Punkt * [limitInstancji];
int Punkt::m_szerokosc = 1920;
int Punkt::m_wysokosc = 1080;
int Punkt::iloscInstancji = 0;

void Punkt::setX(int x) {
	if (x < 0) x -= 2 * x;
	if (x > Punkt::m_szerokosc)
		x = Punkt::m_szerokosc/2;
	m_x = x;
}
void Punkt::setY(int y) {
	if (y < 0) y -= 2 * y;
	if (y > Punkt::m_wysokosc)
		y = Punkt::m_wysokosc/2;
	m_y = y;
}
void Punkt::setSymbol(char sym) const
{
	if (isalpha(sym))
		m_symbol = sym;
	else m_symbol = 0;
}

void Punkt::reskalujPunkty(void){
	for (int i = 0; i < Punkt::iloscInstancji; i++) {
		if (wskDoPunktow[i]->getX() > m_szerokosc)
			wskDoPunktow[i]->setX(m_szerokosc / 2);

		if (wskDoPunktow[i]->getY() > m_wysokosc)
			wskDoPunktow[i]->setY(m_wysokosc / 2);
	}
}

void Punkt::setSzerIWys(int szer, int wys) {
	if (szer < 0) szer = std::abs(szer);
	if (wys < 0) wys = std::abs(wys);
	if (szer % 2 != 0) szer += 1;
	if (wys % 2 != 0) wys += 1;

	m_szerokosc = szer;
	m_wysokosc = wys;
	reskalujPunkty();
}
int Punkt::getSzer(void) { return m_szerokosc; }
int Punkt::getWys(void) { return m_wysokosc; }
int Punkt::getX() const { return m_x; }
int Punkt::getY() const { return m_y; }
char Punkt::getSymbol() const { return m_symbol; }
void Punkt::wyswietlPunkty() {
	std::cout << "Punkty:\n";
	for (int i = 0; i < Punkt::iloscInstancji; i++)
		std::cout << "Punkt: " << wskDoPunktow[i]->getSymbol() << " [" << i << "] x: " << wskDoPunktow[i]->getX() << "   y: " << wskDoPunktow[i]->getY() << "\n";
}

char* najdaleszePunktyWzgledemX(Punkt** wskDoPunktow, int iloscInstancji) {
	int maksOdleglosc = -1;
	int indeksy[2] = { 0, 0 };

	for (int i = 0; i < iloscInstancji; i++) {
		for (int j = 0; j < iloscInstancji; j++) {
			if (i == j) continue;
			if (std::abs(wskDoPunktow[i]->getX() - wskDoPunktow[j]->getX()) > maksOdleglosc) {
				indeksy[0] = i; 
				indeksy[1] = j;
			}
		}
	}
	char result[2] = { wskDoPunktow[indeksy[0]]->getSymbol(), wskDoPunktow[indeksy[1]]->getSymbol() };
	return result;
};

Punkt::Punkt(int x = Punkt::m_szerokosc/2, int y = Punkt::m_wysokosc/2, char symbol = '\0')
{
	if (x % 2 != 0) x++;
	if (y % 2 != 0) y++;
	setX(x);
	setY(y);
	setSymbol(symbol);
	Punkt::wskDoPunktow[iloscInstancji++] = this;
}

int Punkt::znajdzMiejsceWTablicy(Punkt* instancja) {
	for (int i = 0; i < iloscInstancji; i++) {
		if (Punkt::wskDoPunktow[i] == instancja)
			return i;
	}
	return -1;
}



Punkt::~Punkt() {
	int index = znajdzMiejsceWTablicy(this);
	if (index != -1) {
		if (index != iloscInstancji - 1) {
			Punkt::wskDoPunktow[index] = Punkt::wskDoPunktow[iloscInstancji - 1];
		}
		Punkt::wskDoPunktow[iloscInstancji - 1] = nullptr;
		Punkt::iloscInstancji--;
	};
}

double odleglosc(const Punkt& A, const Punkt& B)
{
	int dX = A.getX() - B.getX();
	int dY = A.getY() - B.getY();
	return sqrt(dX * dX + dY * dY);
}

char* znajdzNajwiekszaOdleglosc(Punkt* tabPkt, int rozmiar, int (Punkt::*getCoordinate)(void) const = &Punkt::getX) {
	char result[2] = {'\0', '\0'};
	int maksOdleglosc = 0;
	int iteracje = 0;
	for (int i = 0; i < rozmiar; i++) {
		for (int j = 0; j < rozmiar; j++) {
			iteracje++;
			int wlk1 = (tabPkt[i].*getCoordinate)();
			int wlk2 = (tabPkt[j].*getCoordinate)();
			int odleglosc = std::abs(wlk1 - wlk2);
			if (odleglosc > maksOdleglosc) {
				maksOdleglosc = odleglosc;
				result[0] = tabPkt[i].getSymbol();
				result[1] = tabPkt[j].getSymbol();
			}
		}
	}
	return result;
}

int main() {
	Punkt A(1500, 900, 'A');
	Punkt B(200, 800, 'B');
	Punkt C(1440, 3, 'C');
	Punkt D(3, 3, 'D');
	Punkt::wyswietlPunkty();
	Punkt::setSzerIWys(720, 480);
	Punkt::wyswietlPunkty();
	Punkt::setSzerIWys(720, 480);

	// Zadania trojkatne 

	Punkt const E(9, 1, 'E');
	Punkt const F(1, 7, 'F');

	std::cout << "Odleglosc: " << odleglosc(E, F) << "\n";

	std::cout << "stary symbol: " << E.getSymbol() << "\n";
	E.setSymbol('I');
	std::cout << "Nowy symbol: " << E.getSymbol() << "\n";

	Punkt tabPkt[4] = { A, B, C, D };
	std::cout << "Symbol1: " << znajdzNajwiekszaOdleglosc(tabPkt, 4)[0] << " Symbol2: " << znajdzNajwiekszaOdleglosc(tabPkt, 4)[1];
}

#endif
