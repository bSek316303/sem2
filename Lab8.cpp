#include "Wybor.h"

using namespace std;

/*
* Uwaga: Zadania kod rozwiazania zaania umieszczaæ pomiêdzy #ifdef a #endif.
*/

#ifdef Zad_8_1

constexpr int wielkoscFloty = 20;
enum class KatPJ {A1 = 0, A2 = 1, A = 2, B1 = 3, B = 4, C = 5, CE = 6};
enum class TypTowaru { plynny, kruchy };

class SamochodCiezarowy;

class Kierowca
{
private:
	int m_staz;
	KatPJ m_uprawnienie;
	SamochodCiezarowy* m_pojazd = nullptr;
public:
	void setUprawnienie(KatPJ i_upr);
	KatPJ getUprawnienie();
	int getStaz();
	void zwiekszStaz();

	void dodajPojazd(SamochodCiezarowy* s);

	void usunPojazd();

	Kierowca(KatPJ uprawnienie);

	friend SamochodCiezarowy;
	friend std::ostream& operator<<(std::ostream& str, const Kierowca& kierowca);
};

class SamochodCiezarowy
{
private:
	double m_predkosc;
	char m_numerRej[8];
	double m_pojemnosc;
	TypTowaru m_typ;
	Kierowca* m_kierowca = nullptr;

	void setPojemnosc(double i_poj) { m_pojemnosc = (i_poj > 1000) ? i_poj : 1000; }
	void setPredkosc(double i_pred) { m_predkosc = (i_pred > 160) ? i_pred : 160; }

public:
	void setTyp(TypTowaru i_typ);
	void setNumerRej(const char* i_num);

	TypTowaru getTyp();
	const char* getNumerRej();
	double getPredkosc();
	double getPojemnosc();
	Kierowca* getKierowca() const;

	void dodajKierowce(Kierowca* k);
	
	void usunKierowce();

	SamochodCiezarowy(double i_pred, double i_poj, TypTowaru i_typ, const char* i_num);
	friend Kierowca;
};

class Flota {
private:
	SamochodCiezarowy* m_SamochodyFloty[wielkoscFloty] = {};
	int m_licznikFloty;
	int ZnajdzIndeks(SamochodCiezarowy* s) {
		for (int i = 0; i < m_licznikFloty; i++)
			if (m_SamochodyFloty[i] == s) return i;
		return -1;
	}
public:
	int getLiczaPojazdow() const { return m_licznikFloty; }
	int getLiczbaMiejscWeFlocie() const { return wielkoscFloty - m_licznikFloty; }

	void dodajPojazd(SamochodCiezarowy* s) { 
		if (ZnajdzIndeks(s) == -1) m_SamochodyFloty[m_licznikFloty++] = s;
	}
	void usunPojazd(SamochodCiezarowy* s) {
		int indeks = ZnajdzIndeks(s);
		if (indeks != -1) {
			m_licznikFloty--;
			m_SamochodyFloty[indeks] = m_SamochodyFloty[m_licznikFloty];
			m_SamochodyFloty[m_licznikFloty] = nullptr;
		}
	}

	friend std::ostream& operator<<(std::ostream& str, const Flota& flota);

	Flota() { m_licznikFloty = 0; }
};

void Kierowca::setUprawnienie(KatPJ i_upr) { m_uprawnienie = i_upr; }
KatPJ Kierowca::getUprawnienie() { return m_uprawnienie; }
int Kierowca::getStaz() { return m_staz; }
void Kierowca::zwiekszStaz() { m_staz++; }

void Kierowca::dodajPojazd(SamochodCiezarowy* s) {
	if (getUprawnienie() != KatPJ::CE && getUprawnienie() != KatPJ::C) throw std::logic_error("Blad logiczny!\n");

	if (m_pojazd != nullptr) {
		m_pojazd->m_kierowca = nullptr;
		m_pojazd = nullptr;
	}
	if (s->m_kierowca != nullptr) {
		s->m_kierowca->usunPojazd();
	}
	m_pojazd = s;
}

void Kierowca::usunPojazd() {
	m_pojazd->m_kierowca = nullptr;
	m_pojazd = nullptr;
}

Kierowca::Kierowca(KatPJ uprawnienie)
{
	m_staz = 0;
	setUprawnienie(uprawnienie);
}

