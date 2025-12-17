#include "PrepareData.h"
#include <stdlib.h>
#include <cmath>

std::vector<DataPoint> PrepareData(int fun)
{
    std::vector<DataPoint> points;
    srand(376257);
    int NoPoints = 0;

    switch (fun)
    {
    case 0: 
        points = {
            {-1.0, 1.0, 0.0},
            {1.0, 1.0, 25.0},
            {1.0, -1.0, 5.0},
            {-1.0, -1.0, 25.0},
            {0.0, 0.0, 15.0}
        };
        break;
    case 1: NoPoints = 20; break;
    case 2: NoPoints = 100; break;
    case 3: NoPoints = 10; break;
    case 4: NoPoints = 100; break;
    }

    if (fun > 0) {
        points.resize(NoPoints);
        for (int i = 0; i < NoPoints; i++)
        {
            float x = 4.8 * (float(rand()) / RAND_MAX) - 2.4;
            float y = 4.8 * (float(rand()) / RAND_MAX) - 2.4;
            float z = 0;

            if (fun == 1)      z = 200 * (float(rand()) / RAND_MAX);
            else if (fun == 2) z = x * (2 * x - 7) * (2 * y + 1) + 2 * y;
            else if (fun == 3) z = x * sin(2 * y);
            else if (fun == 4) {
                x = 2 * (float(rand()) / RAND_MAX) - 1;
                y = 2 * (float(rand()) / RAND_MAX) - 1;
                z = sin(8 * (x * x + y * y));
            }

            points[i] = { x, y, z };
        }
    }
    return points;
}