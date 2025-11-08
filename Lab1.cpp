#include "Wybor.h"

using namespace std;

/*
* Uwaga: Zadania kod rozwiazania zaania umieszczać pomiędzy #ifdef a #endif. 
*/
#ifdef Zad_1_1

#define RND_ZZ ((double)rand() / RAND_MAX)

struct Result {
	double minVal;
	double minArg;
	double start;
	double end;
};

ostream& operator<<(ostream& str, Result const& r)
{
	str << std::defaultfloat << "The minimum value of the quadratic function  in the range <"
		<< r.start << "; " << r.end << "> is for the x: " << r.minArg << " and equals: " << std::fixed << r.minVal << std::endl;
	return str;
}

Result quadraticFunctionMinimum(double a, double b, double c, const double start, const double end) {
	assert(start < end);
	if (std::abs(a) < 1e-6) throw a;
	if (a < 0) {
		return (a * start * start + b * start + c < a * end * end + b * end + c)
			? Result{ a * start * start + b * start + c, start, start, end } : Result{ a * end * end + b * end + c, end, start, end };
	}
	int n = 0;
	double x = start + RND_ZZ * (end - start);;
	double y = 0.0;
	double minVal = a * x * x + b * x + c;
	double minArg = 0.0;
	int iterations = 0;
	int check = 0;
	double tab[2][3] = { 0, 0, 0, 0, 0, 0 };
	double startNarrowed = start;
	double endNarrowed = end;
	for (int i = 0; i < 10000; i++) {
		x = startNarrowed + RND_ZZ * (endNarrowed - startNarrowed);
		y = a * x * x + b * x + c;
		if (y < minVal) {
			minVal = y;
			minArg = x;
			n = 0;


			tab[0][check] = x;
			tab[1][check] = y;
			check++;
			if (check == 2) {
				check = 0;

				for (int i = 0; i < 2; i++) {
					for (int j = i + 1; j < 3; j++) {
						if (tab[0][i] > tab[0][j]) {
							std::swap(tab[0][i], tab[0][j]);
							std::swap(tab[1][i], tab[1][j]);
						}
					}
				}
				if (tab[1][0] > tab[1][1] && tab[1][1] < tab[1][2]) {
					startNarrowed = tab[0][0];
					endNarrowed = tab[0][2];
				}
				else if (tab[1][0] < tab[1][1] && tab[1][1] < tab[1][2]) {
					endNarrowed = tab[0][2];
				}
				else if (tab[1][0] > tab[1][1] && tab[1][1] > tab[1][2]) {
					startNarrowed = tab[0][0];
				}

			}
		}
		else {
			n++;
			if (n == 500)
				break;
		}
	}
	return { minVal, minArg, start, end };
}

int main() {
	srand(time(0));
	std::cout << quadraticFunctionMinimum(1, 2, 1, -5, 5);
	std::cout << quadraticFunctionMinimum(1, 2, 1, -5, 5);
	std::cout << quadraticFunctionMinimum(1, 2, 1, -5, 5);
	std::cout << quadraticFunctionMinimum(1, 2, 1, -5, 5);
	std::cout << quadraticFunctionMinimum(1, 2, 1, -6, 2);
	std::cout << quadraticFunctionMinimum(1, 2, 1, 0, 5);
}

#endif

#ifdef Zad_1_2

double epsilon = 1e-6;
using ptr = double (*)(double);
using text = char[5];

double Integral(double start, double end, const double epsilon, ptr MathFunPtr) {
	if (start <= 0.0 || end <= 0.0) throw std::invalid_argument("");
	if (start > end) return -1;
	int vertex_count = 10;
	double H = 0;
	double integral = 0.0;
	double integral_cmp = 0.0;
	do {
		vertex_count *= 2;
		integral_cmp = integral;
		integral = 0.0;
		H = (end - start) / (vertex_count - 1);
		for (int pkt = 0; pkt < vertex_count - 1; pkt++) {
			integral += (MathFunPtr(start + pkt * H) + MathFunPtr(start + (pkt + 1) * H));
		}
		integral *= H / 2.0;
	} while (std::abs(integral - integral_cmp) > epsilon);
	return integral;
}

struct funNames {
	text name;
};

