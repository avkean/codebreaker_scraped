
#include <bits/stdc++.h>
using namespace std;

int main() {
	int K,Q;
    cin>>Q>>K;
    int x;
    int a;
    priority_queue <int> pq;
    for(int i = 0;i<Q;i++){
        cin>>x;
        if(x==1){
            cin>>a;
            if(a < K){
                pq.push(a);
            }
        }
        if(x==2){
            cout<<pq.top()<<"\n";
            pq.pop();
        }
    }
}