void SamochodCiezarowy::setTyp(TypTowaru i_typ) { m_typ = i_typ; }
void SamochodCiezarowy::setNumerRej(const char* i_num) { strncpy(m_numerRej, i_num, 8); }

TypTowaru SamochodCiezarowy::getTyp() { return m_typ; }
const char* SamochodCiezarowy::getNumerRej() { return m_numerRej; }
double SamochodCiezarowy::getPredkosc() { return m_predkosc; }
double SamochodCiezarowy::getPojemnosc() { return m_pojemnosc; }
Kierowca* SamochodCiezarowy::getKierowca() const {
	if (m_kierowca == nullptr) {
		std::cerr << "Nie ma kierowcy!\n";
		return nullptr;
	}
	return m_kierowca;
}

void SamochodCiezarowy::dodajKierowce(Kierowca* k) {
	if (k->getUprawnienie() != KatPJ::CE || k->getUprawnienie() != KatPJ::C) throw std::logic_error("Blad logiczny!\n");
	if (m_kierowca != nullptr) {
		m_kierowca->m_pojazd = nullptr;
	}
	if (k->m_pojazd != nullptr) {
		k->m_pojazd->usunKierowce();
	}
	m_kierowca = k;
}

void SamochodCiezarowy::usunKierowce() {
	m_kierowca->m_pojazd = nullptr;
	m_kierowca = nullptr;
}

SamochodCiezarowy::SamochodCiezarowy(double i_pred, double i_poj, TypTowaru i_typ, const char* i_num)
{
	setPredkosc(i_pred);
	setPojemnosc(i_poj);
	setNumerRej(i_num);
}

std::ostream& operator<<(std::ostream& str, const Flota& flota)
{
	for (int i = 0; i < flota.m_licznikFloty; i++) {
		str << "samochod (" << i + 1 << ") numer rejestracyjny: " << flota.m_SamochodyFloty[i]->getNumerRej()
			<< " pojemnosc: " << flota.m_SamochodyFloty[i]->getPojemnosc() << "\n";
	}
	return str;
}

std::ostream& operator<<(std::ostream& str, const Kierowca& kierowca)
{
	const char* const kategoriePJ[7] = { "A1"," A2", "A", "B1", "B", "C", "CE" };
	if (kierowca.m_pojazd != nullptr) {
		str << "Staz: " << kierowca.m_staz << " kategoria prawa jazdy: "  << kategoriePJ[(int)kierowca.m_uprawnienie]
			<< " pojazd numer rejestracyjny: " << kierowca.m_pojazd->getNumerRej() << " pojemnosc: " << kierowca.m_pojazd->getPojemnosc() << "\n";
	}
	else {
		str << "Staz: " << kierowca.m_staz << " kategoria prawa jazdy: " << kategoriePJ[(int)kierowca.m_uprawnienie] << "\n";
	}
	return str;
}

int main()
{
	SamochodCiezarowy samochod1(80, 2000, TypTowaru::kruchy, "WW 758DT");
	SamochodCiezarowy samochod2(90, 3000, TypTowaru::plynny, "WW 322DE");
	SamochodCiezarowy samochod3(85, 2500, TypTowaru::kruchy, "WW 547WP");
	Flota flota1;
	flota1.dodajPojazd(&samochod1);
	flota1.dodajPojazd(&samochod2);
	flota1.dodajPojazd(&samochod3);
	std::cout << flota1;
	Kierowca kubica(KatPJ::C);
	Kierowca alonso(KatPJ::C);
	std::cout << kubica;
	kubica.dodajPojazd(&samochod1);
	std::cout << kubica;
	kubica.dodajPojazd(&samochod2);
	std::cout << samochod1.getKierowca() << "\n";
	std::cout << kubica;
	kubica.usunPojazd();
	std::cout << samochod2.getKierowca() << "\n";
	std::cout << kubica;
}

#endif

#ifdef Zad_8_2

class Osoba {

};

class ZamekCyfrowy {
private:
	Osoba* m_osobyMajaceDostep[3] = {};
	int m_licznikOsob = 0;
public:
	int getLicznikOsob() const {
		return m_licznikOsob;
	}
	bool czyMaDostep(Osoba* os) {
		for (int i = 0; i < m_licznikOsob; i++)
			if (os == m_osobyMajaceDostep[i])
				return true;
		return false;
	}

