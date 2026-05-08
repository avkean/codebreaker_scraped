#include <bits/stdc++.h>
using namespace std;

int main() {
    int n,m;
    cin >> n >> m;
    priority_queue<int> pq;
    for(int i=0;i<n;i++){
        int x;
        cin >> x;
        pq.push(x);
    }
    while(m--){
        int top = pq.top();
        if(top == 1) break;
        pq.pop();
        int halved = (top+1)/2;
        pq.push(halved);
    }
    cout << pq.top();
}