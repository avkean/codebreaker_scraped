#include <bits/stdc++.h>
#define ll long long
#define pll pair<ll,ll>
using namespace std;
int main(){
    ios_base::sync_with_stdio(false);cin.tie(NULL);cout.tie(NULL);
    ll n,c,t;
	cin>>n>>c;
	if(n==1){
	    cin>>t;
	    cout<<t;
	    return 0;
	}
	ll d[n];
	for(ll i=0;i<n;++i)cin>>d[i];
	sort(d,d+n);
	if(c>=0){
	    for(ll i=0;i<n;++i)cout<<d[i]<<' ';
	    return 0;
	}
	cout<<d[n-1]<<' ';
	multiset<pll>a,b;
	auto ia=a.begin(),ib=b.begin();
	for(ll i=0;i<n;++i)a.insert(make_pair(d[i],i));
	ia=prev(a.end());
	for(auto i=next(a.begin());i!=prev(a.end(),2);++i)if(prev(i)->first-next(i)->first>=c)b.insert(*i);
	a.erase(ia);
	for(ll i=2;i<n;++i){
	    ib=b.lower_bound(make_pair(ia->first+c,0));
	    ia=(ib==b.end())?prev(a.end()):a.find(*ib);
	    if(ia==prev(a.end()))b.erase(*prev(ia));
	    else{
	        if(b.find(*next(ia))!=b.end()&&prev(ia)->first-next(ia,2)->first<c)b.erase(*next(ia));
	        if(b.find(*prev(ia))!=b.end()&&prev(ia,2)->first-next(ia)->first<c)b.erase(*prev(ia));
	    }
	    cout<<ia->first<<' ';
	    b.erase(*ia);
	    a.erase(ia);
	}
	cout<<(*a.begin()).first;
}