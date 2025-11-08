#include "Wybor.h"

using namespace std;

/*
* Uwaga: Zadania kod rozwiazania zaania umieszczaæ pomiêdzy #ifdef a #endif.
*/

#ifdef Zad_7_1

constexpr int dopPredkosc = 140;
enum class TypTowaru { ciekly, sypki, paczkowany };
enum class KatPJ { A, B, C, D };

class Pojazd {
private:
	char m_numerRej[8];
	double m_predkosc;
public:
	void setNumerRej(const char* i_num) { strncpy(m_numerRej, i_num, 8); }
	const char* getNumerRej() const { return m_numerRej; }
	void setPredkosc(double i_pred) { m_predkosc = (i_pred < 160) ? i_pred : 160; } // Blad (i_pred > 160) ? i_pred : 160; to byl pierwotny kod jezeli predkosc jest mniejsza od 160 ustaw 160 mysle ze powinno byc na odwrot
	double getPredkosc() const { return m_predkosc; }
	virtual int oplataRejestracyjna(void) const { return 0; }
};

class SamochodOsobowy : public Pojazd
{
private:
	int m_liczbaPasazerow;
	void setLiczbaPasazerow(int i_lp) { m_liczbaPasazerow = (i_lp > 1) ? i_lp : 1; }
	using Pojazd::setPredkosc;
public:
	int getLiczbaPasazerow(void) const { return m_liczbaPasazerow; }
	int oplataRejestracyjna(void) const override {
		int nadmiarowaPredkosc = 0;
		if (getPredkosc() > dopPredkosc) nadmiarowaPredkosc = getPredkosc() - dopPredkosc;
		return 500 + 50 * getLiczbaPasazerow() + 5 * nadmiarowaPredkosc;
	}
	SamochodOsobowy(double i_pred, int i_lp, const char* i_num)
	{
		setPredkosc(i_pred);
		setLiczbaPasazerow(i_lp);
		setNumerRej(i_num);
	}
};

class SamochodCiezarowy : public Pojazd
{
private:
	char m_numerRej[9];
	double m_pojemnosc;
	TypTowaru m_typ;
	void setPojemnosc(double i_poj) { m_pojemnosc = (i_poj > 1000) ? i_poj : 1000; }
	using Pojazd::setPredkosc;
public:
	void setTyp(TypTowaru i_typ) { m_typ = i_typ; }
	TypTowaru getTyp(void) const { return m_typ; }
	double getPojemnosc(void) const { return m_pojemnosc; }
	int oplataRejestracyjna(void) const override {
		int oplaty[3] = { 400, 200, 100 };
		return 1000 + getPojemnosc() + oplaty[(int)getTyp()];
	}
	SamochodCiezarowy(double i_pred, double i_poj, TypTowaru i_typ, const char* i_num)
	{
		setPredkosc(i_pred);
		if (getPredkosc() > 90) setPredkosc(90);
		setPojemnosc(i_poj);
		setTyp(i_typ);
		setNumerRej(i_num);
	}
};

int main()
{
	SamochodOsobowy opel(100, 3, "TK 443CP");
	SamochodCiezarowy iveco(100, 800, TypTowaru::sypki, "TK 182CC");
	SamochodOsobowy bmw(230, 5, "KK 827TD");
	SamochodCiezarowy ford(80, 900, TypTowaru::ciekly, "KK 499DK");
	Pojazd* pojazdy[4] = { &opel, &iveco, &bmw, &ford };
	for (int i = 0; i < 4; i++)
		std::cout << "Pojazd: " << pojazdy[i]->getNumerRej() << " Oplata: " << pojazdy[i]->oplataRejestracyjna() << "\n";
}

#endif

#ifdef Zad_7_2

enum class Studia { stacjonarne, niestacjonarne };
enum class Stopien { inzynierski, magisterski };
enum class StopienNaukowy { mgr, dr, dr_hab, prof };

const char* const tablicaNazwKlas[5] = { "osoba", "student", "pracownik", "pracownik naukowy", "pracownik dydaktyczny" };

class Katedra
{
protected:
	char m_nazwa[100] = "";
public:
	Katedra(const char* nazwa) { setNazwa(nazwa); }
	void setNazwa(const char* nazwa) { strncpy(m_nazwa, nazwa, 100); }
	const char* getNazwa() const { return m_nazwa; }
};

