#ifndef ROADS_H
#define ROADS_H
#include <istream>
#include <vector>

struct Road {
    int to, id;
    double time;
};

struct City {
    std::vector< std::vector<Road> > road;
    int a, c, b, close;
};

bool readCity(std::istream& in, City& city);
bool route(const City& city, int closed, std::vector<int>& path, double& time);
#endif
