#include <bits/stdc++.h>

using namespace std;

#define int long long
#define pb push_back
#define elif else if
#define haruka ios_base::sync_with_stdio(false);cin.tie(0);cout.tie(0);
#define pqa priority_queue<int, vector<int>,greater<int> >
#define f(i,n) for(int i = 0; i < n;i++)
#define endl "\n"
#define sz(x) ((int)x.size())
#define all(v) (v).begin(),(v).end()
#define pi pair<int,int>
#define mem(v,x) memset(v,(long long)(x), sizeof(v))
#define inf LLONG_MAX/20
int n;
vector<int> a,b;

bool check(int x){
	pqa v;
	f(i,n){
       //cout << i << endl;
		int diff = x - a[i];//the difference between the x and current size
        //cout << diff << endl;
		if(diff < 0) return false;
		int cur = diff/b[i];
	//	if(diff % b[i] != 0) cur += 1;
		//cout <<cur <<endl;
		v.push(cur);
	}
	f(i,n){
        if(v.top() < i){
           // cout << v.top() << ' ' << i << (v.top() > i) << endl;
            return false;
        }else{
            v.pop();
        }
    }
    return true;
}

void solve(){
	cin>>n;
	f(i,n){
		int ai,bi;cin>>ai>>bi;
        a.pb(ai);
        b.pb(bi);
	}
	int l = 0; int r = inf;
   // cout << check(8) << endl;
    
    while(l < r){
        int mid = (l+r)/2;
        if(check(mid)){
            r = mid;
        }else{
            l = mid + 1;
        }
    }
    cout << l;
    
}

signed main(){
	haruka;
	solve();
}
