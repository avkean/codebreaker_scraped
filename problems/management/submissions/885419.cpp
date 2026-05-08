#include <bits/stdc++.h>
using namespace std;

int main(){
    int n;
    cin >> n;
    multiset<int> ms;
    for (int i = 0; i < n-1; i++){
        int x;
        cin >> x;
        ms.insert(x);
    }
    
    for (int i = 1; i <= n; i++){
        cout << ms.count(i);
        cout << "\n";
    }
}