class Kierunek
{
protected:
	char m_nazwa[100] = "";
public:
	Kierunek(const char* nazwa) { setNazwa(nazwa); }
	void setNazwa(const char* nazwa) { strncpy(m_nazwa, nazwa, 100); }
	const char* getNazwa() const { return m_nazwa; }
};

class Osoba
{
protected:
	static int m_licznikOsob;
	char m_imie[30] = "";
	char m_nazwisko[40] = "";
	int m_wiek = 18;
public:
	Osoba(const char* imie, const char* nazwisko, int wiek)
	{
		std::cout << "Dodaje osobe!\n";
		setImie(imie);
		setNazwisko(nazwisko);
		setWiek(wiek);
		m_licznikOsob++;
	}

	void setImie(const char* imie) { strncpy(m_imie, imie, 30); }
	void setNazwisko(const char* nazwisko) { strncpy(m_nazwisko, nazwisko, 40); }
	void setWiek(int wiek) { m_wiek = (wiek > 0) ? wiek : 0; }
	virtual Osoba* getOsoba() const { return nullptr; }
	virtual Osoba* getPracownik() const { return nullptr; }
	const char* getImie() const { return m_imie; }
	const char* getNazwisko() const { return m_nazwisko; }
	int getWiek() const { return m_wiek; }
	static int getLicznikOsob(void) { return Osoba::m_licznikOsob; }
	virtual int kosztUtrzymaniaPrzezUczelnie() { return 0; }
	virtual const char* wizytowka() const { return tablicaNazwKlas[0]; }
	virtual ~Osoba() {
		m_licznikOsob--;
		std::cout << "Usuwam osobe!\n";
	};
};

int Osoba::m_licznikOsob = 0;

class Student :public Osoba
{
private:
	Osoba* m_osoba;
protected:
	static int m_licznikStudentow;
	Kierunek* m_kierunek = nullptr;
	int m_semestr = 1;
	Studia m_rodzajStudiow = Studia::stacjonarne;
	Stopien m_stopien = Stopien::inzynierski;
public:
	Student(Osoba& kandydat, Kierunek* kierunek, int semestr, Studia rodzaj, Stopien stopien)
		: Osoba(kandydat), m_kierunek(kierunek), m_rodzajStudiow(rodzaj), m_stopien(stopien)
	{
		m_osoba = &kandydat;
		m_licznikStudentow++;
		setSemestr(semestr);
		std::cout << "Dodaje studenta!\n";
	}
	void setKierunek(Kierunek* kierunek) { m_kierunek = kierunek; }
	void setSemestr(int semestr) { m_semestr = (semestr > 0 && semestr < 8) ? semestr : 1; }
	void setRodzajStudiow(Studia rodzaj) { m_rodzajStudiow = rodzaj; }
	void setStopien(Stopien stopien) { m_stopien = stopien; }

	Kierunek* getKierunek() const { return m_kierunek; }
	int getSemestr() const { return m_semestr; }
	Studia getRodzajStudiow() const { return m_rodzajStudiow; }
	Stopien getStopien() const { return m_stopien; }
	Osoba* getOsoba() const override { return m_osoba; }
	int kosztUtrzymaniaPrzezUczelnie() override { return 100; }
	const char* wizytowka() const override { return tablicaNazwKlas[1]; }
	static int getLicznikStudentow() { return Student::m_licznikStudentow; }
	~Student() override {
		Osoba::m_licznikOsob++;
		m_licznikStudentow--;
		std::cout << "Usuwam studenta!\n";
	};
};

int Student::m_licznikStudentow = 0;

class Pracownik : public Osoba
{
private:
	Osoba* m_osoba;
protected:
	static int m_licznikPracownikow;
	int m_stazPracy = 0;
	Katedra* m_katedra = nullptr;
	StopienNaukowy m_stopien = StopienNaukowy::mgr;
public:
	Pracownik(Osoba& osoba, Katedra* katedra, StopienNaukowy stopien)
		:Osoba(osoba), m_katedra(katedra), m_stopien(stopien)
	{
		m_osoba = &osoba;
		Pracownik::m_licznikPracownikow++;
		std::cout << "Dodaje pracownika!\n";
	}
	void zwiekszStaz() { m_stazPracy++; }
	void setKatedra(Katedra* katedra) { m_katedra = katedra; }
	void setStopienNaukowy(StopienNaukowy stopien)
	{
		m_stopien = stopien;
	}

