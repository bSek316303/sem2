#include "Wybor.h"
#include <ctime>

using namespace std;

/*
* Uwaga: Zadania kod rozwiazania zaania umieszczaæ pomiêdzy #ifdef a #endif.
*/

#ifdef Zad_5_1

enum class availability {
	over_the_counter,
	on_prescription,
	unavailable
};

class drug
{
private:
	char m_name[50];
	double m_price;
	availability m_availability; 
	drug* m_alternative;
public:
	void setName(const char name[]) {
		strcpy(m_name, name);
	}
	void setPrice(double price) {
		m_price = (price < 4.99) ? 4.99 : price;
	}
	void setAvailability(availability availability) {
		m_availability = availability;
	}
	void setAlternative(drug* alternative) {
		m_alternative = alternative;
	}

	char* getName(void) {
		return m_name;
	}
	double getPrice(void) {
		return (m_availability == availability::on_prescription) ? m_price * 0.5 : m_price;
	}
	availability getAvailability(void) {
		return m_availability;
	}
	char* getAlternative(void) {
		return m_alternative->m_name;
	}

	drug* getIsCheaper(double percent) {
		percent /= 100;
		return (m_price * percent < m_alternative->m_price) ? this : m_alternative;
	}
};

int main()
{
	drug paracetamol;
	paracetamol.setPrice(1.3);
	drug aspirin;
	aspirin.setName("aspirin");
	aspirin.setPrice(3.05);
	aspirin.setAvailability(availability::on_prescription);
	aspirin.setAlternative(&paracetamol);
	std::cout << "co tansze? " << aspirin.getIsCheaper(30);
}

#endif

#ifdef Zad_5_2

int GCD(int a, int b) {
	if (a % b == 0) return b;
	int divide = b;
	int rest = a % b;
	int remember = 0;
	while (rest != 0) {
		remember = divide;
		divide = rest;
		rest = remember % rest;
	}
	return divide;
}

class common_fraction 
{
private:
	int m_numerator;
	int m_denominator;
public:
	void setNumerator(int n) {
		m_numerator = n;
	}
	void setDenominator(int d) {
		if (d <= 0) return;
		m_denominator = d;
	}
	void setFraction(int num, int den) {
		if (den <= 0) return;
		setNumerator(num);
		setDenominator(den);
	}
	int getNumerator(void) { return m_numerator; }
	int getDenominator(void) { return m_denominator; }
	double getFraction(void) { return (double)m_numerator / (double)m_denominator; }
	void roundFraction(double fraction, int accuracy = 2) { 
		if (std::round(fraction) == fraction) {
			m_numerator = fraction;
			m_denominator = 1;
		}
		double scaledFraction = fraction * std::pow(10, accuracy);
		m_numerator = std::round(scaledFraction);
		m_denominator = std::pow(10, accuracy);
		while (m_numerator % 10 == 0) {
			m_numerator /= 10;
			m_denominator /= 10;
		}
	}
	void displayFraction() {
		int wholes = m_numerator / m_denominator;
		std::cout << "fraction: " << wholes << " , "
			<< (double)(m_numerator - (wholes * m_denominator)) << "\n";
	}
	double multiplyFractions(double frac) {
		return (double)m_numerator / (double)m_denominator * frac;
	}
	void simplestFormOfFraction() {
		m_numerator /= GCD(m_numerator, m_denominator);
		m_denominator /= GCD(m_numerator, m_denominator);
	}
	void changeDenominator(int new_denominator) {
		double multipler = (double)new_denominator / (double)m_denominator;
		double denominator = m_denominator * multipler;
		double numerator = m_numerator * multipler;
		int tries = 0;
		while (std::round(numerator) != numerator || tries < 5) { // proba zaokraglenia
			tries++;
			numerator *= 10;
			denominator *= 10;
		}
		m_numerator = numerator;
		m_denominator = denominator;
	}
	void addFractions(int numerator, int denominator) {
		if (m_denominator == denominator) {
			m_numerator += numerator;
			return;
		}
		m_numerator *= denominator;
		numerator *= m_denominator;
		m_numerator += numerator;
		m_denominator *= denominator;
	}	
};


