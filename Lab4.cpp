#include "Wybor.h"
#include <cstring>
#include <stdio.h>
#include <bitset>
using namespace std;

#ifdef Zad_4_1

struct point {
	double x;
	double y;
};

void toTxt(point* points, const char name[], int size) {
	if (strlen(name) == 0) {
		std::cerr << "Nie podano nazwy pliku!" << std::endl; return;
	}

	FILE* file = nullptr;
	file = fopen(name, "w+");
	if (file == nullptr) { 
		std::cerr << "Nie mo¿na otworzyæ pliku '" << name << "'!" << std::endl; return;
	}

	for (int i = 0; i < size; i++)
		fprintf(file, "x: %lf, y: %lf; \n", points[i].x, points[i].y);

	fclose(file);
}

char* fromTxt(const char name[], int n) {
	if (name == nullptr) {
		std::cerr << "Nie podano nazwy pliku!" << std::endl; return nullptr;
	}
	if (n < 1) {
		std::cerr << "Podano nieprawidlowa linijke!" << std::endl; return nullptr;
	}

	FILE* file = nullptr;
	file = fopen(name, "r");
	if (file == nullptr) {
		std::cerr << "Nie mo¿na otworzyæ pliku '" << name << "'!" << std::endl; return nullptr;
	}
	char buffer[256];
	for (int i = 0; i < n; i++) {
		if (!fgets(buffer, 256, file)) {
			std::cerr << "Tekst nie ma tylu linijek!" << std::endl; return nullptr;
		}
	}
	char* result = new char[strlen(buffer) + 1];
	strcpy(result,  buffer);
	return result;
}

int main()
{
	point points[] =
	{
		{1.0, 2.0},
		{3.5, 4.6},
		{8.3, 1.2},
		{9.0, 11.2},
		{5.6, 7.1}
	};
	for (int i = 0; i < 5; i++) {
		std::cout << "x: " << points[i].x << " y: " << points[i].y << std::endl;
	}
	toTxt(points, "file.txt", 5);
	char* row3 = fromTxt("file.txt", 3);
	if (row3) {
		std::cout << "Wczytana linia: " << row3 << std::endl;
		delete[] row3;
	}
	
	char* row6 = fromTxt("file.txt", 6);
	if (row6) {
		std::cout << "Wczytana linia: " << row6 << std::endl;
		delete[] row6;
	}
}

#endif

#ifdef Zad_4_2

int howManyWordRepeats(const char name[], const char word[]) {
	int counter = 0;
	FILE* file = nullptr;
	file = fopen(name, "r");
	if (file == nullptr) return -1;

	char compare[64] = {};
	while (true) {
		fscanf(file, "%s", compare, sizeof(compare));
		if (compare[strlen(compare) - 1] == ',' || compare[strlen(compare) - 1] == '.')
			compare[strlen(compare) - 1] = '\0';
		if (strcmp(word, compare) == 0)
			counter++;
		if (feof(file)) break;
	}
	return counter;
}

int main()
{
	std::cout << "result: " << howManyWordRepeats("lab_4_2.txt", "pingwin");
}

#endif

#ifdef Zad_4_3
namespace sex { enum sex { female, male }; }
const char* readSex[] = { "kobieta", "mezczyzna" };

struct Student {
	char name[40];
	char surname[60];
	sex::sex sex;
	int degree;
	int semestr;
};

uint8_t compressData(Student &s) {
	uint8_t compressed = 0b00000000;
	uint8_t mask = 0x07;
	uint8_t tSem = (s.semestr - 1) & mask;
	uint8_t tDeg = s.degree;
	uint8_t tSex = s.sex;
	
	tDeg <<= 3;
	tSex <<= 5;

	compressed |= tSem;
	compressed |= tDeg;
	compressed |= tSex;

	return compressed;
}
void decompressData(Student &s, const char read[]) {
	int result = 0;
	result += ((int)read[0] - (int)'0') * 10;
	result += (int)read[1] - (int)'0';

	uint8_t maskSem = 0b00000111;
	uint8_t maskDeg = 0b00011000;
	uint8_t maskSex = 0b00100000;

	int sem = (result & maskSem) + 1;

	uint8_t tDeg = result & maskDeg;
	tDeg >>= 3;
	int deg = tDeg;

	uint8_t tSex = result & maskSex;
	tSex >>= 5;
	int sex = tSex;

	s.semestr = sem;
	s.degree = deg;
	if (sex == 1)
		s.sex = sex::male;
	else
		s.sex = sex::female;
}

void toTxt(Student& s, const char fileName[]) {
	FILE* file = nullptr;
	file = fopen(fileName, "w");
	if (file == nullptr) return;
	int compressed = compressData(s);
	fprintf(file, "Imie: %s, nazwisko: %s, %d", s.name, s.surname, compressed);
	fclose(file);
}