int main() {
	//wartości całek wzięte ze strony www.wolframaplha.com
	srand(time(0));
	ptr MathFunPtr[] = {std::sin, std::cos, std::cbrt, std::log, std::sqrt};
	funNames funNames[] = { "sin", "cos", "cbrt", "log", "sqrt"};
	double start = 0, end = 0;
	std::cout << "Podaj poczatek przedzialu calkowania: \n";
	cin >> start;
	std::cout << "Podaj koniec przedzialu calkowania: \n";
	cin >> end;
	for (int i = 5; i > 0; i--) {
		int index = std::rand() % i;
		std::cout << "Calka z " << funNames[index].name << ": " << Integral(start, end, epsilon, MathFunPtr[index]) << std::endl;
		std::swap(MathFunPtr[index], MathFunPtr[i - 1]);
		std::swap(funNames[index], funNames[i - 1]);
	}
}

#endif

#ifdef Zad_1_3

double root(double x, int n) {
	if (n <= 0) throw n;
	if (x <= 0.0) throw x;
	double root = x;
	double root_cmp = 0.0;
	do {
		root_cmp = root;
		root = (1.0 / n) * ((n - 1) * root_cmp + (x / (pow(root_cmp, (n - 1)))));
	} while (abs(root - root_cmp) > 1e-3);
	return root;
}

void rootTest1() {
	try {
		if (abs(root(27.0, 3) - pow(27.0, 1.0 / 3.0)) <= 1e-6)
			std::cout << "OK!" << std::endl;
		else
			std::cout << "FAIL!" << std::endl;
	}
	catch (int n) {
		std::cout << "INTERRUPTED! (n < 0)!" << std::endl;
	}
	catch (double x) {
		std::cout << "INTERRUPTED! (x < 0)!" << std::endl;
	}
	catch (...) {
		std::cout << "INTERRUPTED!" << std::endl;
	}
}

void rootTest2() {
	try {
		if (root(-1.0, 1))
			std::cout << "FAIL!" << std::endl;
	}
	catch (int n) {
		std::cout << "FAIL!" << std::endl;
	}
	catch (double x) {
		std::cout << "OK!" << std::endl;
	}
	catch (...) {
		std::cout << "FAIL!" << std::endl;
	}
}

void rootTest3() {
	try {
		if (root(23.0, 0))
			std::cout << "FAIL!" << std::endl;
	}
	catch (int n) {
		std::cout << "OK!" << std::endl;
	}
	catch (double x) {
		std::cout << "FAIL!" << std::endl;
	}
	catch (...) {
		std::cout << "FAIL!" << std::endl;
	}
}

int main() {
	std::cout << std::fixed;
	std::cout << root(27.0, 3) << std::endl;
	std::cout << std::pow(27.0, 1.0 / 3.0) << std::endl;
	std::cout << std::endl;
	rootTest1();
	rootTest2();
	rootTest3();
}

#endif

#ifdef Zad_1_4


using namespace std;

constexpr short ROZMIAR = 100; // <= Tu mozna zmieniać symulowany "rozmiar obrazu"

void wypiszKanal(short tab[][ROZMIAR][3], short kanal)
{
	for (short wiersz = 0; wiersz < ROZMIAR; wiersz++)
	{
		for (short kolumna = 0; kolumna < ROZMIAR; kolumna++)
		{
			std::cout << tab[wiersz][kolumna][kanal] << "  ";
		}
		std::cout << endl;
	}
}