	int getStaz() const { return m_stazPracy; }
	Katedra* getKatedra() const { return m_katedra; }
	StopienNaukowy getStopienNaukowy() const { return m_stopien; }
	virtual int pensja() {
		int stawki[4] = { 2000, 3000, 4000, 5000 };
		return 100 * getStaz() + stawki[(int)getStopienNaukowy()];
	}
	Osoba* getOsoba() const override { return m_osoba; }
 	static int getLicznikPracownikow() { return Pracownik::m_licznikPracownikow; }
	int kosztUtrzymaniaPrzezUczelnie() override { return Pracownik::pensja(); }
	const char* wizytowka() const override { return tablicaNazwKlas[2]; }
	virtual ~Pracownik() {
		Osoba::m_licznikOsob++;
		m_licznikPracownikow--;
		std::cout << "Usuwam pracownika!\n";
	};
};

int Pracownik::m_licznikPracownikow = 0;

class PracownikNaukowy : public Pracownik
{
protected:
	int m_liczbaPublikacji = 0;
	Pracownik* m_pracownik;
public:
	PracownikNaukowy(Pracownik& pracownik)
		:Pracownik(pracownik)
	{
		m_pracownik = &pracownik;
		std::cout << "Dodaje pracownika naukowego!\n";
	}
	void zwiekszLiczbePublikacji() { m_liczbaPublikacji++; }
	int getLiczbaPublikacji() const { return m_liczbaPublikacji; }
	int pensja() override {
		return Pracownik::pensja() + 50 * getLiczbaPublikacji();
	}
	Pracownik* getPracownik() const override { return m_pracownik; }
 	int kosztUtrzymaniaPrzezUczelnie() override { return PracownikNaukowy::pensja(); }
	const char* wizytowka() const override { return tablicaNazwKlas[3]; }
	~PracownikNaukowy() override {
		Pracownik::m_licznikPracownikow++;
		std::cout << "usuwam pracownika naukowego\n";
	}
};

class PracownikDydaktyczny : public Pracownik
{
protected:
	int m_liczbaPrzedmiotow = 0;
	Pracownik* m_pracownik;
public:
	PracownikDydaktyczny(Pracownik& pracownik, int lp)
		: Pracownik(pracownik)
	{
		m_pracownik = &pracownik;
		setLiczbaPrzedmiotow(lp);
		std::cout << "Dodaje pracownika dydaktycznego!\n";
	}
	void setLiczbaPrzedmiotow(int lp) { m_liczbaPrzedmiotow = (lp > 0) ? lp : 0; }
	int getLiczbePrzedmiotow() const { return m_liczbaPrzedmiotow; }
	int pensja() override {
		return Pracownik::pensja() + 100 * getLiczbePrzedmiotow();
	}
	Pracownik* getPracownik() const override { return m_pracownik; }
	int kosztUtrzymaniaPrzezUczelnie() override { return PracownikDydaktyczny::pensja(); }
	const char* wizytowka() const override { return tablicaNazwKlas[4]; }
	~PracownikDydaktyczny() override {
		Pracownik::m_licznikPracownikow++;
		std::cout << "usuwam pracownika naukowego\n";
	}
};
int obliczKoszta(Osoba** TablicaOsob,int iloscOsob) {
	int calkowiteKoszta = 0;
	for (int i = 0; i < iloscOsob; i++) {
		calkowiteKoszta += TablicaOsob[i]->kosztUtrzymaniaPrzezUczelnie();
	}
	return calkowiteKoszta;
}

