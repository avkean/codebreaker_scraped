// ans.cpp 17 Jan 17, 21:32:47 100 0.15 Judging completed in 7.668s on AWS Ireland.
#include <iostream>
#include <queue>
#include <tuple>
using namespace std;

typedef pair<int, int> pi;
typedef tuple<int, int, int> tiii;
long long latest[3];
long long served[200005];
int N, A, B, C;
int T, H;
// (Time, Height, ID)
priority_queue<tiii, vector<tiii>, greater<tiii> > events;
priority_queue<tiii, vector<tiii>, greater<tiii> > Q1; // (Height, ID, Time)
queue<pair<int, int> > Q2; // (ID, Time)
priority_queue<tiii> Q3; // (Height, ID, Time)

void clearQ(long long curTime) {
    for (; !Q1.empty(); Q1.pop()) {
        tiii Q1top = Q1.top();
        if (latest[0] > curTime) break;
        latest[0] = max(latest[0], (long long)get<2>(Q1top));
        served[get<1>(Q1top)] = latest[0] += A;
    }
    for (; !Q2.empty(); Q2.pop()) {
        pi Q2top = Q2.front();
        if (latest[1] > curTime) break;
        latest[1] = max(latest[1], (long long)Q2top.second);
        served[Q2top.first] = latest[1] += B;
    }
    for (; !Q3.empty(); Q3.pop()) {
        tiii Q3top = Q3.top();
        if (latest[2] > curTime) break;
        latest[2] = max(latest[2], (long long)get<2>(Q3top));
        served[get<1>(Q3top)] = latest[2] += C;
    }
}

int pickQ(int curTime) {
    int Q1SIZE = Q1.size() + (latest[0] > curTime);
    int Q2SIZE = Q2.size() + (latest[1] > curTime);
    int Q3SIZE = Q3.size() + (latest[2] > curTime);
    if (Q1SIZE <= min(Q2SIZE, Q3SIZE))
        return 1;
    if (Q2SIZE <= Q3SIZE)
        return 2;
    return 3;
}

void joinQ(int Q, tiii top) {
    if (Q == 1) {
        Q1.emplace(get<1>(top), get<2>(top), get<0>(top));
    } else if (Q == 2) {
        Q2.emplace(get<2>(top), get<0>(top));
    } else {
        Q3.emplace(get<1>(top), get<2>(top), get<0>(top));
    }
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin >> N >> A >> B >> C;
    for (int a = 1; a <= N; ++a) {
        cin >> T >> H;
        events.emplace(T, H, a);
    }
    for (; !events.empty(); events.pop()) {
        tiii top = events.top();
        clearQ(get<0>(top));
        int Q = pickQ(get<0>(top));
        joinQ(Q, top);
    }
    clearQ(1e18);
    for (int a = 1; a <= N; ++a)
        cout << served[a] << "\n";
    return 0;
}