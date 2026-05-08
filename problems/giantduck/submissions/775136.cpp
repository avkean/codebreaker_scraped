#include<bits/stdc++.h>
using namespace std;
const long long MOD=10000007;
long long modpow(long long a,long long b)
{
	a%=MOD;
	long long r=1;
	while(b)
	{
		if(b&1) r=r*a%MOD;
		a=a*a%MOD;
		b>>=1;
	}
	return r;
}
int main()
{
	long long n;
	cin>>n;
	int L=0;
	while((1LL<<L)<=n) L++;
	vector<vector<long long>> C(L+1,vector<long long>(L+1));
	for(int i=0;i<=L;i++)
	{
		C[i][0]=C[i][i]=1;
		for(int j=1;j<i;j++)
		{
			C[i][j]=C[i-1][j-1]+C[i-1][j];
		}
	}
	vector<long long> cnt(L+1);
	for(int k=0;k<=L;k++)
	{
		int ones=0;
		for(int i=L-1;i>=0;i--)
		{
			if(n&(1LL<<i))
			{
				int need=k-ones;
				if(need>=0&&need<=i) cnt[k]+=C[i][need];
				ones++;
			}
		}
		if(ones==k) cnt[k]++;
	}
	long long ans=1;
	for(int k=1;k<=L;k++)
	{
		if(cnt[k]) ans=ans*modpow(k,cnt[k])%MOD;
	}
	cout<<ans;
}