int main()
{
	common_fraction fraction;
	fraction.setNumerator(10);
	fraction.setDenominator(3);
	std::cout << "ulamek: " << fraction.getFraction() << "\n";
	fraction.roundFraction(3.5, 3);
	std::cout << fraction.multiplyFractions(2.5) << std::endl;
	fraction.displayFraction();
}

#endif

#ifdef Zad_5_3
enum class hoursNames{ lecture = 0, exercises = 1, labolatory = 2, project = 3};
struct hours {
	int lecture;
	int exercises;
	int labolatory;
	int project;
};

struct teacher {
	char name[50];
	char surname[50];
};

class Subject {
private:
	char m_name[50];
	teacher* m_teacher;
	hours m_hours;
	int m_ects;
public:
	void setName(const char name[]) {
		if (strlen(name) == 0) {
			std::cout << "Nie podano nazwy!" << "\n";
			return;
		}
		if (strlen(name) > 50) {
			std::cout << "Podano za dluga nazwe!" << "\n";
			return;
		}
		strcpy(m_name, name);
	}
	void setTeacher(teacher* t) {
		if (t == nullptr) return;
		m_teacher = t;
	}
	void setHours(int hours, hoursNames h) {
		if (hours < 0) {
			std::cout << "Podano bledna wartosc. wartosci nie zostaly przypisane" << "\n";
			return;
		}
		if (hours % 15 != 0) {
			std::cout << "Podano bledna liczbe godzin. Zaokraglam liczbe godzin do podzielnej przez 15" << "\n";
			hours -= (hours % 15);
		}
		switch (h) {
		case hoursNames::lecture: m_hours.lecture = hours; break;
		case hoursNames::exercises: m_hours.exercises = hours; break;
		case hoursNames::labolatory: m_hours.labolatory = hours; break;
		case hoursNames::project: m_hours.project = hours; break;
		}
	}
	void setEcts(int ects) {
		if (ects < 0) ects = 0;
		if (ects > 10) ects = 10;
		m_ects = ects;
	}
	Subject() {
		m_name[0] = '\0';
		m_teacher = nullptr;
		m_hours = { 0, 0, 0, 0 };
		m_ects = 0;
	}
	Subject(const char name[], teacher* t, int lecture, int exercises, int lab, int proj, int ects) {
		setName(name);
		setTeacher(t);
		setHours(lecture, hoursNames::lecture);
		setHours(exercises, hoursNames::exercises);
		setHours(lab, hoursNames::labolatory);
		setHours(proj, hoursNames::project);
		setEcts(ects);
	}
	char* getName(void) {
		return m_name;
	}
	teacher* getTeacher(void) {
		return m_teacher;
	}
	int getHours(hoursNames h) {
		switch (h) {
		case hoursNames::lecture: return m_hours.lecture;
		case hoursNames::exercises: return m_hours.exercises;
		case hoursNames::labolatory: return m_hours.labolatory;
		case hoursNames::project: return m_hours.project;
		}
	}
	int getEcts() { return m_ects; }
	int calculateHomework(void) {
		int hoursPerEcts = m_ects * 30;
		int hoursOnCollege = m_hours.exercises + m_hours.labolatory + m_hours.lecture + m_hours.project;
		if (hoursPerEcts - hoursOnCollege > 0) {
			std::cout << "Student musi spedzic na uczelni: " << hoursPerEcts - hoursOnCollege << " godzin!" << "\n";
			return hoursPerEcts - hoursOnCollege;
		}
		else {
			std::cout << "Student nie potrzebuje dodatkowej pracy w domu!" << "\n";
			return 0;
		}
	}
};

void testName1() {
	try {
		Subject test;
		test.setName("Test");
		test.setName("");
		if (strcmp(test.getName(), "Test") == 0)
			std::cerr << "OK!\n";
		else
			std::cerr << "FAIL!\n";
	}
	catch (...) {
		std::cerr << "INTERRUPTED\n";
	}
}

void testName2() {
	try {
		Subject test;
		test.setName("Test");
		test.setName("aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa");
		if (std::strcmp(test.getName(), "Test") == 0)
			std::cerr << "OK!\n";
		else
			std::cerr << "FAIL!\n";
	}
	catch (...) {
		std::cerr << "INTERRUPTED\n";
	}
}

