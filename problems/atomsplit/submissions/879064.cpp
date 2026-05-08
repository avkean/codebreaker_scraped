#include <bits/stdc++.h>
using namespace std;

int main(){
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    
    long long n, t;
    cin >> n >> t;
    
    priority_queue<long long> pq;
    for(int i = 0; i < n; i++){
        long long x; cin >> x;
        pq.push(x);
    }
    
    long long energy = 0;
    while(t-- && !pq.empty()){
        long long x = pq.top(); pq.pop();
        energy += x;
        if(x > 1){
            pq.push(x/2);
            pq.push(x/2);
        }
        // if x == 1: energy released, no new atoms
    }
    
    cout << energy << '\n';
}