void getFromTxt(Student &s, const char fileName[]) {
	FILE* file = nullptr;
	file = fopen( fileName, "r");
	char buffer[64] = {};
	while (true) {
		fscanf(file, "%s", buffer);
		if (strcmp(buffer, "Imie:")) {
			fscanf(file, "%s", buffer);
			strcpy(s.name, buffer);
		}
		else if (strcmp(buffer, "nazwisko:")) {
			fscanf(file, "%s", buffer);
			strcpy(s.surname, buffer);
		}
		if (feof(file)) break;
	}
	decompressData(s, buffer);
	fclose(file);
}

int main()
{
	Student student = { "Oskar", "Kubicki", sex::male, 3, 6 };
	toTxt(student, "lab_4_3.txt");
	student = {};
	getFromTxt(student, "lab_4_3.txt");
	std::cout << "Imie: " << student.name << ", nazwisko: " << student.surname << "\nplec: " << readSex[student.sex]
	<< ", stopien studiow: " << student.degree << ", semestr: " << student.semestr << "\n";
}

#endif

#ifdef Zad_4_4

void readArr(int** arr, int numRows, int numCols) {
	for (int i = 0; i < numRows; i++) {
		for (int j = 0; j < numCols; j++) {
			std::cout << arr[i][j] << " , ";
		}
		std::cout << "\n";
	}
}

uint32_t compress(int numRows, int numCols, short allocType) {
	uint32_t result = 0;
	uint32_t rows = numRows;
	result |= rows;

	uint32_t cols = numCols;
	cols <<= 15;
	result |= cols;

	if (allocType == 1) {
		uint32_t mask = 0b01000000000000000000000000000000;
		result |= mask;
	}
	return result;
}

int readRows(uint32_t read) {
	uint32_t mask = 0x07FF;
	read &= mask;
	return read;
}
int readCols(uint32_t read) {
	uint32_t mask = 0x07FF;
	read >>= 15;
	read &= mask;
	return read;
}
bool isFragmentary(uint32_t read) {
	uint32_t mask = 0x40000000;
	return (read &= mask == 0x40000000) ? false : true;
}

void writeArr2DtoTxt(int** arr, const char fileName[], int numRows, int numCols) {
	if (arr == nullptr) return;
	FILE* file = nullptr;
	uint32_t compressed;

	file = fopen(fileName, "wb");
	if (file == nullptr) return;

	if (arr[1] == arr[0] + numCols)
	{
		compressed = compress(numRows, numCols, 0);
		fwrite(&compressed, sizeof(uint32_t), 1, file);

		fwrite(arr[0], sizeof(int), numRows * numCols, file);

	}
	else
	{
		compressed = compress(numRows, numCols, 1);
		fwrite(&compressed, sizeof(int), 1, file);

		for (int i = 0; i < numRows; i++) 
			fwrite(arr[i], sizeof(int), numCols, file);
	}
	fclose(file);
}

int** alloc2DfromTxt(const char fileName[]) {
	FILE* file = nullptr;
	file = fopen(fileName, "rb");
	if (file == nullptr) return nullptr;

	uint32_t read;
	size_t isWorking = fread(&read, sizeof(uint32_t), 1, file);
	if (isWorking != 1) {
		std::cerr << "nie odczytano pliku!" << std::endl;
		return nullptr;
	}

	int numRows = readRows(read);
	int numCols = readCols(read);

	int** arr = new(std::nothrow) int* [numRows];

	for (int i = 1; i < numRows; i++) {
		arr[i] = &arr[0][i * numCols];
	}
	if (isFragmentary(read)) 
	{
		for (int i = 0; i < numRows; i++) {
			arr[i] = new(std::nothrow) int[numCols] {};
		}
		for (int i = 0; i < numRows; i++) {
			fread(arr[i], sizeof(int), numCols, file);
		}
	}
	else
	{
		arr[0] = new(std::nothrow) int[numRows * numCols] {};
		for (int i = 1; i < numRows; i++) {
			arr[i] = &arr[0][i * numCols];
		}
		size_t bytesRead = fread(arr[0], sizeof(int), numRows * numCols, file);
		if (bytesRead != numRows * numCols) {
			std::cerr << "B³¹d odczytu danych!" << std::endl;
			fclose(file);
			return nullptr;
		}
	}
	fclose(file);
	return arr;
}

void deleteArr(int** arr, int numRows, int numCols) {
	if (arr == nullptr) return;
	if (arr[1] == arr[0] + numCols) {
		delete[] arr[0];
		delete[] arr;
	}
	else {
		for (int i = 0; i < numRows; i++)
			delete[] arr[i];
		delete[] arr;
	}
}

