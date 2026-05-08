#include <bits/stdc++.h>
using namespace std;

int main() {
	int N,Q,x,a;
    cin>>N>>Q;
    set<int> s;
    s.insert(-1);
    s.insert(N+2);
    int ans = (N+1)/2;
    cout<<ans<<"\n";
    for(int i = 0; i<Q; i++){
        cin>>x;
        if(x == 1){
            cin>>a;
            auto it = s.lower_bound(a);
            ans -= (*it - *prev(it)-2)/2;
            ans += (a-*prev(it)-2)/2 + (*it-a-2)/2;
            s.insert(a);
        }
        if(x==2){
            cin>>a;
            auto it = s.upper_bound(a);
            ans += (*it-*prev(prev(it))-2)/2;
            ans -= (a-*prev(prev(it))-2)/2+(*it-a-2)/2;
            s.erase(a);        
        }
        cout<<ans<<"\n";
    }
    
}