void testHours1() {
	try {
		Subject test;
		test.setHours(35, hoursNames::exercises);
		if (test.getHours(hoursNames::exercises) == 30)
			std::cerr << "OK!\n";
		else 
			std::cerr << "FAIL!\n";
	}
	catch (...) {
		std::cerr << "INTERRUPTED\n";
	}
}

void testHours2() {
	try {
		Subject test;
		test.setHours(-15, hoursNames::exercises);
		if (test.getHours(hoursNames::exercises) == 0)
			std::cerr << "OK!\n";
		else
			std::cerr << "FAIL!\n";
	}
	catch (...) {
		std::cerr << "INTERRUPTED\n";
	}
}

void testEcts1() {
	try {
		Subject test;
		test.setHours(-15, hoursNames::exercises);
		if (test.getHours(hoursNames::exercises) == 0)
			std::cerr << "OK!\n";
		else
			std::cerr << "FAIL!\n";
	}
	catch (...) {
		std::cerr << "INTERRUPTED\n";
	}
}

void testEcts2() {
	try {
		Subject test;
		test.setEcts(11);
		if (test.getEcts() == 10)
			std::cerr << "OK!\n";
		else
			std::cerr << "FAIL!\n";
	}
	catch (...) {
		std::cerr << "INTERRUPTED\n";
	}
}

int main()
{
	teacher LM = { "Lukasz", "Malinski" };
	teacher EA = { "Ernest", "Antolak" };
	Subject PK ("Programowanie komputerow" , &LM, 60, 0, 60, 15, 6);
	Subject TUC ("Teoria ukladow cyfrowych", &EA, 45, 0, 45, 0, 5);
	testName1();
	testName2();
	testHours1();
	testHours2();
	testEcts1();
	testEcts2();
}

#endif

#ifdef Zad_5_4

constexpr int screenWidth = 1920;
constexpr int screenHeight = 1080;

void pressed(void) {
	std::cout << "Przycisk klikniety!";
}

using ptr = void (*)();
struct dimensions { int width; int height; };
struct point { int x; int y; };

class button {
private:
	dimensions m_dimensions;
	point m_leftCorner;
	bool m_isActive = true;
	ptr m_pressed = pressed;
	char m_text[50];
	int m_text_size;

	bool checkDimensions(int x, int y) {
		if (x > screenWidth || y > screenHeight) {
			std::cerr << "Podano nieprawidlowe rozmiary!\n "; return false;
		}
		return true;
	}

public:
	void setDimensions(int width, int height) {
		if (!checkDimensions(width, height)) return;
		m_dimensions.width = width;
		m_dimensions.height = height;
	}
	void setLeftCorner(int x, int y) {
		if (!checkDimensions(x, y)) return;
		m_leftCorner.x = x;
		m_leftCorner.y = y;
	}
	void setIsActive(bool isActive) {
		if (m_pressed == nullptr) {
			m_isActive = false;
			return;
		}
		m_isActive = isActive;
	}
	void setFun(ptr ptr) { 
		if (ptr == nullptr) m_isActive = false;
		else m_isActive = true;
		m_pressed = ptr;
	}
	void setText(const char text[]) {
		if (std::strlen(text) > 50 || std::strlen(text) == 0) {
			std::cerr << "Podano nieprawidlowe rozmiary tekstu!\n";
		}
		strcpy(m_text, text);
	}
	void setTextSize(int text_size) {
		if (text_size > 50) {
			std::cerr << "Podano za duzy rozmiar tekstu!\n";
			return;
		}
		m_text_size = text_size;
	}
	void setButton(int width, int height, int x, int y, bool isActive, const char text[], int text_size) {
		setDimensions(width, height);
		setLeftCorner(x, y);
		setIsActive(isActive);
		setText(text);
		setTextSize(text_size);
	}

	int getWidth(void) const { return m_dimensions.width; }
	int getHeight(void) const { return m_dimensions.height; }
	point getLeftCorner(void) const { return m_leftCorner; }
	bool getIsActive(void) const { return m_isActive; }
	const char* getText(void) const { return m_text; }
	int getTextSize(void) const { return m_text_size; }

	void clicked() {
		if (m_isActive) m_pressed();
	}
};

