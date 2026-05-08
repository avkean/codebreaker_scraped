#include<bits/stdc++.h>
using namespace std;

#define  ii pair<int,int>

vector<vector<ii>>  AL;

int main(){
    int e,v;
    cin >> v >> e;
    int a,b,w;
    AL.assign(v ,vector<ii>());
    for(int i = 0; i < e; i++){
        cin >> a >> b >> w;
        a--; b--;
        AL[a].push_back({b,w});
        AL[b].push_back({a,w});
    }

    vector<int> distance(v,-1);
    priority_queue<ii, vector<ii>, greater<ii>> pq;

    pq.push({0,0});

    while(!pq.empty()){
        ii top = pq.top();
        pq.pop();
        int dist = top.first;
        int vx = top.second;
        if(distance[vx] != -1)
            continue;
        distance[vx] = dist;
        for(ii neigh : AL[vx]){
            int neighbour = neigh.first;
            int n_dist = neigh.second + dist;
            if(distance[neighbour] != -1)
                continue;
            pq.push({n_dist,neighbour});
        }

    }

    cout << distance[v-1];


}