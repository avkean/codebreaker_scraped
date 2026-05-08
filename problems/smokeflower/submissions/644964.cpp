// Codeforces 2075F is basically this
#include <bits/stdc++.h>
using namespace std;
struct fenwick {
	int n;
	vector<int> v;
	fenwick(int _n): n(_n+1), v(_n+1,0) {}
	void up(int x, int u) {
		for(;x<n;x+=(x&(-x)))
			v[x] += u;
	}
	int qry(int x) {
		int ans = 0;
		for(;x;x-=(x&(-x)))
			ans += v[x];
		return ans;
	}
};
int main() {
	int t = 1;
	while(t--) {
		int n;
		cin >> n;
		vector<int> a(n), b(n);
		for(int i=0;i<n;i++)
			cin >> a[i];
		auto cst = [n,l=0,r=-1,fw=fenwick(n),&a](int lft, int rgt) mutable -> long long {
			if(a[lft] < a[rgt])
				return -1;
			while(l>lft+1)
				fw.up(a[--l],1);
			while(r<rgt-1)
				fw.up(a[++r],1);
			while(l<lft+1)
				fw.up(a[l++],-1);
			while(r>rgt-1)
				fw.up(a[r--],-1);
			return 1 + 2 * (fw.qry(a[lft])-fw.qry(a[rgt]));
		};
		vector<int> imptl={0}, imptr={n-1};
		for(int i=0;i<n;i++)
			if(a[i] > a[imptl.back()])
				imptl.push_back(i);
		for(int i=n;i--;)
			if(a[i] < a[imptr.back()])
				imptr.push_back(i);
		reverse(imptr.begin(),imptr.end());
		int x = imptl.size(), y = imptr.size();
		pair<int,int> dp[y];
		fill(dp,dp+y,make_pair(-1000000,-1));
		for(int i=(1<<19);i>>=1;)
			for(int j=i-1;j<y;j+=2*i)
				for(int l=(j==i-1?0:dp[j-i].second);l<=(j+i>=y?x-1:dp[j+i].second)&&imptl[l]<=imptr[j];l++)
					dp[j]=max(dp[j],{cst(imptl[l],imptr[j]),l});
		long long tot = 0;
		fenwick fw(n);
		for(int i=n;i--;) {
			tot += fw.qry(a[i]);
			fw.up(a[i], 1);
		}
		cout << tot + 1 - max(1,max_element(dp,dp+y)->first) << "\n";
	}
}