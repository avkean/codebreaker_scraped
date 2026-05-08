#include <bits/stdc++.h>
using namespace std;
#define int long long
#define elif else if

void solve() {
    int n, temp;
    
    cin >> n;
    map <int, deque <int>> Map;
    vector <pair <int, int>> Temp(n);
    vector <int> Vec(n);
    set <int> Set;
    for (int j=0; j<n; j++){
        cin >> temp;
        Temp[j].first = temp;
        Set.insert(temp);
        Vec[j] = temp;
    }
    for (int j=0; j<n; j++){
        cin >> temp;
        Temp[j].second = temp;
    }

    for (int j=0; j<n; j++){
        Map[Temp[j].first].push_back(Temp[j].second);
    }

    for (int x : Set){
        sort(Map[x].begin(), Map[x].end());
    }
        
    int max = 0;
    for (int j=0; j<n; j++){
        if (Map[Vec[j]].front()>=max){
            max = Map[Vec[j]].front();
            Map[Vec[j]].pop_front();
        }
        else {
            cout << "No" << "\n"; return;
        }
    }

    cout << "Yes" << "\n";
}

signed main() {
	int t;
    cin >> t;

    for (int i=0; i<t; i++){
        solve();
    }   
}
