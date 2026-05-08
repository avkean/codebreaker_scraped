#include <bits/stdc++.h>
using namespace std;

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    long long n;
    cin >> n;
    vector<long long> h(n);
    stack<long long> s;
    vector<long long> result(n);
    for (long long i = 0; i < n; i++){
        cin >> h[i];
    }
    for (long long i = n - 1; i >= 0; i--){
        while (not s.empty() and h[s.top()] < h[i]){
            s.pop();
        }
        if (not s.empty()){
            result[i] = s.top() + 1;
        } else {
            result[i] = 0;
        }
        s.push(i);
    }
    for (auto r : result){
        cout << r << ' ';
    }
    return 0;
}