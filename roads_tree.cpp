#include "roads.h"
#include <algorithm>
#include <limits>
#include <sstream>
#include <string>
#include <set>
#include <utility>

using namespace std;

static bool vertex(int v, int n) { return v >= 1 && v <= n; }

static bool readData(istream& in, City& city) {
    int n, m;
    if (!(in >> n >> m) || n < 1 || m < 0) return false;
    if (!(in >> city.a >> city.c >> city.b >> city.close)) return false;
    if (!vertex(city.a,n) || !vertex(city.c,n) || !vertex(city.b,n)
        || city.close < 0 || city.close > m) return false;
    city.road.assign(n, vector<Road>());
    for (int k = 0; k < m; ++k) {
        int from, to, open;
        Road r;
        if (!(in >> from >> to >> r.time >> open)) return false;
        if (!vertex(from,n) || !vertex(to,n) || (open != 0 && open != 1)) return false;
        if (!(r.time >= 0 && r.time <= numeric_limits<double>::max())) return false;
        if (!open) continue;
        r.to = to-1;
        r.id = k+1;
        city.road[from-1].push_back(r);
    }
    string extra;
    if (in >> extra) return false;
    return true;
}

bool readCity(istream& in, City& city) {
    string line, data;
    while (getline(in,line)) {
        data += line.substr(0,line.find('#'));
        data += '\n';
    }
    if (in.bad()) return false;
    istringstream clean(data);
    return readData(clean,city);
}

static bool dijkstra(const City& city, int start, int end, int closed,
                     vector<int>& path, double& time) {
    int n = city.road.size();
    vector<double> d(n,-1);
    vector<int> prev(n,-1), used(n,0);
    d[start] = 0;
    set< pair<double,int> > q;
    q.insert(make_pair(d[start],start));
    for (;;) {
        if (q.empty()) return false;
        int v = q.begin()->second;
        q.erase(q.begin());
        if (v == end) break;
        used[v] = 1;
        for (size_t i = 0; i < city.road[v].size(); ++i) {
            const Road& r = city.road[v][i];
            if (r.id == closed || used[r.to]) continue;
            double t = d[v] + r.time;
            if (d[r.to] < 0 || t < d[r.to]) {
                if (d[r.to] >= 0)
                    q.erase(make_pair(d[r.to],r.to));
                d[r.to] = t;
                prev[r.to] = v;
                q.insert(make_pair(t,r.to));
            }
        }
    }
    for (int v = end; v != -1; v = prev[v]) path.push_back(v+1);
    reverse(path.begin(),path.end());
    time = d[end];
    return true;
}

bool route(const City& city, int closed, vector<int>& path, double& time) {
    vector<int> left, right;
    double x, y;
    path.clear();
    time = 0;
    if (!dijkstra(city,city.a-1,city.c-1,closed,left,x) ||
        !dijkstra(city,city.c-1,city.b-1,closed,right,y)) return false;
    path.swap(left);
    path.insert(path.end(),right.begin()+1,right.end());
    time = x + y;
    return true;
}