int main() {

	constexpr int numRows = 3;
	constexpr int numCols = 3;

	int** arr = new int*[numRows];
	arr[0] = new(std::nothrow) int[numRows * numCols] {};
	if (arr[0] == nullptr) {
		delete[] arr;
		arr = nullptr;
	}
	else {
		for (int i = 1; i < numRows; i++) {
			arr[i] = &arr[0][i * numCols];
		}
	}

	int** array = new(std::nothrow) int* [numRows];
	for (int i = 0; i < numRows; i++) {
		array[i] = new(std::nothrow) int[numCols] {};
	}

	for (int i = 0; i < numRows; i++) {
		for (int j = 0; j < numCols; j++) {
			arr[i][j] = i * j + i + j;
			array[i][j] = i * j + i + j + 10;
		}
	}

	readArr(arr, numCols, numRows);
	std::cout << "\n";
	readArr(array, numCols, numRows);
	std::cout << "\n";

	writeArr2DtoTxt(arr, "lab_4_4.bin", numRows, numCols);
	int** arrTest = alloc2DfromTxt("lab_4_4.bin");
	readArr(arrTest, numCols, numRows);
	std::cout << "\n";

	writeArr2DtoTxt(array, "lab_4_4_2.bin", numRows, numCols);
	int** arrayTest = alloc2DfromTxt("lab_4_4_2.bin");
	readArr(arrayTest, numCols, numRows);

	deleteArr(arr, numRows, numCols);
	deleteArr(array, numRows, numCols);
	deleteArr(arrTest, numRows, numCols);
	deleteArr(arrayTest, numRows, numCols);
}
#endif

#ifdef Zad_4_5

namespace sex { enum sex { female, male }; }
const char* readSex[] = { "kobieta", "mezczyzna" };

struct fieldOfStudy {
	char studies[50];
};

struct Student {
	char name[40];
	char surname[60];
	sex::sex sex;
	int degree;
	int semestr;
	fieldOfStudy* fieldOfStudy;
};

void displayStudentData(Student& s){
	std::cout << "Imie: " << s.name << ", nazwisko: " << s.surname << "\nplec: " << readSex[s.sex]
		 << ", stopien studiow: " << s.degree << ", semestr: " << s.semestr
		<< " kierunek studiow: " << s.fieldOfStudy->studies << "\n";
}

uint8_t compressData(Student& s) {
	uint8_t compressed = 0b00000000;
	uint8_t mask = 0x07;
	uint8_t tSem = (s.semestr - 1) & mask;
	uint8_t tDeg = s.degree;
	uint8_t tSex = s.sex;

	tDeg <<= 3;
	tSex <<= 5;

	compressed |= tSem;
	compressed |= tDeg;
	compressed |= tSex;
	return compressed;
}
void decompressData(Student& s, int result) {
	uint8_t maskSem = 0b00000111;
	uint8_t maskDeg = 0b00011000;
	uint8_t maskSex = 0b00100000;

	int sem = (result & maskSem) + 1;

	uint8_t tDeg = result & maskDeg;
	tDeg >>= 3;
	int deg = tDeg;

	uint8_t tSex = result & maskSex;
	tSex >>= 5;
	int sex = tSex;

	s.semestr = sem;
	s.degree = deg;
	if (sex == 1)
		s.sex = sex::male;
	else
		s.sex = sex::female;
}

void toTxt(Student& s, const char fileName[]) {
	FILE* file = nullptr;
	file = fopen(fileName, "w");
	if (file == nullptr) return;
	int compressed = compressData(s);
	fprintf(file, "Imie: %s, nazwisko: %s, %d, %s", s.name, s.surname, compressed, s.fieldOfStudy->studies);
	fclose(file);
}

void toBinary(Student& s, const char fileName[]) {
	FILE* file = nullptr;
	file = fopen(fileName, "wb");
	if (file == nullptr) return;

	fwrite(&s.name, sizeof(s.name),  1, file);
	fwrite(&s.surname, sizeof(s.surname), 1, file);
	fwrite(&s.sex, sizeof(s.sex), 1, file);
	fwrite(&s.degree, sizeof(s.degree), 1, file);
	fwrite(&s.semestr, sizeof(s.semestr), 1, file);
	fwrite(&s.fieldOfStudy->studies, sizeof(s.fieldOfStudy->studies), 1, file);
	fclose(file);
}

void getFromTxt(Student& s, const char fileName[]) {
	FILE* file = nullptr;
	file = fopen(fileName, "r");
	int compressed = 0;

	fscanf(file, "Imie: %s nazwisko: %s %d", s.name, s.surname, &compressed);
	decompressData(s, compressed);

	if (s.name[strlen(s.name) - 1] == ',') 
		s.name[strlen(s.name) - 1] = '\0';

	if (s.surname[strlen(s.surname) - 1] == ',') 
		s.surname[strlen(s.surname) - 1] = '\0';

	

	fgets(s.fieldOfStudy->studies, 50, file); // kierunek studiow fgets z racji tego ze kierunek studiow moze zawierac wiecej niz 1 slowo
	fclose(file);
}

