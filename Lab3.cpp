#include "Wybor.h"

using namespace std;

/*
* Uwaga: Zadania kod rozwiazania zaania umieszczaæ pomiêdzy #ifdef a #endif.
*/

#ifdef Zad_3_1

int* allocArr(int size) {
	int* arr = new int[size + 1];
	arr[0] = size;
	return arr + 1;
}

int* freeSpace(int* arr) {
	if (arr == nullptr) return nullptr;
	delete[] (arr - 1);
	return nullptr;
}

int* modifySize(int* arr, int size) {

	if (arr == nullptr) return 0;
	if (size == arr[-1]) return arr;
	if (size < 0) {
		delete[](arr - 1);
		return nullptr;
	}

	int *temp = allocArr(size);
	int minSize = (size < arr[-1]) ? size : arr[-1];
	memcpy(temp, arr, minSize * sizeof(int));
	freeSpace(arr);
	return temp;
}

int main()
{
	srand(time(0));
	int* arr = allocArr(5);

	for (int i = 0; i < 5; i++) {
		arr[i] = rand() % 10;
		std::cout << arr[i] << ", ";
	}

	std::cout << std::endl;
	arr = modifySize(arr, 4);
	std::cout << std::endl;

	for (int i = 0; i < arr[-1]; i++)
		std::cout << arr[i] << ", ";

	std::cout << std::endl;
	arr = modifySize(arr, 8);

	std::cout << std::endl;

	for (int i = 0; i < arr[-1]; i++)
		std::cout << arr[i] << ", ";

	freeSpace(arr);
	std::cout << std::endl;

	std::cout << "arr: " << arr[1];
}

#endif

#ifdef Zad_3_2

int** reallocArr2D(int ** arr, int oldRows, int oldCols, int newRows, int newCols) {
	if (newRows == 0 || newCols == 0) {
		delete[] arr[0];
		delete[] arr;
		return nullptr;
	}

	int **temp = new int*[newRows];
	temp[0] = new int[newRows * newCols] {};

	for (int i = 1; i < newRows; i++)
		temp[i] = &temp[0][i * newCols];

	int minCols = (oldCols < newCols) ? oldCols : newCols;
	int minRows = (oldRows < newRows) ? oldRows : newRows;

	for (int i = 0; i < minRows; i++)
		for (int j = 0; j < minCols; j++)
				temp[i][j] = arr[i][j];

	delete[] arr[0];
	delete[] arr;

	return temp;
}

int main()
{
	srand(time(0));
	int numRows = 5;
	int numCols = 5;
	int newRows = 0;
	int newCols = 0;
	int** arr = new int* [numRows];
	arr[0] = new int[numRows * numCols] {};

	for (int i = 1; i < numRows; i++)
		arr[i] = &arr[0][i * numCols];


	for (int i = 0; i < numRows; i++)
	{
		for (int j = 0; j < numCols; j++)
		{
			arr[i][j] = rand() % 20 + 1;
			std::cout << arr[i][j] << "\t";
		}
		std::cout << "\n" << "\n";
	}

	std::cout << "\n";
	newRows = 3;
	newCols = 4;
	arr = reallocArr2D(arr, numRows, numCols, newRows, newCols);
	std::cout << "New tab: \n";
	for (int i = 0; i < newRows; i++)
	{
		for (int j = 0; j < newCols; j++)
		{
			std::cout << arr[i][j] << "\t";
		}
		std::cout << "\n" << "\n";
    }

	std::cout << "\n";
	numRows = 3;
	numCols = 4;
	newRows = 6;
	newCols = 8;
	arr = reallocArr2D(arr, numRows, numCols, newRows, newCols);
	std::cout << "New tab: \n";
	for (int i = 0; i < newRows; i++)
	{
		for (int j = 0; j < newCols; j++)
		{
			std::cout << arr[i][j] << "\t";
		}
		std::cout << "\n" << "\n";
	}
	delete[] arr[0];
	delete[] arr;
}

#endif

#ifdef Zad_3_3

