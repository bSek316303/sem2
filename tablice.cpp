#include "tablice.h"

int partition(int* arr, int low, int high, int pivot) {
	int i = low;
	int j = low;
	while (i <= high) {
		if (arr[i] > pivot) {
			i++;
		}
		else {
			std::swap(arr[i], arr[j]);
			i++;
			j++;
		}
	}
	return j - 1;
}

void sortArray(int* arr, int low, int high) {
	if (low < high) {
		int pivot = arr[high];
		int pos = partition(arr, low, high, pivot);

		sortArray(arr, low, pos - 1);
		sortArray(arr, pos + 1, high);
	}
}

void sortArray(int* tab, int n)
{
	int pom, j;
	for (int i = 1; i < n; i++)
	{
		pom = tab[i];
		j = i - 1;

		while (j >= 0 && tab[j] > pom)
		{
			tab[j + 1] = tab[j];
			--j;
		}
		tab[j + 1] = pom;
	}
}
void sort2D(int (*tab)[NumRows], const int NumCols, bool is2D) {
	for (int i = 0; i < NumRows; i++) {
		if (i % 2 == 0) sortArray(tab[i], NumCols);
		else sortArray(tab[i], 0, NumCols - 1);
	}
}