void display() {
	std::cout << "Komunikat!\n";
}

int main() {
	button button1;
	button1.setButton(150, 100, 30, 50, true, "przycisk!", 20);
	button1.setFun(display);
	button1.clicked();
}

#endif

#ifdef Zad_5_5
enum class interval { closed, opened };
class numberGenerator {
private:
	double m_lastResults[3];
	double m_leftBorder;
	double m_rightBorder;
	interval m_leftStatus = interval::closed;
	interval m_rightStatus = interval::closed;
public: 
	bool isRepeated(double num) {
		for (int i = 0; i < 3; i++)
			if (num == m_lastResults[i])
				return true;
		return false;
	}

	void setLeftBorder(double value) {
		m_leftBorder = value;
	}

	void setRightBorder(double value) {
		m_rightBorder = value;
	}

	double getLeftBorder(void) const { return m_leftBorder; }
	double getRightBorder(void) const { return m_rightBorder; }

	void setBorders(double left, double right) {
		setLeftBorder(left);
		setRightBorder(right);
	}

	void setLeftStatus(interval interval) {
		m_leftStatus = interval;
	}

	void setRightStatus(interval interval) {
		m_rightStatus = interval;
	}

	void setStatus(interval left, interval right) {
		setLeftStatus(left);
		setRightStatus(right);
	}

	interval getLeftStatus(void) const { return m_leftStatus; }
	interval getRightStatus(void) const { return m_rightStatus; }

	int randomIntegerNumber(int begin = INT_MIN, int end = INT_MAX) {
		if (begin == end || begin > end) {
			std::cout << "Podano b³êdne wartoœci granic. Podana liczba bêdzie z przedzia³u podstawowego! \n";
			begin = INT_MIN;
			end = INT_MAX;
		}
		int result = begin + rand() % (end - begin + 1);
		if (!isRepeated)
			return result;
		else return randomIntegerNumber(begin, end);
	}

	double randomComplexNumber() {
		int result;
		if (getLeftStatus() == interval::closed && getRightStatus() == interval::closed)
			result = getLeftBorder() + ((double)rand() / RAND_MAX) * (getLeftBorder() - getRightBorder());
		else if (getLeftStatus() == interval::closed && getRightStatus() == interval::opened)
			result = getLeftBorder() + ((double)rand() / RAND_MAX + 1) * (getLeftBorder() - getRightBorder());
		else if (getLeftStatus() == interval::opened && getRightStatus() == interval::closed)
			result = getLeftBorder() + ( ( (double)rand() + 1.0 ) / RAND_MAX + 1) * (getLeftBorder() - getRightBorder());
		else 
			result = getLeftBorder() + ( ( (double)rand() + 1 ) / RAND_MAX + 2) * (getLeftBorder() - getRightBorder());
		if (!isRepeated) return result;
		else return randomComplexNumber();

	}

	int setGrain(int grain = time(0)) {
		srand(grain);
	}
};

int main() {
	numberGenerator generator;
	for (int i = 0; i < 50; i++) {
		std::cout << "proba: " << i << " : " << generator.randomIntegerNumber(2, 7) << "\n";
	}
	generator.setRightBorder(-5.5);
	generator.setLeftBorder(3.2);
	generator.setLeftStatus(interval::closed);
	generator.setRightStatus(interval::opened);
	for (int i = 0; i < 100; i++) {
		std::cout << "proba: " << i << " : " << generator.randomComplexNumber() << "\n";
	}
}

#endif

#ifdef Zad_5_6

namespace structs { // dodalem namespace z tej racji ze time to jakas funckja biblioteczna i dla czytelnosci kodu zamiast zmieniac nazwe time stworzylem przestrzen nazw
    class Author {
	private:
		char m_name[30];
		char m_surname[50];
	public:
		void setName(const char name[]) {
			assert(std::strlen(name) <= 30);
			std::strcpy(m_name, name);
		}
		void setSurname(const char surname[]) {
			assert(std::strlen(surname) <= 50);
			std::strcpy(m_surname, surname);
		}
		const char* getName(void) const { return m_name; }
		const char* getSurname(void) const { return m_surname; }
	};
	struct dimensions { int width; int height; };
	struct date { int year; int month; int day; };
	struct time { int hour; int minute; };
}