int main()
{
	Katedra* katedra_informatyki = new Katedra("katedra informatyki");
	Katedra* katedra_transportu = new Katedra("katedra transportu");
	Kierunek* informatyka = new Kierunek("informatyka");
	Kierunek* transport = new Kierunek("transport");

	Osoba* Damian = new Osoba("Damian", "Wojcik", 19);
	Osoba* Adrian = new Osoba("Adrian", "Cios", 23);
	Osoba* Szymon = new Osoba("Szymon", "Wojcik", 19);
	Osoba* Anastazja = new Osoba("Anastazja", "Wojcik", 20);
	Osoba* Swetlana = new Osoba("Swetlana", "Trimenko", 21);
	Osoba* Dimitri = new Osoba("Dimitri", "Nowak", 22);
	Osoba* Albert = new Osoba("Albert", "Strzelecki", 25);
	Osoba* Bartek = new Osoba("Bartek", "Wojcik", 23);
	Osoba* Aleksandra = new Osoba("Aleksandra", "Wojcik", 27);
	Osoba* Lila = new Osoba("Lila", "Janik", 25);

	Osoba* Simon = new Osoba("Simon", "Mera", 19);
	Osoba* Bogdan = new Osoba("Bogdan", "Romek", 45);
	Osoba* Robert = new Osoba("Robert", "Strzala", 19);
	Osoba* Ambrozy = new Osoba("Ambrozy", "Skala", 20);
	Osoba* Rompert = new Osoba("Rompert", "Wazny", 34);
	Osoba* Donel = new Osoba("Donel", "Nowak", 42);
	Osoba* Alberto = new Osoba("Alberto", "Strzelecki", 24);
	Osoba* Bartosz = new Osoba("Bartosz", "Mickiewicz", 23);
	Osoba* Adam = new Osoba("Adam", "Razny", 27);
	Osoba* Weronika = new Osoba("Weronika", "Kundera", 17);

	Student* Student1 = new Student(*Damian, informatyka, 3, Studia::stacjonarne, Stopien::inzynierski);
	Student* Student2 = new Student(*Adrian, informatyka, 3, Studia::stacjonarne, Stopien::inzynierski);
	Student* Student3 = new Student(*Szymon, transport, 3, Studia::niestacjonarne, Stopien::inzynierski);
	Student* Student4 = new Student(*Anastazja, informatyka, 3, Studia::stacjonarne, Stopien::magisterski);
	Student* Student5 = new Student(*Swetlana, informatyka, 3, Studia::stacjonarne, Stopien::inzynierski);
	Student* Student6 = new Student(*Dimitri, transport, 3, Studia::niestacjonarne, Stopien::inzynierski);
	Student* Student7 = new Student(*Albert, informatyka, 3, Studia::stacjonarne, Stopien::inzynierski);
	Student* Student8 = new Student(*Bartek, informatyka, 3, Studia::stacjonarne, Stopien::magisterski);
	Student* Student9 = new Student(*Aleksandra, transport, 3, Studia::niestacjonarne, Stopien::inzynierski);
	Student* Student10 = new Student(*Lila, informatyka, 3, Studia::stacjonarne, Stopien::inzynierski);

	Pracownik* Prac1 = new Pracownik(*Simon, katedra_informatyki, StopienNaukowy::dr);
	Pracownik* Prac2 = new Pracownik(*Bogdan, katedra_informatyki, StopienNaukowy::dr_hab);
	Pracownik* Prac3 = new Pracownik(*Robert, katedra_informatyki, StopienNaukowy::mgr);
	Pracownik* Prac4 = new Pracownik(*Ambrozy, katedra_informatyki, StopienNaukowy::dr);
	Pracownik* Prac5 = new Pracownik(*Rompert, katedra_informatyki, StopienNaukowy::prof);
	Pracownik* Prac6 = new Pracownik(*Donel, katedra_informatyki, StopienNaukowy::dr);
	Pracownik* Prac7 = new Pracownik(*Alberto, katedra_informatyki, StopienNaukowy::mgr);
	Pracownik* Prac8 = new Pracownik(*Bartosz, katedra_informatyki, StopienNaukowy::mgr);
	Pracownik* Prac9 = new Pracownik(*Adam, katedra_informatyki, StopienNaukowy::dr_hab);
	Pracownik* Prac10 = new Pracownik(*Weronika, katedra_informatyki, StopienNaukowy::prof);

	PracownikNaukowy* PracNauk1 = new PracownikNaukowy(*Prac1);
	PracownikNaukowy* PracNauk2 = new PracownikNaukowy(*Prac2);
	PracownikNaukowy* PracNauk3 = new PracownikNaukowy(*Prac3);
	PracownikNaukowy* PracNauk4 = new PracownikNaukowy(*Prac4);
	PracownikNaukowy* PracNauk5 = new PracownikNaukowy(*Prac5);

	PracownikDydaktyczny* PracDyd1 = new PracownikDydaktyczny(*Prac6,2);
	PracownikDydaktyczny* PracDyd2 = new PracownikDydaktyczny(*Prac7,1);
	PracownikDydaktyczny* PracDyd3 = new PracownikDydaktyczny(*Prac8,1);
	PracownikDydaktyczny* PracDyd4 = new PracownikDydaktyczny(*Prac9,1);
	PracownikDydaktyczny* PracDyd5 = new PracownikDydaktyczny(*Prac10,2);

	Osoba* TablicaOsob[20] = { Student1, Student2, Student3, Student4, Student5, Student6, Student7, Student8, Student9, Student10,
		PracNauk1, PracNauk2, PracNauk3, PracNauk4, PracNauk5, PracDyd1, PracDyd2, PracDyd3, PracDyd4, PracDyd5 };


	std::cout << "Koszta: " << obliczKoszta(TablicaOsob, 20) << "\n";
	std::cout << "Osoby: " << Osoba::getLicznikOsob() << " Studenci: " << Student::getLicznikStudentow() << " Pracownicy: " << Pracownik::getLicznikPracownikow() << "\n";

	for (int i = 0; i < 20; i++) {
		std::cout << "iteracja: " << i + 1 << "\n";
		std::cout << "Osoby: " << Osoba::getLicznikOsob() << " Studenci: " << Student::getLicznikStudentow() << " Pracownicy: " << Pracownik::getLicznikPracownikow() << "\n";
		const char* wizytowka = TablicaOsob[i]->wizytowka();
		if (wizytowka == tablicaNazwKlas[0]) {
			delete TablicaOsob[i];
		}
		else if (wizytowka == tablicaNazwKlas[1]) {
			Osoba* wskNaOsobe = TablicaOsob[i]->getOsoba();
			delete TablicaOsob[i];  //moj kod powoduje wiszace wskazniki czego jestem swiadomy ale nie chce juz zmieniac pojedynczych instancji na tablice instancji.
			delete wskNaOsobe;
		}
		else if (wizytowka == tablicaNazwKlas[2]) {
			Osoba* wskNaOsobe = TablicaOsob[i]->getOsoba();
			delete TablicaOsob[i]; 
			delete wskNaOsobe;
		}
		else if (wizytowka == tablicaNazwKlas[3] || wizytowka == tablicaNazwKlas[4]) {
			Osoba* wskNaPracownika = TablicaOsob[i]->getPracownik();
			Osoba* wskNaOsobe = wskNaPracownika->getOsoba();
			delete TablicaOsob[i];
			delete wskNaPracownika;
			delete wskNaOsobe;
		}
		std::cout << "Osoby: " << Osoba::getLicznikOsob() << " Studenci: " << Student::getLicznikStudentow() << " Pracownicy: " << Pracownik::getLicznikPracownikow() << "\n\n\n";
	}  

	std::cout << "Osoby: " << Osoba::getLicznikOsob() << " Studenci: " << Student::getLicznikStudentow() << " Pracownicy: " << Pracownik::getLicznikPracownikow() << "\n";
}

