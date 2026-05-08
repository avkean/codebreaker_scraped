#include <bits/stdc++.h>
using namespace std;
#define int long long 
#define endl '\n'

signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    set<char> s;
    s.insert('a');
    s.insert('e');
    s.insert('i');
    s.insert('o');
    s.insert('u');
    int n; cin >> n;
    string w;
    int g,h;
    priority_queue<int> pq;
    for (int i=0; i<n; i++){
        cin >> w;
        g=0, h=0;
        for (int j=0; j<(int)w.size()-1; j++){
            if (s.find(w[j]) != s.end() && s.find(w[j+1]) != s.end()){
                if (w[j] == w[j+1]) g++;
                else h++;
            }
        }
        pq.push(abs(g-h));
    }
    cout << pq.top();
}