#include "roads.h"
#include <iostream>
#include <sstream>
#include <cmath>
#include <string>

using namespace std;

static bool check(const char* data, int closed, const string& want, double t) {
    istringstream in(data);
    City city;
    if (!readCity(in,city)) return false;
    vector<int> p;
    double time;
    bool ok = route(city,closed,p,time);
    if (!ok) return want.empty();
    ostringstream out;
    for (size_t i = 0; i < p.size(); ++i) {
        if (i) out << ' ';
        out << p[i];
    }
    return out.str() == want && fabs(time-t) <= 1e-14*fabs(t);
}

int main() {
    const char* roads = "4 5 1 2 4 1 1 2 0.10 1 1 2 0.21 1 2 3 0 1 3 4 0.2 1 1 4 0 1";
    int bad = 0;
    bad += !check(roads,0,"1 2 3 4",0.3);
    bad += !check(roads,1,"1 2 3 4",0.41);
    bad += !check(roads,4,"",-1);
    bad += !check("3 2 1 2 3 0 2 1 1 1 2 3 1 1",0,"",-1);
    bad += !check("3 2 1 2 3 0 1 2 5 1 2 3 1 0",0,"",-1);
    bad += !check("1 0 1 1 1 0",0,"1",0);
    bad += !check("2 1 1 1 2 0 1 2 4 1",0,"1 2",4);
    bad += !check("2 1 1 2 2 0 1 2 4 1",0,"1 2",4);
    bad += !check("2 2 1 2 1 0 1 2 0 1 2 1 0 1",0,"1 2 1",0);
    bad += !check("2 1 1 2 2 0 1 2 0.00000000000000000001 1",0,
                  "1 2",0.00000000000000000001);
    bad += !check("3 3 1 2 3 0 1 2 4 1 1 2 1.25 1 2 3 2 1",0,
                  "1 2 3",3.25);
    bad += !check("3 2 # vertices and roads\n# a comment alone\n"
                  "1 2 3 0 # start, stop, finish, closure\n"
                  "1 2 1.5 1 # first road\n\n2 3 2 1# second road\n"
                  "# final comment",0,"1 2 3",3.5);
    City city;
    istringstream extra("1 0 # city size\n1 1 1 0\nextra # not a comment");
    bad += readCity(extra,city);
    istringstream neg("2 1 1 1 2 0 1 2 -1 1");
    bad += readCity(neg,city);
    if (bad) { cerr << "Failed: " << bad << '\n'; return 1; }
    cout << "All tests passed.\n";
    return 0;
}