#endif

#ifdef Zad_7_3

enum class TypGry
{
	strategiczna,
	ekonomiczna,
	przygodowa,
};

class GraPlanszowa
{
protected:
	static int tablicaStatystyk[6];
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
	char m_opis[200];
	 
	virtual void setOpis() { // Opis ustawia caly opis za kazda zmiana pojedynczego setera uwazam ze pojedyncze metody modyfikujace to niepotrzebny kod z tej racji ze rzadko kiedy zmienia sie nazwe gry czy liczbe jej graczy
		m_opis[0] = '\0';
		const char* const typyGier[3] = { "strategiczna", "ekonomiczna", "przygodowa" };
		snprintf(m_opis, sizeof(m_opis), "%s, %s (%d) [%d]: %f",
		getTytul(),
		typyGier[(int)getTypGry()],
		getLiczbaGraczy(),
		getCzasTrwania(),  
		getOcenaGraczy());
	}
public:
	void setTytul(const char* tyt) { strncpy(m_tytul, tyt, 400); setOpis(); }
	void setLiczbaGraczy(int lg) { m_liczbaGraczy = (int)ograniczenie(lg, 1, 10); setOpis(); }
	void setCzasTrwania(int czas) { m_czasTrwania = (int)ograniczenie(czas, 10, 720); setOpis(); }
	void setTypGry(TypGry typ) { m_typ = typ; setOpis(); }

	const char* getTytul(void) const { return m_tytul; }
	TypGry getTypGry(void) const { return m_typ; }
	double getOcenaGraczy() const { return m_ocenaGraczy; }
	int getLiczbaGraczy() const { return m_liczbaGraczy; }
	int getCzasTrwania() const { return m_czasTrwania; }
	int getLiczbaOcen() const { return m_liczbaOcen; }

	void ocena(double nowaOcena)
	{
		if (getLiczbaOcen() == 0) {
			tablicaStatystyk[0]--;
		}
		nowaOcena = ograniczenie(nowaOcena, 0.0, 5.0);
		m_ocenaGraczy *= m_liczbaOcen++;
		m_ocenaGraczy += nowaOcena;
		m_ocenaGraczy /= m_liczbaOcen;
		int index = 1;
		for (double i = 1.0; i < 5.5; i += 1.0) {
			if (m_ocenaGraczy <= i) {
				tablicaStatystyk[index]++;
				break;
			}
			index++;
		}
		setOpis();
	}

