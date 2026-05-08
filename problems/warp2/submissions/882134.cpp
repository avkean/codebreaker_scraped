#include <bits/stdc++.h>
using namespace std;

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    int n,k,q;
    cin >> n >> k >> q;

    
    vector< vector<int> > g(n + k, vector<int>());
    vector< string > st(n);
    for(int i = 0; i < n; i++){
        string s;
        cin >> s;
        st[i] = s;
        for(int j = 0; j < k; j++){
            if(s[j] == '1') g[i].emplace_back(n + j), g[n + j].emplace_back(i);
        }
    }

    int table[20][20];
    memset(table,-1,sizeof(table));
    for(int i = 0; i < k; i++){
        vector<int> dist(n + k, -1);
        queue<int> q;
        dist[i + n] = 0;
        q.emplace(i + n);
        while(!q.empty()){
            int u = q.front();
            q.pop();
            //cout << u << " : ";
            if(u >= n && table[i][u - n] == -1) table[i][u-n] = dist[u] / 2 + 1;
            for(int v: g[u]){
                //cout << v << " ";
                if(dist[v] != -1) continue;
                dist[v] = dist[u] + 1;
                q.emplace(v);
            }
            //cout << "\n";
        }
    }
    
    // for(int i = 0 ; i < k; i++) {
    //     for(int j = 0; j < k; j++) cout << table[i][j] << " ";
    //     cout << "\n";
    // }

    while(q--){
        int s,e;
        cin >> s >> e;
        s--,e--;

        int minv = 1000;

        for(int i = 0; i < k; i++){
            if(st[s][i] == '0') continue;
            for(int j = 0; j < k; j++){
                if(st[e][j] =='0' || table[i][j] == -1) continue;
                minv = min(minv, table[i][j]);
            }
        }
        if(s==e) minv = 0;
        if(minv == 1000) minv = -1;
        cout << minv << "\n";
    }
}