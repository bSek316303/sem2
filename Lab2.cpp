#include "Wybor.h"
#include "..\repkonsult-bSek316303\Project1\funkcje.h"
#include "tablice.h"
#include <cstring>
using namespace std;

/*
* Uwaga: Zadania kod rozwiazania zaania umieszczaæ pomiêdzy #ifdef a #endif.
*/

#ifdef Zad_2_1

int main()
{
	constexpr int SIZE = 15;
	int tab[SIZE] = {};
	std::cout << AddElementToArray(tab, SIZE, 19, 4) << std::endl;
	std::cout << AddElementToArray(tab, SIZE, 19, 7) << std::endl;
	std::cout << AddElementToArray(tab, SIZE, 19, 5) << std::endl;
	std::cout << AddElementToArray(tab, SIZE, 19, 5) << std::endl;
	std::cout << AddElementToArray(tab, SIZE, 19, 5) << std::endl;
	std::cout << AddElementToArray(tab, SIZE, 19, 6) << std::endl;
	std::cout << AddElementToArray(tab, SIZE, 19, 6) << std::endl;
}

#endif

#ifdef Zad_2_2

int main()
{
	srand(time(0));
	int tab[NumRows][NumCols];
	int Array[15][10];
	for (size_t i = 0; i < NumRows; i++) {
		for (size_t j = 0; j < NumCols; j++) {
			tab[i][j] = rand() % 100;
			std::cout << tab[i][j] << ", ";
		}
		std::cout << std::endl;
	}
	std::cout << std::endl;
	sort2D(tab, NumCols, true);
	for (size_t i = 0; i < NumRows; i++) {
		for (size_t j = 0; j < NumCols; j++) {
			tab[i][j] = rand() % 100;
			std::cout << tab[i][j] << ", ";
		}
		std::cout << std::endl;
	}
	std::cout << std::endl;
	std::cout << std::endl;
	std::cout << std::endl;
	for (size_t i = 0; i < 5; i++) {
		for (size_t j = 0; j < NumCols; j++) {
			Array[i][j] = rand() % 100;
			std::cout << Array[i][j] << ", ";
		}
		std::cout << std::endl;
	}
	sort2D(Array, 10, true);
	std::cout << std::endl;
	for (size_t i = 0; i < 5; i++) {
		for (size_t j = 0; j < NumCols; j++) {
			std::cout << Array[i][j] << ", ";
		}
		std::cout << std::endl;
	}
}

#endif

#ifdef Zad_2_3

void displayUnusedChars(char* text) {
	bool ascii[122] = {};
	for (int i = 0; i < 122; i++)
		ascii[i] = true;
	for (int i = 0; i < strlen(text); i++) {
		ascii[(int)text[i]] = false;
	}
	std::cout << "unused letters: ";
	for (int i = 65; i < 91; i++)  //uppercase ascii display
		if (ascii[i]) std::cout << (char)i << ", ";
	std::cout << "\n";
	for (int i = 97; i < 123; i++)  //lowercase ascii display
		if (ascii[i]) std::cout << (char)i << ", ";
	std::cout << "\n";
}

int main(int argc, char* argv[]){
	if (argc != 3) {
		std::cout << "Podano zla ilosc argumentow!"; return 1;
	}
	if (std::strlen(argv[1]) > 100 || std::strlen(argv[2]) > 100) {
		std::cout << "Teksty sa za dlugie!"; return 1;
	}
	char tekst[200] = {};
	
	strcpy_s(tekst, argv[1]);
	strcat_s(tekst, argv[2]);
	displayUnusedChars(tekst);
}

#endif

#ifdef Zad_2_4

enum class States {
	Start = 0,
    RandomNumber = 1,
    Stop = 2
};

struct ComData {
	bool Work;
	States State;
};

using statePtr = void (*)(ComData&);

void State_Start(ComData& steering) {
	int num = std::rand() % 5 + 1;
	if (num == 1 || num == 2) steering.State = States::RandomNumber;
}

