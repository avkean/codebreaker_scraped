// Source: https://usaco.guide/general/io

#include <bits/stdc++.h>
using namespace std;

int main() {
	long long n, x, y; cin >> n >> x >> y;
    vector<long long> trips;
    long long sum = 0;
    for(int i = 0;i < n; i++){
        long long trip; cin >> trip;
        trips.push_back(trip);
    }
    for(int i = 0;i < n;i++){
        if(x * trips[i] < y){
            sum+= x*trips[i];
        }else{
            sum+= y;
        }
    }
    cout << sum;

}
