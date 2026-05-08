//whoever craft this ptoblem is nothing but sadistic
#include <bits/stdc++.h>
//#include <ext/pb_ds/assoc_container.hpp>
//#include <ext/pb_ds/tree_policy.hpp>
//#include "bits_stdc++.h"
#define f first
#define s second
#define pb push_back
#define mp make_pair
#define lb lower_bound
#define ub upper_bound
#define input(x) scanf("%lld", &x);
#define input2(x, y) scanf("%lld%lld", &x, &y);
#define input3(x, y, z) scanf("%lld%lld%lld", &x, &y, &z);
#define input4(x, y, z, a) scanf("%lld%lld%lld%lld", &x, &y, &z, &a);
#define print(x, y) printf("%lld%c", x, y);
#define show(x) cerr << #x << " is " << x << endl;
#define show2(x,y) cerr << #x << " is " << x << " " << #y << " is " << y << endl;
#define show3(x,y,z) cerr << #x << " is " << x << " " << #y << " is " << y << " " << #z << " is " << z << endl;
#define discretize(x) sort(x.begin(), x.end()); x.erase(unique(x.begin(), x.end()), x.end());
using namespace std;
//using namespace __gnu_pbds;
#define ordered_set tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update>
#define ordered_multiset tree<int, null_type, less_equal<int>, rb_tree_tag, tree_order_statistics_node_update>
typedef long long ll;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<ll, pi> pii;


struct line
{
	ll first, second, ind;
	line(ll a, ll b, ll c)
	{
		first = a, second = b, ind = c;
	}
};

ll fx(line eq , ll x)
{
	return eq.first*x + eq.second;
}
 

// This version returns where optimal point is reached also in a pair
pi qry(deque<line>& ch, ll x)
{
	while (ch.size()>1 && fx(ch[0], x)>fx(ch[1],x))
	{
		ch.pop_front();
	}
	return mp(fx(ch[0], x), ch[0].ind);
}
 
long double intersect(line a, line b)
{
	return (long double) (b.second-a.second)/(a.first-b.first);
}
 
void insert(deque<line>& ch, line eq)
{
	// This deal with edges case with same gradient inserted
	while (!ch.empty()&&ch.back().first==eq.first)
	{
		if (ch.back().second>eq.second){ch.pop_back();}
		else return;
	}
	while (ch.size()>1 && intersect(ch[ch.size()-1], eq) <=intersect(ch[ch.size()-2], eq))
	{
		ch.pop_back();
	}
	ch.push_back(eq);
}

struct node {
    int s, e, m; 
    deque<line> cht;
    node * l, * r; 
    node(int S, int E) { 
        s = S, e = E, m = (s + e) / 2;
        if (s != e) { 
            l = new node(s, m); 
            r = new node(m + 1, e); 
        }
    }
    void update(int X, line V) { 
		insert(cht, V);
        if (s == e) return;
        else { 
            if (X <= m) l -> update(X, V); 
            else r -> update(X, V); 
		}
    }
    pi query(int S, int E, ll x) {
        if (s == S && e == E) return qry(cht, x);
        else if (E <= m) return l -> query(S, E, x);
        else if (S >= m + 1) return r -> query(S, E, x);
        else return min(l -> query(S, m, x),  r -> query(m + 1, E, x));
    }
}* root;




int main()
{
	ll w;
	input(w);
	vector<pi> words(1, mp(0,0));
	vector<string> text(1, " ");
	string s;
	ll counter = 0;
	ll start = 0;
	while (cin >> s)
	{
		text.pb(s);
		counter++;
		words.pb(mp(0,0));
		words.back().f = start;
		start+=s.length() -	1;
		words.back().s = start;
		start+=2;
		
	}
	pi dp[counter+1];
	dp[0] = mp(0, 0);
	root = new node(0, counter);
	ll ind = 0;
	for (ll i=1; i<=counter; ++i)
	{
		root->update(i-1, line(-2*words[i].f, words[i].f*words[i].f + 2*words[i].f*(w-1) + dp[i-1].f, i-1));
		while (words[i].s - words[ind+1].f + 1>w) ind++;
		dp[i] = root->query(ind, i-1, words[i].s); 
		dp[i].f += (words[i].s+1-w)*(words[i].s+1-w);
	}
	ind = counter;
	vector<string> ans;
	while (ind!=0)
	{
		ll nxt = dp[ind].s;
		string ret = text[ind];
		for (ll i=ind-1; i>nxt; --i) ret+= " " + text[i];
		ans.pb(ret);
		ind = nxt;
	}
	reverse(ans.begin(), ans.end());
	for (string u: ans) cout << u << endl;

	return 0;
}

