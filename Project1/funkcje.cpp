#include "funkcje.h"

int AddElementToArray(int* tab, size_t size, int value, int index) {
	static int indexMemory = -1;
	static int counter = 0;
	assert(index > 0);
	assert(index < size);
	tab[index] = value;
	if (indexMemory == index)
		counter++;
	else {
		indexMemory = index;
		counter = 0;
	}
	return counter;
}