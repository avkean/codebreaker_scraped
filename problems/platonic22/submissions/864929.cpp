#include <bits/stdc++.h>
using namespace std;

int main() {
	int Q;
    cin>>Q;
    long long x;
    long long ans;
    for(int i = 0; i<Q; i++){
        cin>>x;
        ans = (x - x/13)*60;
        cout<<ans<<"\n";
    }
}