bool isFromFuture(int day, int month, int year) {
	time_t now = time(nullptr);
	tm* localTime = localtime(&now);

	if (year > 1900 + localTime->tm_year) {
		std::cerr << "Podano date z przyszlosci!\n";
		return true;
	}
	else if (year == 1900 + localTime->tm_year && month > localTime->tm_mon + 1) {
		std::cerr << "Podano date z przyszlosci!\n";
		return true;
	}
	else if (year == 1900 + localTime->tm_year && month == localTime->tm_mon + 1 && day > localTime->tm_mday) {
		std::cerr << "Podano date z przyszlosci!\n";
		return true;
	}
	return false;
}

bool isDateCorrect(int day, int month, int year) {
	if (month < 1 || month > 12) { std::cerr << "Podano nieprawidlowa date!\n"; return false; }
	if (day < 1) { std::cerr << "Podano nieprawidlowa date!\n"; return false; }
	if (month == 1 || month == 3 || month == 5 || month == 7 || month == 8 || month == 10 || month == 12) {
		if (day > 31)
			std::cerr << "Podano nieprawidlowa date!\n"; return false;
	} else if (month == 2) {
		if (year % 4 == 0) {
			if (day > 29) {
				std::cerr << "Podano nieprawidlowa date!\n"; return false;
			}
		} else if (day > 28) {
			std::cerr << "Podano nieprawidlowa date!\n"; return false;
		}
	} else if (day > 30) {
		std::cerr << "Podano nieprawidlowa date!\n"; return false;
	}
	return true;
}

class Photography {
private:
	structs::Author* m_author;
	structs::dimensions m_dimensions;
	structs::date m_date;
	structs::time m_time;
public:
	void setAuthor(structs::Author* author) { 
		if (author == nullptr) return;
		m_author = author;
	}
	void setDimensions(int x, int y) {
		if (x < 0) throw x;
		if (y < 0) throw y;
		m_dimensions.width = x;
		m_dimensions.height = y;
	}
	void setDate(int day, int month, int year) {
		if (!isDateCorrect(day, month, year)) return;
		if (isFromFuture(day, month, year)) return;

		m_date.year = year;
		m_date.month = month;
		m_date.day = day;
	}
	void setTime(int hours, int minutes) {
		if (hours < 0 || hours > 24 || minutes < 0 || minutes > 60) {
			std::cerr << "Podano nieprawidlowy czas!\n"; return;
		}
		m_time.hour = hours;
		m_time.minute = minutes;
	}
	const char* getAuthName(void) const { 
		return m_author->getName();
	}
	const char* getAuthSurname(void) const {
		return m_author->getSurname();
	}
	int getWidth(void) const { return m_dimensions.width; }
	int getHeight(void) const { return m_dimensions.height; }
	structs::date getDate(void) const { return m_date; }
	structs::time getTime(void) const { return m_time; }

	double calculateMemoryForPhotography (int bits) const {
		if (bits != 8 && bits != 16 && bits != 24 && bits != 32) {
			std::cerr << "Podano zly rozmiar przechowywania bitow!\n"; return -1;
		}
		long double size = m_dimensions.width * m_dimensions.height * bits / 8;
		size += 720; // Miejsce na naglowek!
		size /= std::pow(10, 6);
		return size; 
	}
};

ostream& operator<<(ostream& str, const Photography& p) {
	structs::date dateDisplay = p.getDate();
	str << p.getAuthName() << " " << p.getAuthSurname() << ": " << p.getWidth() << "x" << p.getHeight() << " [" << p.getTime().hour << ":" << p.getTime().minute
		<< " " << dateDisplay.day << "/" << dateDisplay.month << "/" << dateDisplay.year << "] - " << p.calculateMemoryForPhotography(8) << " MB\n";
		return str;
}

int main() {
	Photography photo;
	structs::Author ACH;
	ACH.setName("Antoni");
	ACH.setSurname("Chemlawy");
	photo.setAuthor(&ACH);
	photo.setDate(24, 11, 1900);
	photo.setDimensions(1640, 1480);
	photo.setTime(16, 20);
	std::cout << photo;
}

#endif
