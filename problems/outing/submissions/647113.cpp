//imagine using seggs tree :p

#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 3e5+5;

ll N,Q,a[maxn];
set<ll> inc,_dec;
int main(){
	ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin >> N >> Q;
	for(int i=0;i<N;i++) cin >> a[i];

	for(int i=1;i<N;i++){
		if(a[i-1]<a[i]) inc.insert(i);
		else if(a[i-1]>a[i]) _dec.insert(i);
	}
	inc.insert(INT_MIN);
	inc.insert(INT_MAX);
	_dec.insert(INT_MIN);
	_dec.insert(INT_MAX);

	while(Q--){
		ll cmd,l,r;cin >> cmd >> l >> r;
		if(cmd==0){
			++l;
			ll incst = *inc.lower_bound(l);
			ll inced = *(--inc.upper_bound(r));
			ll decst = *_dec.lower_bound(l);
			ll deced = *(--_dec.upper_bound(r));

			if(inced < incst) incst = inced = INT_MIN;
			if(deced < decst) decst = deced = INT_MAX;

			if(inced < decst) printf("Yes\n");
			else printf("No\n");

			
		}
		else if(cmd==1){
			if(l>0){
				if(a[l-1]<a[l]) inc.erase(l);
				else if(a[l-1]>a[l]) _dec.erase(l);
			}
			if(l<N-1){
				if(a[l]<a[l+1]) inc.erase(l+1);
				else if(a[l]>a[l+1]) _dec.erase(l+1);
			}
			a[l] = r;
			if(l>0){
				if(a[l-1]<a[l]) inc.insert(l);
				else if(a[l-1]>a[l]) _dec.insert(l);
			}
			if(l<N-1){
				if(a[l]<a[l+1]) inc.insert(l+1);
				else if(a[l]>a[l+1]) _dec.insert(l+1);
			}
		}
	}
}