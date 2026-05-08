#include <bits/stdc++.h>
// original source unknown
#include <vector>
namespace internal {
const int MOD = 998244353;
int exp(int a, int b) {return (b ? 1LL * exp(1LL*a*a%MOD,b>>1) * (b&1?a:1) % MOD : 1);}
void fft(std::vector<int> &rev, std::vector<int> &v, bool inv) {
	int sz = v.size();
	for(int i=1;i<sz;i++)
		if(i<rev[i])
			std::swap(v[i],v[rev[i]]);
	for(int len=2;len<=sz;len<<=1) {
		int root = exp(3,(inv?MOD-1-MOD/len:MOD/len));
		for(int i=0;i<sz;i+=len) {
			int w = 1;
			for(int j=0;j<len/2;j++) {
				int even=v[i+j],odd=1LL*v[i+j+len/2]*w%MOD;
				v[i+j]=even+odd;
				if(v[i+j]>=MOD)
					v[i+j]-=MOD;
				v[i+j+len/2]=even-odd;
				if(v[i+j+len/2]<0)
					v[i+j+len/2]+=MOD;
				w=1LL*w*root%MOD;
			}
		}
	}
	if(inv) {
		int szinv = exp(sz,MOD-2);
		for(int &x: v)
			x = 1LL * x * szinv % MOD;
	}
}
}
std::vector<int> convolution(std::vector<int> a, std::vector<int> b) {
	int fin = (int)a.size() + (int)b.size() - 1;
	if(std::min((int)a.size(),(int)b.size()) <= 10) {
		std::vector<long long> c(fin);
		for(int i=0;i<(int)a.size();i++)
			for(int j=0;j<(int)b.size();j++)
				c[i+j] += 1LL * a[i] * b[j];
		std::vector<int> res(fin);
		for(int i=0;i<(int)c.size();i++)
			res[i]=c[i]%internal::MOD;
		return res;
	}
	int n = 1;
	while(n < fin)
		n <<= 1;
	a.resize(n,0);
	b.resize(n,0);
	std::vector<int> rev(n,0);
	for(int i=1,j=0;i<n;i++) {
		int bt=n>>1;
		for(;j&bt;bt>>=1)
			j^=bt;
		rev[i]=(j^=bt);
	}
	internal::fft(rev,a,0);
	internal::fft(rev,b,0);
	for(int i=0;i<n;i++)
		a[i]=1LL*a[i]*b[i]%internal::MOD;
	internal::fft(rev,a,1);
	a.resize(fin);
	return a;
}
using namespace std;
const int MOD = 998'244'353;
int k;
vector<int> solve(long long l, long long r) {
	if(l/2-k-1<0) {
		int dp[r+2],pre[r+2];
		dp[0] = pre[0] = 1;
		for(int i=1;i<r+2;i++) {
			dp[i] = pre[i-1] - (i-k-2>=0?pre[i-k-2]:0);
			if(dp[i]<0)
				dp[i]+=MOD;
			pre[i]=(dp[i]+pre[i-1])%MOD;
		}
		return vector<int>(dp+l+1,dp+r+2);
	}
	vector<int> u = solve(l/2-k-1,(r-1)/2);
	int sz = u.size();
	vector<int> pref(sz+1);
	pref[0] = 0;
	for(int i=0;i<sz;i++)
		pref[i+1]=(pref[i]+u[i])%MOD;
	vector<int> res0 = convolution(vector<int>(u.begin(),u.begin()+k+1),u);
	vector<int> res1 = convolution(vector<int>(u.end()-k-1,u.end()),u);
	auto getVal = [&u,&l](long long x) {return u[x-(l/2-k-1)];};
	auto getSum = [&pref,&l](long long x, long long y) {
		int ans = pref[y-(l/2-k-1)+1]-pref[x-(l/2-k-1)];
		if(ans<0)
			ans+=MOD;
		return ans;
	};
	auto getRes0 = [&res0,&l](long long s) {
		return res0[s - 2 * (l/2 - k - 1)];
	};
	auto getRes1 = [&res1,&l,&r](long long s) {
		return res1[s - (l/2 - k - 1) - ((r+1)/2-k-1)];
	};
	vector<int> v(r-l+1,0);
	for(int i=0;i<=k;i++)
		v[0] = (v[0] + 1LL * getVal(l/2-1-i) * getSum((l+1)/2-1-(k-i),(l+1)/2-1)) % MOD;
	for(long long i=l+1;i<=(l/2)+((r+1)/2);i++) {
		v[i-l] = v[i-l-1];
		v[i-l] = (v[i-l] + 1LL * getVal(i-(l/2)-1) * getSum(l/2-k-1,l/2-1)) % MOD;
		(v[i-l] -= getRes0(i-k-3)) %= MOD;
	}
	for(long long i=(l/2)+((r+3)/2);i<=r;i++) {
		v[i-l] = v[i-l-1];
		v[i-l] = (v[i-l] + 1LL * getVal(i-((r+1)/2)-1) * getSum((r+1)/2-k-1,(r+1)/2-1)) % MOD;
		(v[i-l] -= getRes1(i-k-3)) %= MOD;
	}
	for(int &i: v)
		if(i < 0)
			i += MOD;
	return v;
}
int main() {
	long long n;
	cin >> n >> k;
	cout << solve(n,n)[0];
}