void main(void)
{
	clock_t startOpt = clock();
	{
		short obraz[ROZMIAR][ROZMIAR][3] = {};
		srand(45);
		short pendzel[3] = {};
		double szansa = 0.1;
		double wspGamma = 0.45;

		for (int variable = 0; variable < 1000; variable++) {
			//Generowanie koloru tła:
			for (short i = 0; i < 3; i++)
				pendzel[i] = rand() % 256;

			//Generowanie tła obrazu:
			for (short kolumna = 0; kolumna < ROZMIAR; kolumna++)
			{
				for (short wiersz = 0; wiersz < ROZMIAR; wiersz++)
				{
					for (short kanal = 0; kanal < 3; kanal++)
					{
						short roznica = rand() % 3 - 1 + rand() % 3 - 1;
						obraz[wiersz][kolumna][kanal] = pendzel[kanal] + roznica;

						//Generowanie zakłócenia // zostało przeniesione tutaj ze względu na takie same pętle

						double test = (1.0 * rand() / RAND_MAX);
						if (test <= szansa) obraz[wiersz][kolumna][kanal] = rand() % 256;
					}
				}
			}

			//Usuwanie szumu (filtr VMF):
			for (short kolumna = 1; kolumna < ROZMIAR - 1; kolumna++)
			{
				for (short wiersz = 1; wiersz < ROZMIAR - 1; wiersz++)
				{
					//usunałęm tabDist a wraz z nim liczenie celu który już nie jest potrzebny i pętli sumującej wiersze
					int sumy[9] = {};
					int sumuj = 0;
					//Przeniosłem zmienne min i szukIdx żeby nie musieć szukać minium osobno
					int min = INT_MAX;
					short szukIdx = 0;
					//wyznaczenie okna filtracji:
					for (short x = -1; x <= 1; x++)
						for (short y = -1; y <= 1; y++)
						{
							//zrodlo przenioslem przed petle i i j zeby sie nie liczylo niepotrzebnie 
							short zrodlo = 3 * (x + 1) + (y + 1);
							//liczenie dystansow kazdego piksela do kazdego piksela (w oknie)
							for (short i = -1; i <= 1; i++)
								for (short j = -1; j <= 1; j++)
								{
									int dR = obraz[wiersz + i][kolumna + j][0];
									int dG = obraz[wiersz + i][kolumna + j][1];
									int dB = obraz[wiersz + i][kolumna + j][2];
									int dystans = (int)sqrt(dR * dR + dG * dG + dB * dB);
									sumuj += dystans;
								}
							sumy[zrodlo] = sumuj;
							if (sumy[zrodlo] < min) {
								min = sumy[zrodlo];
								szukIdx = zrodlo;
							}
							sumuj = 0;
						}
					short x = (szukIdx / 3) - 1;
					short y = (szukIdx % 3) - 1;
					for (short kanal = 0; kanal < 3; kanal++)
						obraz[wiersz][kolumna][kanal] = obraz[wiersz + x][kolumna + y][kanal];
				}
			}

			//Korekcja gamma:
			for (short kolumna = 0; kolumna < ROZMIAR; kolumna++)
			{
				for (short wiersz = 0; wiersz < ROZMIAR; wiersz++)
				{
					for (short kanal = 0; kanal < 3; kanal++)
					{
						obraz[wiersz][kolumna][kanal] = (int)(255.0 * pow(obraz[wiersz][kolumna][kanal] / 255.0, wspGamma));
					}
				}
			}
		}
	}
	clock_t endOpt = clock();
	clock_t cykleOpt = endOpt - startOpt;
	double optTime = (double)cykleOpt / CLOCKS_PER_SEC;

	clock_t start = clock();
	{
		short obraz[ROZMIAR][ROZMIAR][3] = {};
		srand(time(0));
		short pendzel[3] = {};
		double szansa = 0.1;
		double wspGamma = 0.45;
		for (int variableT = 0; variableT < 1000; variableT++) {
			//Generowanie koloru tła:
			for (short i = 0; i < 3; i++)
				pendzel[i] = rand() % 256;

			//Generowanie tła obrazu:
			for (short kolumna = 0; kolumna < ROZMIAR; kolumna++)
			{
				for (short wiersz = 0; wiersz < ROZMIAR; wiersz++)
				{
					for (short kanal = 0; kanal < 3; kanal++)
					{
						short roznica = rand() % 3 - 1 + rand() % 3 - 1;
						obraz[wiersz][kolumna][kanal] = pendzel[kanal] + roznica;
					}
				}
			}
			//Generowanie zakłócenia:
			for (short kolumna = 0; kolumna < ROZMIAR; kolumna++)
			{
				for (short wiersz = 0; wiersz < ROZMIAR; wiersz++)
				{
					for (short kanal = 0; kanal < 3; kanal++)
					{
						double test = (1.0 * rand() / RAND_MAX);
						if (test <= szansa) obraz[wiersz][kolumna][kanal] = rand() % 256;
					}
				}
			}
			//Usuwanie szumu (filtr VMF):
			for (short kolumna = 1; kolumna < ROZMIAR - 1; kolumna++)
			{
				for (short wiersz = 1; wiersz < ROZMIAR - 1; wiersz++)
				{
					int tabDist[9][9] = {};
					//wyznaczenie okna filtracji:
					for (short x = -1; x <= 1; x++)
						for (short y = -1; y <= 1; y++)
						{
							//liczenie dystansow kazdego piksela do kazdego piksela (w oknie)
							for (short i = -1; i <= 1; i++)
								for (short j = -1; j <= 1; j++)
								{
									int R1 = obraz[wiersz + x][kolumna + y][0];
									int R2 = obraz[wiersz + i][kolumna + j][0];
									int G1 = obraz[wiersz + x][kolumna + y][1];
									int G2 = obraz[wiersz + i][kolumna + j][1];
									int B1 = obraz[wiersz + x][kolumna + y][2];
									int B2 = obraz[wiersz + i][kolumna + j][2];
									int dR = R1 - R2, dG = G1 - G2, dB = B1 - B2;
									int dystans = (int)sqrt(dR * dR + dG * dG + dB * dB);
									short zrodlo = 3 * (x + 1) + (y + 1);
									short cel = 3 * (i + 1) + (j + 1);
									tabDist[zrodlo][cel] = dystans;
								}
						}
					int sumy[9] = {};
					for (short pixZr = 0; pixZr < 9; pixZr++)
						for (short pixC = 0; pixC < 9; pixC++)
							sumy[pixZr] += tabDist[pixZr][pixC];

					int min = sumy[0];
					short szukIdx = 0;
					for (short idx = 1; idx < 9; idx++)
					{
						if (sumy[idx] < min)
						{
							min = sumy[idx];
							szukIdx = idx;
						}
					}
					short x = (szukIdx / 3) - 1;
					short y = (szukIdx % 3) - 1;
					for (short kanal = 0; kanal < 3; kanal++)
						obraz[wiersz][kolumna][kanal] = obraz[wiersz + x][kolumna + y][kanal];
				}
			}
			//Korekcja gamma:
			for (short kolumna = 0; kolumna < ROZMIAR; kolumna++)
			{
				for (short wiersz = 0; wiersz < ROZMIAR; wiersz++)
				{
					for (short kanal = 0; kanal < 3; kanal++)
					{
						obraz[wiersz][kolumna][kanal] = (int)(255.0 * pow(obraz[wiersz][kolumna][kanal] / 255.0, wspGamma));
					}
				}
			}
		}
	}
	clock_t end = clock();
	clock_t cykle = end - start;
	double time = (double)cykle / CLOCKS_PER_SEC;
	std::cout << "Time without optimalisation: " << time << std::endl;
	std::cout << "Time with optimalisation: " << optTime << std::endl;
	std::cout << "We've saved: " << std::fabs(time - optTime);
}

