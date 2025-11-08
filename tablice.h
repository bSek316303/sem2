#pragma once
#include <iostream>

constexpr int NumCols = 10, NumRows = 10;

void sort2D(int (*tab)[NumRows], const int NumCols, bool is2D);
void sortArray(int* tab, int n);
void sortArray(int* arr, int low, int high);
int partition(int* arr, int low, int high, int pivot);