	void dodajOsobe(Osoba* os) {
		if (m_licznikOsob == 3) {
			std::cout << "Nie ma juz miejsc na osoby!\n";
			return;
		}

		for(int i = 0; i < m_licznikOsob; i++)
			if (m_osobyMajaceDostep[i] == os) {
				std::cout << "Osoba juz ma dostep!\n";
				return;
			}

		m_osobyMajaceDostep[m_licznikOsob] = os;
		m_licznikOsob++;
	}
	void usunOsobe(Osoba* os) {
		for (int i = 0; i < 3; i++)
			if (m_osobyMajaceDostep[i] == os) {
				m_licznikOsob--;
				m_osobyMajaceDostep[m_licznikOsob] = m_osobyMajaceDostep[i];
				m_osobyMajaceDostep[m_licznikOsob] = nullptr;
			}
	}

	ZamekCyfrowy(Osoba* os1 = nullptr, Osoba* os2 = nullptr, Osoba* os3 = nullptr) {
		if (os1 == nullptr) { 
			return; 
		}
		else if (os2 == nullptr) {
			dodajOsobe(os1);
		}
		else if (os3 == nullptr) {
			dodajOsobe(os1);
			dodajOsobe(os2);
		}
		else {
			dodajOsobe(os1);
			dodajOsobe(os2);
			dodajOsobe(os3);
		}
	}
};

class Sejf {
private:
	char m_szyfr[20];
	ZamekCyfrowy m_zamek;
	int m_gotowka;
	bool czySzyfrSieZgadza(const char* szyfr) {
		for (int i = 0; i < std::strlen(szyfr); i++) {
			if (m_szyfr[i] != szyfr[i]) return false;
		}
		return true;
	}
	void wsadzGotowke(int gotowka) {
		m_gotowka = gotowka;
	}
public:
	void otworzSejf(Osoba* os, const char* szyfr = nullptr) {
		if (m_zamek.getLicznikOsob() == 0) {
			if (czySzyfrSieZgadza(szyfr)) {
				std::cout << "Sejf otwarty ilosc gotowki w srodku: " << m_gotowka << "\n";
				return;
			}
		}
		else {
			if (m_zamek.czyMaDostep(os)) {
				if (czySzyfrSieZgadza(szyfr)) {
					std::cout << "Sejf otwarty ilosc gotowki w srodku: " << m_gotowka << "\n";
					return;
				}
			}
			else std::cout << "Nie udalo sie otworzyc sejfu!\n";
		}
	}

	void dodajOsobe(Osoba* os) {
		m_zamek.dodajOsobe(os);
	}
	void usunOsobe(Osoba* os) {
		m_zamek.usunOsobe(os);
	}
	bool czyOsobaMaDostep(Osoba* os) {
		return (m_zamek.czyMaDostep(os));
	}

	Sejf(const char* szyfr, int gotowka, Osoba* os1 = nullptr, Osoba* os2 = nullptr, Osoba* os3 = nullptr)
	{
		std::strncpy(m_szyfr, szyfr, 20);
		m_zamek = ZamekCyfrowy(os1, os2, os3);
		wsadzGotowke(gotowka);
	}
};

class ZasobyWrazliwe {
	Sejf* m_sejfy[10];
	int m_licznikSejfow;
	int znajdzIndeksSejfu(Sejf* sejf) {
		for (int i = 0; i < m_licznikSejfow; i++) {
			if (m_sejfy[i] == sejf) return i;
		}
		return -1;
	}
public:
	void dodajSejf(Sejf* sejf) {
		if (m_licznikSejfow == 10) {
			std::cout << "Maksymalna liczba sejfow!\n";
			return;
		}
		m_sejfy[m_licznikSejfow++] = sejf;
	}
	void usunSejf(Sejf* sejf) {
		int indeks = znajdzIndeksSejfu(sejf);
		if (indeks != -1) {
			m_licznikSejfow--;
			m_sejfy[indeks] = m_sejfy[m_licznikSejfow];
			m_sejfy[m_licznikSejfow] = nullptr;
		}
	}

	void dodajOsobeDoSejfu(Osoba* os, Sejf* sejf){
		int indeks = znajdzIndeksSejfu(sejf);
		if (indeks != -1) {
			m_sejfy[indeks]->dodajOsobe(os);
		}
	}
	void usunDostepDoSejfu(Osoba* os, Sejf* sejf) {
		int indeks = znajdzIndeksSejfu(sejf);
		if (indeks != -1) {
			m_sejfy[indeks]->dodajOsobe(os);
		}
	}