void getFromBinary(Student& s, const char fileName[]) {
	FILE* file = nullptr;
	file = fopen(fileName, "rb");
	if (file == nullptr) return;
	
	fread(&s.name, sizeof(s.name), 1, file);
	fread(&s.surname, sizeof(s.surname), 1, file);
	fread(&s.sex, sizeof(s.sex), 1, file);
	fread(&s.degree, sizeof(s.degree), 1, file);
	fread(&s.semestr, sizeof(s.semestr), 1, file);

	
	fread(&s.fieldOfStudy->studies, sizeof(s.fieldOfStudy->studies), 1, file);
	fclose(file);
}

int main()
{

	fieldOfStudy informatyka = { "Informatyka przemyslowa" };
	Student student = { "Oskar", "Kubicki", sex::male, 3, 6, &informatyka };
	displayStudentData(student);
	short save = 0;
	std::cout << "wybierz zapis: binarny = 1, tekstowy = 2 wybor: ";
	std::cin >> save;
	if (save == 1) {
		toBinary(student, "lab_4_5.bin");
		student = {};
		std::cout << "\n\n\n";
		getFromBinary(student, "lab_4_5.bin");
		displayStudentData(student);
	}
	else if (save == 2) {
		toTxt(student, "lab_4_5.txt");
		student = {};
		std::cout << "\n\n\n";
		getFromTxt(student, "lab_4_5.txt");
		displayStudentData(student);
	}
	else {
		std::cout << "wybrano nieprawidlowy zapis!";
		return 1;
	}
}

#endif

#ifdef Zad_4_6

int** alloc2Dint(int numRows, int numCols) {
	int** arr_dist = new int* [numRows];
	arr_dist[0] = new int[numRows * numCols] {};

	for (int i = 1; i < numRows; i++)
		arr_dist[i] = &arr_dist[0][i * numCols];
	return arr_dist;
}

int readDistFromFile(int **arr_dist) {
	FILE* file_dist = nullptr;
	file_dist = fopen("lab_4_6_distance.txt", "r");

	if (file_dist == nullptr) {
		std::cerr << "plik nie zostal poprawnie otwarty!";
		return;
	}

	char buffer[32] = {};
	int i = 0;
	fgets(buffer, sizeof(buffer), file_dist);
	while (true) {
		fscanf(file_dist, "%dkm %d", &arr_dist[i][0], &arr_dist[i][1]);
		i++;
		if (feof(file_dist)) break;
	}
	int arr_dist_size = i;
	fclose(file_dist);
	return arr_dist_size;
}

int readTimeFromFile(int **arr_time) {
	FILE* file_time = nullptr;
	file_time = fopen("lab_4_6_time.txt", "r");

	if (file_time == nullptr) {
		std::cerr << "plik nie zostal poprawnie otwarty!";
		return 1;
	}

	char buffer[32] = {};
	int i = 0;

	fgets(buffer, sizeof(buffer), file_time);
	while (true) {
		fscanf(file_time, "%d dni %d", &arr_time[i][0], &arr_time[i][1]);
		i++;
		if (feof(file_time)) break;
	}
	fclose(file_time);

	return i;
}

int main() {
	int numRows = 3;
	constexpr int numCols = 2;
	int ** arr_dist = alloc2Dint(numRows, numCols);
	int arr_dist_size = readDistFromFile(arr_dist);

	int** arr_time = alloc2Dint(numRows, numCols);
	int arr_time_size = readDistFromFile(arr_dist);

	int cost = 0, distance = 0, time = 0;
	std::cout << "Podaj odleglosc dostawy liczony w kilometrach: "; std::cin >> distance;
	std::cout << "\nPodaj odleglosc dostawy liczony w dniach: "; std::cin >> time;

	if (distance > arr_dist[arr_dist_size - 1][0] || time > arr_time[0][0]) {
		std::cout << "Podano za duzy dystans lub czas!\n";
		return 1;
	}
	for (int i = 0; i <= arr_dist_size - 1; i++) {
		if (arr_dist[i][0] >= distance) {
			cost = arr_dist[i][1];
			break;
		}
	}

	for (int i = arr_time_size - 1; i >= 0 ; i--) {
		if (arr_time[i][0] >= time) {
			cost *= arr_time[i][1];
			break;
		}
	}

	std::cout << "Twoj oszacowany koszt wynosi: " << cost;
	return 0;
}

#endif