int** reallocArr2D(int** arr, int oldRows, int oldCols, int newRows, int newCols) {

	int** temp = new int* [newRows];
	for (int i = 0; i < newRows; i++)
		temp[i] = new int[newCols] {};

	int minRows = (oldRows < newRows) ? oldRows : newRows;
	int minCols = (oldCols < newCols) ? oldCols : newCols;
	for (int i = 0; i < minRows; i++)
		memcpy(temp[i], arr[i], minCols * sizeof(int));

	for (int i = 0; i < oldRows; i++)
		delete[] arr[i];
	delete[] arr;

	return temp;
}

int main()
{
	int numRows = 5, numCols = 5;

	int** arr = new int* [numRows];
	for (int i = 0; i < numRows; i++)
		arr[i] = new int[numCols] {};

	for (int i = 0; i < numRows; i++)
	{
		for (int j = 0; j < numCols; j++)
		{
			arr[i][j] = rand() % 20 + 1;
			std::cout << arr[i][j] << "\t";
		}
		std::cout << "\n\n";
	}
	int newRows = 7, newCols = 7;
	arr = reallocArr2D(arr, numRows, numCols, newRows, newCols);
	std::cout << "\n\n";
	for (size_t i = 0; i < newRows; i++)
	{
		for (size_t j = 0; j < newCols; j++)
		{
			std::cout << arr[i][j] << "\t";
		}
		std::cout << "\n\n";
	}

	newRows = 3; newCols = 4;
	numRows = 7; numCols = 7;
	arr = reallocArr2D(arr, numRows, numCols, newRows, newCols);
	std::cout << "\n\n";
	for (size_t i = 0; i < newRows; i++)
	{
		for (size_t j = 0; j < newCols + 1; j++)
		{
			std::cout << arr[i][j] << "\t";
		}
		std::cout << "\n\n";
	}


	for (int i = 0; i < numRows; i++)
		delete[] arr[i];
	delete[] arr;
}

#endif

#ifdef Zad_3_4
using text = char[50];
struct food {
	text name;
	int kcal;
};

struct arrReturn {
	food* arr;
	int size;
};

ostream& operator<<(ostream& str, food const& f)
{
	str << "Name: " << f.name << " kcal: " << f.kcal << std::endl;
	return str;
}

food* allocStructArr(int size) {
	food *arr = new food[size];
	return arr;
}

void deleteArr(food *arr) {
	delete[] arr;
	arr = nullptr;
}

void removeFromArr(food* arr, int index, int* size) {
	if (index < 0 || index >= *size) return;
	for (int i = index; i < *size - 1; i++)
		arr[i] = arr[i + 1];
	size--;
}

int sortStructArr(food* arr, int size) {
	int newSize = size;
	for (int i = 0; i < size; i++) {
		for (int j = i + 1; j < size; j++) {
			if (arr[i].kcal == arr[j].kcal && strcmp(arr[i].name, arr[j].name) == 0) {
				removeFromArr(arr, j, &newSize);
				j--;
			}
		}
	}
	return newSize;
}

arrReturn concatStructArr(food* arr1, food* arr2, int size1, int size2) {
	int size = size1 + size2;
	food* arr = new food[size];
	int iterator = 0;
	for (int i = 0; i < size1; i++)
		for (int j = 0; j < size2; j++)
			if (arr1[i].kcal == arr2[j].kcal && strcmp(arr1[i].name, arr2[j].name) == 0)
				arr[iterator++] = arr1[i];
	int newSize = sortStructArr(arr, iterator);
	// zmniejszanie tablicy do newSize
	return { arr, newSize };
}

int main() {
	food* arr1 = allocStructArr(5);
	arr1[0] = { "chleb", 1000 };
	arr1[1] = { "maslo", 300 };
	arr1[2] = { "jablko", 50 };
	arr1[3] = { "pomidor", 100 };
	arr1[4] = { "szynka", 200 };
	food* arr2 = allocStructArr(4);
	arr2[0] = { "gruszka", 50 };
	arr2[1] = { "banan", 70 };
	arr2[2] = { "szynka", 200 };
	arr2[3] = { "maslo", 300 };
	arrReturn temp = concatStructArr(arr1, arr2, 5, 4);
	food* conArr = temp.arr;
	int size = temp.size;
	for (int i = 0; i < size; i++) {
		std::cout << conArr[i];
	}
	deleteArr(conArr);
	deleteArr(arr1);
	deleteArr(arr2);
}