#endif

#ifdef Zad_1_5

int main() {
	double r, R = 0;
	std::cout << "Podaj r: " << std::endl;
	cin >> r;
	std::cout << "Podaj R: " << std::endl;
	cin >> R;
	time_t timeStart = clock();
	{
		constexpr int MAKS_ITER = 3e7;
		int liczPkt = 0, liczPktPola = 0;
		double x, y = 1.0;
		srand(time(0));
		int pktF;
		int pktG;
		for (int i = 0; i < MAKS_ITER; i++) {
			liczPkt++;
			x = 2 * R * (1.0 * rand() / RAND_MAX) - R;
			y = 2 * R * (1.0 * rand() / RAND_MAX) - R;
			if (pow(x, 2) + pow(y, 2) <= pow(R, 2) && pow(x, 2) + pow(y, 2) >= pow(r, 2)) {
				pktF = x + r;
				pktG = x - r;
				if (y < pktF && y > pktG) liczPktPola++;
			}
		}
		std::cout << (double)liczPktPola / (double)liczPkt * 2.0 * R * 2.0 * R;
	}

	time_t timeEnd = clock();
	std::cout << std::endl;
	std::cout << (double)(timeEnd - timeStart) / CLOCKS_PER_SEC;
	std::cout << std::endl;
	timeStart = clock();

	{
		constexpr int MAX_ITER = 3e7;
		int liczPktPola = 0;
		double x, y = 1.0;
		srand(time(0));
		double radiusOfTheOutsideCircleSquared = R * R;
		double radiusOfTheInsideCircleSquared = r * r;
		for (int i = 0; i < MAX_ITER; i++) {
			x = 2 * R * (1.0 * rand() / RAND_MAX) - R;
			y = 2 * R * (1.0 * rand() / RAND_MAX) - R;
			double distance = x * x + y * y;
			if (y < x + r && y > x - r && distance >= radiusOfTheInsideCircleSquared && distance <= radiusOfTheOutsideCircleSquared)
				liczPktPola++;
		}
		std::cout << (double)liczPktPola / (double)MAX_ITER * 4.0 * R * R;
	}
	timeEnd = clock();
	std::cout << std::endl;
	std::cout << (double)(timeEnd - timeStart) / CLOCKS_PER_SEC;
	std::cout << std::endl;
}

#endif