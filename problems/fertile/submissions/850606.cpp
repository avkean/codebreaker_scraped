#include <bits/stdc++.h>
using namespace std;
#define int long long
#define f first
#define s second
#define pb push_back
#define sz(x) 
using pii = pair<int, int>;
struct Line {
	int m, c, id; // y = m*x + c, extra index = id

	Line() {}
	Line(int _m, int _c, int _id) : m(_m), c(_c), id(_id) {}

	int eval(int x) const {
		return m * x + c;
	}
};
struct MonotoneCHT {

    deque<Line> dq;

    // x-coordinate of intersection of lines a and b
    // only used for comparison; long double is usually fine in contest settings
    long double intersectX(const Line& a, const Line& b) const {
        return (long double)(b.c - a.c) / (a.m - b.m);
    }

    // clear hull
    void clear() {
        dq.clear();
    }

    // insert line y = m*x + c with attached id
    //
    // This version is for MIN queries.
    // Assumptions:
    // 1) slopes are inserted in monotone order (same direction consistently)
    // 2) query x's are nondecreasing
    //
    // Equal slopes:
    // - keep the one with smaller intercept (better for min)
    // - if tied, keep the earlier one currently in the deque
    void add(int m, int c, int id) {
        Line l(m, c, id);

        // handle equal slopes
        while (!dq.empty() && dq.back().m == m) {
            if (dq.back().c > c) dq.pop_back(); // new line is better
            else return; // old line is better or equal
        }

        // remove useless last line
        while (dq.size() > 1) {
            int s = (int)dq.size();
            // if intersection(prev,last) >= intersection(last,new),
            // then "last" is never optimal
            if (intersectX(dq[s - 2], dq[s - 1]) >= intersectX(dq[s - 1], l))
                dq.pop_back();
            else
                break;
        }

        dq.push_back(l);
    }

    // query minimum at x
    // Assumption: queried x values are nondecreasing over time.
    // Returns {minimum value, id of chosen line}

    pii query(int x) {
        assert(!dq.empty());

        while (dq.size() > 1) {
            if (dq[0].eval(x) > dq[1].eval(x)) dq.pop_front();
            else break;
        }
        return {dq[0].eval(x), dq[0].id};
    }

    // same as query(), but returns the full best line
    Line queryLine(int x) {
        assert(!dq.empty());

        while (dq.size() > 1) {
            if (dq[0].eval(x) > dq[1].eval(x)) dq.pop_front();
            else break;
        }
        return dq[0];
    }

    bool empty() const {
        return dq.empty();
    }

    int size() const {
        return (int)dq.size();
    }
};

const int maxn=200005;
int n,k;
int x[maxn], ps[maxn];
pair<int,int> dp[maxn];
MonotoneCHT hull;
pair<int,int> solve(int l){
	for(int i=0;i<maxn;i++) dp[i]={1e18, 0};
	dp[0]={0, 0};
	// reset hull 
	hull.clear();
	for(int i=1;i<=n;i++){
		hull.add(-x[i-1], (i-1) * x[i-1] - ps[i-1] + dp[i-1].f, dp[i-1].s);
		//root->upd(line(-x[i-1], (i-1) * x[i-1] - ps[i-1] + dp[i-1].f, dp[i-1].s));
		auto [res, id]=hull.query(i-1);
		dp[i]={ps[i-1] + res + l, id + 1};
		//printf("bestm %lld, c %lld, s %lld, i %lld, dp cost %lld segments %lld\n", best.m, best.c, best.s, i,  dp[i].f, dp[i].s);
	}
	return dp[n];
}

signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	/*root=new node(0, 10);
	root->upd(line(1, 0, 5));
	root->upd(line(1, 0, 2));
	line best=root->qry(4);
	cout<<best(4)<<" " << best.s;
	return 0;*/
	cin>>n>>k;
	n++, k++;
	set<int> s;
	for(int i=1;i<n;i++){
		cin>>x[i];
		s.insert(x[i]);
		ps[i]=x[i] + ps[i-1];
	}
	x[n]=1e18;
	/*int lam=4;
	pair<int,int> res=solve(lam);
	printf("penalty %lld, cost %lld, segments used %lld\n", lam, res.f, res.s);
	return 0;*/
	int lo=-1, hi=1e18, m;
	pair<int,int> ans;
	while(lo + 1 < hi){
		m=(lo+hi)/2;
		pair<int,int> ret=solve(m);
		//printf(" m %lld, cost %lld, seg %lld\n", m, ret.f, ret.s);
		if(ret.s <= k){
			ans=ret;
			hi=m;
		}
		else {
			lo=m;
		}
	}
	//cout<<s.size()<<endl;
	//cout<<lo<<" "<<k<<" "<<ans.s<<endl;
	cout<<-(k) * hi +  ans.f;
}
