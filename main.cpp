#include "roads.h"
#include <fstream>
#include <iostream>
#include <iomanip>
#include <limits>

using namespace std;



static void show(const City& city, int closed) {
    vector<int> path;
    double time;
    if (!route(city,closed,path,time)) {
        cout << "Маршрута через " << city.c << " нет.\n";
        return;
    }
    for (size_t i = 0; i < path.size(); ++i) {
        if (i) cout << " -> ";
        cout << path[i];
    }
    if (time > numeric_limits<double>::max())
        cout << "\nВремя поездки слишком big для double.\n";
    else
        cout << "\nВремя поездки: " << setprecision(15) << time << " мин.\n";
}

int main(int argc, char* argv[]) {
    if (argc > 2) { cerr << "Укажите один файл с городом.\n"; return 1; }
    ifstream in(argc == 2 ? argv[1] : "city.txt");
    City city;
    if (!in) { cerr << "Не удалось открыть файл.\n"; return 1; }
    if (!readCity(in,city)) { cerr << "Ошибка в данных города.\n"; return 1; }
    cout << "До закрытия:\n";
    show(city,0);
    if (city.close) {
        cout << "После закрытия улицы " << city.close << ":\n";
        show(city,city.close);
    }
    return 0;
}
