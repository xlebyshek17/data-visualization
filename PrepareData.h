#ifndef PREPAREDATA_H
#define PREPAREDATA_H

#include <vector>

struct DataPoint {
    float x, y, z;
};

// Funkcja zwraca wektor punktów zamiast korzystać ze zmiennych globalnych
std::vector<DataPoint> PrepareData(int fun);

#endif