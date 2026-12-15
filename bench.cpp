#include "roads.h"
#include <ctime>
#include <iostream>

using namespace std;

int main() {
    cout << "vertices streets ms_per_route\n";
    for (int n = 100; n <= 1600; n *= 2) {
        City city;
        city.a = 1; city.c = n/2; city.b = n; city.close = 0;
        city.road.resize(n);
        int m = 0;
        for (int i = 0; i < n; ++i)
            for (int step = 1; step <= 2 && i+step < n; ++step) {
                Road r;
                r.to = i+step;
                r.id = ++m;
                r.time = step == 1 ? 1 : 3;
                city.road[i].push_back(r);
            }
        vector<int> path;
        double time;
        clock_t start = clock();
        for (int k = 0; k < 40; ++k)
            if (!route(city,0,path,time)) return 1;
        double ms = 1000.0*(clock()-start)/CLOCKS_PER_SEC/40;
        cout << n << ' ' << m << ' ' << ms << '\n';
    }
    return 0;
}