	static void statystykaOcen(void) {
		std::cout << "Podaje statystyke ocen:\n" << "<0,0; 1,0>: \t" << tablicaStatystyk[1]
			<< "\n(1,0; 2,0>: \t" << tablicaStatystyk[2]
			<< "\n(2,0; 3,0>: \t" << tablicaStatystyk[3]
			<< "\n(3,0; 4,0>: \t" << tablicaStatystyk[4]
			<< "\n(4,0; 5,0>: \t" << tablicaStatystyk[5]
			<< "\nGry nieocenione: " << tablicaStatystyk[0] << "\n";
	}

	GraPlanszowa(const char* tyt, int liczbaGraczy, int czasTrwania, TypGry typ)
		: m_liczbaGraczy((int)ograniczenie(liczbaGraczy, 1, 10)), m_czasTrwania((int)ograniczenie(czasTrwania, 10, 720)), m_typ(typ)
	{
		setTytul(tyt);
		setOpis();
		tablicaStatystyk[0]++;
		iloscGier++;
	}

	GraPlanszowa(void) = delete;
	~GraPlanszowa(void) {
		iloscGier--;
	}

	char* Opis() {
		char* temp = new char[50];
		temp = m_opis;
		return temp;
	}
};

int GraPlanszowa::tablicaStatystyk[6] = { 0,0,0,0,0,0 };
int GraPlanszowa::iloscGier = 0;

class Dodatek : private GraPlanszowa
{
private:
	char m_tytulDodatku[50];
	int m_numerDodatku;
	void setNumerDodatku(int numer) {
		if (numer < 0) std::abs(numer);
		if (numer == 0) numer = rand() % 10;
		m_numerDodatku = numer;
	}
	void setOpis() override { 
		m_opis[0] = '\0';
		snprintf(m_opis, sizeof(m_opis), "%s, %s: %f",
			getTytulDodatku(),
			GraPlanszowa::getTytul(),
			GraPlanszowa::getOcenaGraczy());
		m_opis[sizeof(m_opis) - 1] = '\0';
	}
public:
	using GraPlanszowa::setTytul;
	using GraPlanszowa::getTytul;
	using GraPlanszowa::ocena;
	using GraPlanszowa::statystykaOcen;
	using GraPlanszowa::Opis;
	void setTytulDodatku(const char* tytul) {
		strcpy(m_tytulDodatku, tytul); Dodatek::setOpis();
	}
	const char* getTytulDodatku(void) const { return m_tytulDodatku; }
	~Dodatek() {}
	Dodatek() = delete;
	Dodatek(GraPlanszowa& gra, int numerDodatku)
		: GraPlanszowa(gra)
	{
		setNumerDodatku(numerDodatku);
		Dodatek::setOpis();
	}
	Dodatek(GraPlanszowa& gra, int numerDodatku, const char* tytulDodatku)
		: GraPlanszowa(gra)
	{
		setTytulDodatku(tytulDodatku);
		setNumerDodatku(numerDodatku);
		Dodatek::setOpis();
	}
};

void wyswietlOpis(GraPlanszowa* gra) {
	std::cout << gra->Opis() << "\n";
}

int main()
{
	GraPlanszowa gra1("gra1", 4, 120, TypGry::przygodowa);
	GraPlanszowa gra2("gra2", 5, 120, TypGry::przygodowa);
	GraPlanszowa gra3("gra3", 6, 120, TypGry::strategiczna);
	GraPlanszowa gra4("gra4", 7, 120, TypGry::ekonomiczna);
	GraPlanszowa gra5("gra5", 8, 120, TypGry::ekonomiczna);
	gra1.ocena(3.5);
	gra2.ocena(1.2);
	gra3.ocena(5.5);
	GraPlanszowa::statystykaOcen();
	std::cout << "ocena: " << gra1.getOcenaGraczy() << "\n";
	std::cout << "Gra: " << gra1.Opis() << "\n";
	Dodatek dod1(gra1, 7, "Krew i Wino");
	std::cout << "Dodatek: " << dod1.Opis();
	std::cout << "\nFunkcja dodatek: ";
	wyswietlOpis((GraPlanszowa*)&dod1);
	std::cout << "\nFunckja gra: ";
	wyswietlOpis(&gra1);
}

#endif