#include <bits/stdc++.h>
//#include "bits_stdc++.h"
#define f first
#define s second
#define mp make_pair
#define pb push_back
#define lb lower_bound
#define ub upper_bound
#define show(x) cerr << #x << " is " << x << endl;
#define show2(x,y) cerr << #x << " is " << x << " " << #y << " is " << y << endl;
#define show3(x,y,z) cerr << #x << " is " << x << " " << #y << " is " << y << " " << #z << " is " << z << endl;
using namespace std;
typedef long long ll;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<ll, pi> pii;
ll n;
struct node{
    ll s, e, m; //range is [s,e], m is the middle point
    ll val; //sum of [s,e]
    ll lazy; //lazy tag of [s,e]
    ll pos;
    node *l, *r; //create two children l and r, where l is [s,m] and [m+1,e]
    node (ll S, ll E){ //constructor called node
       s = S, e = E, m = (s+e)/2;
       val = e-n; //initially all values are 0
       pos = e;
       lazy = 0; //lazy tag of 0 will mean there is no update (sentinel value)
       if (s!=e) {l = new node(s, m), r = new node(m+1, e);}

	}
 
    void propogate(){
       if (lazy==0) return; //nothing happens
       val+=lazy; //(e-s+1) is the length of the range
       if (s != e){ //not a leaf, send lazy tags to children
           l->lazy+=lazy;
           r->lazy+=lazy;
       }
       lazy=0; //set our lazy tag value back to the sentinel
    }
    void update(ll S, ll E, ll V){ //increment [S,E] by V
       if(s==S && e==E) lazy += V; //update covers range, update lazy tag
       else{ //go we have to go deeper
           if(E <= m) l->update(S, E, V); //[S,E] is in the left child
           else if (m < S) r->update(S, E, V); //[S,E] is in the right child
           else l->update(S, m, V),r->update(m+1, E, V);
           l->propogate(),r->propogate();
		   if (l->val >= r-> val) val = l->val, pos = l-> pos;
		   else val = r->val, pos = r-> pos;
       }
    }
    pi query(ll S, ll E){
       propogate(); //remember to propogate
       if(s == S && e == E) return mp(val, pos); //case 1
       if(E <= m) {return l->query(S, E); }//case 2, recurse to left child
       else if(S >= m+1) {return r->query(S, E);} //case 3, recurse to right child
       else  //case 4, split the query range, recurse to both childs
       {
			pi left = l->query(S, m), right =  r->query(m+1, E);
			if (left.f>=right.f) return left;
			else return right;
	   }
   }
} *root;

int main()
{
	cin.tie(nullptr);
	cout.tie(nullptr);
	ios::sync_with_stdio(false);
	ll s;
	cin >> n >> s;
	ll arr[n+1];
	ll hash[n+1];
	bool status[n+1];
	for (ll i=1; i<=n; ++i)
	{
		cin >> arr[i];
		hash[arr[i]] = i;
	}
	
	root =  new node(1, n);
	for (ll i=1; i<n; ++i) {status[i]=false;}
	status[n] = true;
	for (ll i=n; i>=1; i--)
	{
		if (arr[i]+1<=n && hash[arr[i]+1]>hash[arr[i]])
		{
			status[arr[i]] = true;
			root->update(1, arr[i], 1);
		}
	}
	cout << (root->query(1,n)).s-1 << endl;
	while (s--)
	{
		ll x, y;
		cin >> x >> y;
		ll atx = arr[x], aty = arr[y];
		if (atx!=n && status[atx])
		{
			if (hash[atx+1]>x && hash[atx+1]<=y)
			{
				status[atx] = false;
				root->update(1, atx, -1);
				//cout << "Disable " << atx << endl;
			}
		}
		if (atx!=1 && !status[atx-1])
		{
			if (hash[atx-1]>x && hash[atx-1]<=y) 
			{
				status[atx-1] = true;
				root-> update(1, atx-1, 1);
				//cout << "enable " << atx-1 << endl;
			}
		}
		if (!status[aty])
		{
			if (hash[aty+1]<y && hash[aty+1]>=x)
			{
				status[aty] = true;
				root->update(1, aty, 1);
				//cout << "enable " << aty << endl;
			}
		}
		if (aty!=1 && status[aty-1])
		{
			if (hash[aty-1]<y && hash[aty-1]>=x) 
			{
				status[aty-1] = false;
				root-> update(1, aty-1, -1);
				//cout << "Disable " << aty-1 << endl;
			}
		}
		ll save = arr[x];
		arr[x] = arr[y];
		arr[y] =save;
		hash[atx] = y;
		hash[aty] = x;
		cout << (root->query(1,n)).s-1 << endl;
	}
	
	return 0;
}