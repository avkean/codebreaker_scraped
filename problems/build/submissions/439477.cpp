#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);

    int N, px = -1, py, pind, x, y, ind, S = 0;
    cin >> N;

    pair<int, int> curr;
    vector<bool> visited(N);
    vector<vector<pair<int, int>>> adjList(N);
    vector<pair<pair<int, int>, int>> points(N);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    for (int i = 0; i < N; i++) {
        cin >> points[i].first.first >> points[i].first.second;
        points[i].second = i;
    }

    sort(points.begin(), points.end());

    for (pair<pair<int, int>, int> point: points) {
        if (px == -1) {
            px = point.first.first;
            py = point.first.second;
            pind = point.second;

        } else {
            x = point.first.first;
            y = point.first.second;
            ind = point.second;

            if (x - px <= abs(y - py)) {
                adjList[pind].emplace_back(x - px, ind);
                adjList[ind].emplace_back(x - px, pind);
            }

            px = x;
            py = y;
            pind = ind;
        }
    }

    px = -1;
    sort(points.begin(), points.end(), [](pair<pair<int, int>, int> a, pair<pair<int, int>, int> b) {return a.first.second < b.first.second;});

    for (pair<pair<int, int>, int> point: points) {
        if (px == -1) {
            px = point.first.first;
            py = point.first.second;
            pind = point.second;

        } else {
            x = point.first.first;
            y = point.first.second;
            ind = point.second;

            if (y - py <= abs(x - px)) {
                adjList[pind].emplace_back(y - py, ind);
                adjList[ind].emplace_back(y - py, pind);
            }

            px = x;
            py = y;
            pind = ind;
        }
    }
	
    pq.emplace(0, 0);

    while (N) {
        curr = pq.top();
        pq.pop();

        if (visited[curr.second]) continue;
        visited[curr.second] = 1;
        S += curr.first;
		N--;

        for (pair<int, int> adj: adjList[curr.second]) {
            if (!visited[adj.second]) {
                pq.push(adj);
            }
        }
    }

    cout << S;
    return 0;
}