#include <bits/stdc++.h>
using namespace std;

int main(){
    int N, E, A, B, components = 0;
    cin >> N >> E;
    vector<int> parent(N);
    for(int i = 0; i < N; i++) parent[i] = i;
    
    function<int(int)> find = [&](int x){
        return parent[x] == x ? x : parent[x] = find(parent[x]);
    };

    for(int i = 0; i < E; i++){
        cin >> A >> B;
        parent[find(A)] = find(B);
    }
    for(int i = 0; i < N; i++){
        if(find(i) == i) components++;
    }

    cout << components;
}