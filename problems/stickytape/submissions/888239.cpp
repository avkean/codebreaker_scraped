//#pragma GCC optimize("O3, unroll-loops")
//#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#include <bits/stdc++.h>
#define ll long long
#define vll vector<ll>
#define pll pair<ll,ll>
#define fir first
#define sec second
#define pushf push_front
#define pushb push_back
#define popf pop_front
#define popb pop_back
#define mp make_pair
#define all(a) a.begin(),a.end()
#define f(a) for(ll _ = 0; _<a; _++)
#define fa(i,a) for(ll i = 0; i<a; i++)
#define fab(i,a,b) for(ll i = a; i<b; i++)
#define rf(a) for(ll _ = (a)-1; _>=0; _--)
#define rfa(i,a) for(ll i = (a)-1; i>=0; i--)
#define rfab(i,a,b) for(ll i = (b)-1; i>=a; i--)
#define inf LLONG_MAX/2
#define ninf LLONG_MIN/2

using namespace std;

int main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	ll n, m; cin>>n>>m;
	vll arr(m); fa(i,m) cin>>arr[i];
	sort(all(arr));
	deque <ll> d;
	ll res = 0;
	ll i = 0;

	while(i<m||!d.empty()){
		ll temp = 0, counter = 0;
		if(i>=m&&d.empty()){
			
		}else if((i<m&&d.empty())){
			temp += arr[i];
			i++;
			counter++;
		}else if((!d.empty()&&i>=m)){
			temp += d.front();
			d.popf();
			counter++;
		}else if(arr[i]<d.front()){
			temp += arr[i];
			i++;
			counter++;
		}else if(arr[i]>=d.front()){
			temp += d.front();
			d.popf();
			counter++;
		}
	
		if(i>=m&&d.empty()){
			
		}else if((i<m&&d.empty())){
			temp += arr[i];
			i++;
			counter++;
		}else if((!d.empty()&&i>=m)){
			temp += d.front();
			d.popf();
			counter++;
		}else if(arr[i]<d.front()){
			temp += arr[i];
			i++;
			counter++;
		}else if(arr[i]>=d.front()){
			temp += d.front();
			d.popf();
			counter++;
		}
		if(counter==2){
			res += temp;
			d.pushb(temp);
		}
	}
	cout<<res<<"\n";
	return 0;
}
