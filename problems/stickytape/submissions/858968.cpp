//Segment Tree is a State of Mind
#include <bits/stdc++.h>
using namespace std;
#define debug(x) cerr<<#x<<" is "<<x<<endl;
#define debugp(x,y) cerr<<#x<<' '<<#y<<" is "<<x<<' '<<y<<endl;
#define debugl(x) cerr<<#x<<" is ";for(auto p:x)cerr<<p<<" ";cerr<<endl;
#define debugpl(x) cerr<<#x<<" is ";for(auto p:x)cerr<<p.first<<" "<<p.second<<" , ";cerr<<endl;

#define int long long
typedef vector<int> vi;
typedef pair<int,int> pii;
typedef pair<int,pii> ipii;
#define pb push_back
#define fi first
#define se second
#define sz(x) (int)(x).size()
#define rdint(x,y) rnd()%(y-x+1)+x

const int inf=4e18+5;
const int mod=1e9+7;
const int mod2=998244353;
const int mod3=1e9+9;
const int maxn=2e5+5;

signed main(){
	ios_base::sync_with_stdio(0);cin.tie(0);
	int l,n;cin>>l>>n;
	int a[n];
	for(int i=0;i<n;i++)cin>>a[i];
	queue<int> q1,q2;
	sort(a,a+n);
	for(int i=0;i<n;i++)q1.push(a[i]);
	int ans=0;
	while(sz(q1)+sz(q2)>1){
		int t1=1,t2=1;
		int b=0;
		if(sz(q1)&&sz(q2)){
			//debugp(q1.front(),q2.front());
			if(q1.front()<=q2.front())t1=1;
			else t1=2;
			if(t1==1){
				b+=q1.front();
				q1.pop();
			}else{
				b+=q2.front();
				q2.pop();
			}
		}else if(sz(q1)){
			t1=1;
			b+=q1.front();
			q1.pop();
		}else{
			t1=2;
			b+=q2.front();
			q2.pop();
		}
		if(sz(q1)&&sz(q2)){
			//debugp(q1.front(),q2.front())
			if(q1.front()<=q2.front())t2=1;
			else t2=2;
			if(t2==1){
				b+=q1.front();
				q1.pop();
			}else{
				b+=q2.front();
				q2.pop();
			}
		}else if(sz(q1)){
			t2=1;
			b+=q1.front();
			q1.pop();
		}else{
			t2=2;
			b+=q2.front();
			q2.pop();
		}
		ans+=b;
		//debugp(t1,t2)
		//debug(b)
		q2.push(b);
	}
	cout<<ans<<'\n';
}
