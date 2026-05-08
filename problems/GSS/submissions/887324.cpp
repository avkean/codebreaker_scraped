#include <bits/stdc++.h>
using namespace std;

int main(){
    long long n, euros = 0, quarters = 0;
    cin >> n;
    vector<long long> toblerones(n);
    for(int i = 0; i < n; i++) cin >> toblerones[i];
    sort(toblerones.begin(), toblerones.end());
    for(long long i = (n - 1); i >= 0; i--){
        if (quarters == 3) {quarters = 0; continue;}
        else euros += toblerones[i];
        quarters += 1;
    }
    cout << euros;
}