	int doIluSejfowMaDostep(Osoba* os) {
		int wynik = 0;
		for (int i = 0; i < m_licznikSejfow; i++) {
			if (m_sejfy[i]->czyOsobaMaDostep(os)) wynik++;
		}
		return wynik;
	}

	ZasobyWrazliwe(Sejf* sejfy, int liczbaSejfow) {
		if (liczbaSejfow > 10) liczbaSejfow = 10;
		m_licznikSejfow = liczbaSejfow;
		for (int i = 0; i < liczbaSejfow; i++) {
			m_sejfy[i] = &sejfy[i];
		}
	}
};

int main()
{
	Osoba Bartek;
	Osoba Marcin;
	Osoba Pawel;
	Osoba Andrzej;
	Sejf sejf("WWAA22", 20000, &Bartek, &Marcin);
	sejf.otworzSejf(&Bartek, "WWAA22");
	sejf.otworzSejf(&Andrzej, "WWAA22");
	sejf.dodajOsobe(&Pawel);
	sejf.dodajOsobe(&Andrzej);
	sejf.usunOsobe(&Pawel);
	sejf.dodajOsobe(&Andrzej);
	sejf.otworzSejf(&Pawel, "WWAA22");
	sejf.otworzSejf(&Andrzej, "WWAA22");
}

#endif

#ifdef Zad_8_3

struct klasyPostaci {
	int footmans;
	int archers;
	int rangers;
};

class Fighter {
protected:
	int m_health;
	int m_attackStrength;
	int setValue(int val) { return (val >= 0) ? val : 0; }
public:
	void setHealth(int val) {
		m_health = setValue(val);
	}
	void setAttackStrength(int val) {
		m_attackStrength = setValue(val);
	}
	int getHealth() const { return m_health; }
	int getAttackStrength() const { return m_attackStrength; }
	Fighter(int hlth, int attStr) {
		setHealth(hlth);
		setAttackStrength(attStr);
	}
	virtual int getRange() const { return -1; }
	virtual int getArmor() const { return -1; }
	virtual ~Fighter() {};
};

class Archer : virtual public Fighter
{
	int m_range;
public:
	Archer(int hlth, int attStr, int rng)
		: Fighter(hlth, attStr)
	{
		m_range = setValue(rng);
	}
	
	int getRange() const override { return m_range; }
	//Setery nie s¹ konieczne
};

class Footman : virtual public Fighter
{
	int m_armor;
public:
	Footman(int hlth, int attStr, int arm)
		: Fighter(hlth, attStr)
	{
		m_armor = setValue(arm);
	}
	int getArmor() const override { return m_armor; }
	//Setery nie s¹ konieczne
};

class Ranger : public Archer, public Footman 
{
public:
	Ranger(int hlth, int attStr, int rng, int arm)
		: Fighter(hlth, attStr), Archer(hlth, attStr, rng), Footman(hlth, attStr, arm)
	{
		
	}
};

klasyPostaci ileRoznychPostaci(Fighter** TablicaFighterow, int arrSize) {
	klasyPostaci wynik = { 0,0,0 };
	for (int i = 0; i < arrSize; i++) {
		if (&TablicaFighterow[i] == nullptr) continue;
		if (TablicaFighterow[i]->getArmor() == -1) {
			wynik.archers += 1;
		} else if (TablicaFighterow[i]->getRange() == -1) {
			wynik.footmans += 1;
		}
		else {
			wynik.rangers += 1;
		}
	}
	return wynik;
}

int main()
{
	Ranger ranger1(100, 15, 7, 5);
	Ranger ranger2(150, 10, 5, 7);
	Archer archer1(70, 20, 10);
	Archer archer2(80, 18, 14);
	Archer archer3(30, 25, 20);
	Footman footman1(200, 10, 30);
	Footman footman2(250, 8, 40);
	Footman footman3(300, 5, 20);
	Fighter* kompania[8] = {&ranger1, &ranger2, &archer1, &archer2, &archer3, &footman1, &footman2, &footman3};
	std::cout << "Liczebnosc roznych klas postaci:\nFootmen: " << ileRoznychPostaci(kompania, 8).footmans <<
		"\nArchers: " << ileRoznychPostaci(kompania, 8).archers << "\nRangers: " << ileRoznychPostaci(kompania, 8).rangers << "\n";
}

#endif