#endif

#ifdef Zad_3_5

//1 MiB = 1 048 576 B -> 1 048 576 / sizeof(int) = 262 144
constexpr long long maxSize = 262144;

int** alloc2D(long long numRows, long long numCols) {

	int** arr = new(std::nothrow) int* [numRows];

	if (arr == nullptr) {
		std::cerr << "Blad alokacji pamieci na wskazniki";
		return nullptr;
	}

	if (numRows * numCols > maxSize) {
		cerr << "Wybrano alokacje fragmentaryczna" << std::endl;
		for (int i = 0; i < numRows; i++) {
			arr[i] = new(std::nothrow) int[numCols] {};
			if (arr[i] == nullptr) {
				for (int j = i - 1; j >= 0; j--) {
					delete[] arr[j];
				}
				delete[] arr;
				arr = nullptr;
				std::cerr << "Bald alokacji w tablicy fragmentarycznej! Moment, w ktorym braklo pamieci to wiersz: " << i;
				return nullptr;
			}
		}
	}
	else {
		std::cerr << "Wybrano alokacje ciagla" << std::endl;
		arr[0] = new(std::nothrow) int[numRows * numCols] {};
		if (arr[0] == nullptr) {
			delete[] arr;
			arr = nullptr;
			std::cerr << "Blad alokacji w tablicy ciaglej";
			return nullptr;
		}
		else {
			for (int i = 1; i < numRows; i++) {
				arr[i] = &arr[0][i * numCols];
			}
		}
	}
	return arr;
}
/* wartiant latiwjszy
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
*/

void deleteArr(int** arr) {
	if (arr == nullptr) return;
	int preArrValue = arr[0][-1];
	int* arrIter = arr[0];
	int numCols = 0;
	int numRows = 0;
	int read = arr[0][-3] / 4;   // jest to adres w pamieci ktory przechowuje zaleznie od alokacji ciagla : rows * cols fragmentaryczna : cols
	                            // wersja programu zliczajaca liczbe kolumn bedzie niezalezna od zmian alokatora

	int cmp = arr[0][-2];      // jest to znacznik tablicy kazda tablica ma inny
	for (int i = 0; i < read; i++) {
		if (arrIter[i] == arr[1][0]) { //alokacja ciagla i numRows != 1;
			delete[] arr[0];
			delete[] arr;
			return;
		}
	}
	
	for (int j = 0; j < 4; j++) {
		for (int i = -6; i < 1; i++) {
			std::cout << arr[0][i] << " , ";
		}
		std::cout << "\n";
	}
	int i = 0;
	while (arr[i][-2] == cmp) {
		numRows++;
	}

	std::cout << "numRows: " << numRows << "\n";
	for (int i = 0; i < numRows; i++)
		delete[] arr[i];
	delete[] arr;
}

int main() {
	constexpr long long cols = 4;
	constexpr long long rows = 4;
	//int** arr = alloc2D(size, size);
	int** continuousAlloc = new int*[rows];
	continuousAlloc[0] = new int[rows * cols];

	for (int i = 1; i < rows; i++)
		continuousAlloc[i] = &continuousAlloc[0][i * cols];

	int enterVal = 1;
	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			continuousAlloc[i][j] = enterVal++;
			std::cout << continuousAlloc[i][j] << " , ";
		}
		std::cout << "\n";
	}

	int** fragmentaryAlloc = new int* [rows];
	for (int i = 0; i < rows; i++) {
		fragmentaryAlloc[i] = new int[cols];
	}

	std::cout << "\n\n\n";

	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			fragmentaryAlloc[i][j] = enterVal++;
			std::cout << fragmentaryAlloc[i][j] << " , ";
		}
		std::cout << "\n";
	}

	int** cmp = new int* [rows];
	for (int i = 0; i < rows; i++) {
		cmp[i] = new int[cols];
	}

	std::cout << "\n\n\n";

	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			cmp[i][j] = enterVal++;
			std::cout << cmp[i][j] << " , ";
		}
		std::cout << "\n";
	}
	
	
	//deleteArr(continuousAlloc);
	
    deleteArr(fragmentaryAlloc);
	std::cout << "\n\n\n";
	deleteArr(cmp);
}

#endif