void State_RandomNumber(ComData& steering) {
	double num = (double)std::rand() / RAND_MAX;
	if (num < 0.4) steering.State = States::Start;
	else if (num > 0.8) steering.State = States::Stop;
}

void State_Stop(ComData& steering) {
	steering.State = States::Start;
	steering.Work = false;
}

int main() {
	srand(time(0));
	ComData steering;
	steering.State = States::Start;
	steering.Work = true;
	statePtr StateArray[] = { State_Start, State_RandomNumber, State_Stop };
	while (steering.Work)
		StateArray[ (int)steering.State ](steering);
}

#endif

// Zadanie 2_5 znajduje sie w lab1 i zostalo juz skonsultowane!

#ifdef Zad_2_6
#include "Lab2.h"
#include <cstring>

Przedmiot wypelnijPrzedmiot(const char* nazwa, sztukiZlota wartosc, TypRzadkosci typ, EfektMagiczny efekt)
{
	Przedmiot nowy;
	strncpy_s(nowy.nazwa, nazwa, ROZMIAR_TXT);
	nowy.nazwa[ROZMIAR_TXT] = '\0';
	nowy.wartosc = wartosc;
	nowy.rzadkosc = typ;
	nowy.funkcja = efekt;
	return nowy;
}

ostream& operator<<(ostream& str, const Przedmiot& p)
{
	const char* NAZWY_TYPOW_RZADKOSCI[] = { "Pospolity","Niecodzienny","Rzadki","Unikatowy" };
	str << "\"" << p.nazwa << "\"" << " [" << p.wartosc << "]" << " {"
		<< NAZWY_TYPOW_RZADKOSCI[(int)p.rzadkosc] << "}" << " Efekt magiczny: " << p.funkcja(0);
	return str;
}

const char* Spowolnienie (int mana) {
	if (mana < 0) return "Zbyt malo punktow many";
	

	const char* tab[] = { "Spowolnienie",
				          "Ulepszone spowolnienie",
				          "Unieruchomienie" ,
				          "Ogluszenie" };
	return (mana > 3) ? tab[3] : tab[mana];
}

const char* Skrzynka_zaopatrzenia (int mana) {
	if (mana < 0) return "Zbyt malo puntkow many";  // Nie rozumiem czy gra pozwala na posiadanie ujemnej ilosci many. Jezeli nie, uzylbym assercji

	const char* tab[] = { "Skrzynka zaopatrzenia" ,
				          "Skrzynka zaopatrzenia wieloktornego uzytku",
				          "Skrzynka zaopatrzenia dla calej druzyny" ,
				          "Mobilna skrzynka zaopatrzenia dla calej druzyny" };
	return (mana > 3) ? tab[3] : tab[mana];
}
int zlicz(Przedmiot* p, int rozmiar, EfektMagiczny efekt) {
	int licznik = 0;
	for (int i = 0; i < rozmiar; i++)
	{
		if (p[i].funkcja == efekt)
			licznik++;
	}
	return licznik;
}
int main()
{
	Przedmiot przedmioty[] = {
	wypelnijPrzedmiot("Amulet zaliczenia warunkowego ;)", 100, TypRzadkosci::unikatowa, Spowolnienie),
	wypelnijPrzedmiot("deszcz na a4", 140, TypRzadkosci::rzadka, Spowolnienie),
	wypelnijPrzedmiot("Tajemniczy mysi sprzet", 210, TypRzadkosci::popspolita, Skrzynka_zaopatrzenia),
	wypelnijPrzedmiot("nfz", 300, TypRzadkosci::niecodzienna, Spowolnienie),
	};
	int rozmiar = sizeof(przedmioty) / sizeof(przedmioty[0]);
	std::cout << "licznik: " << zlicz(przedmioty, rozmiar, Spowolnienie) << std::endl;
	for (int i = 0; i < 4; i++)
	{
		std::cout << "Spowolnienie: " << Spowolnienie(i) << "\n";
	}
}

#endif
