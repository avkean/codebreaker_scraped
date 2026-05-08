#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef long double ld;
typedef pair<int, int> pi;
typedef tuple<int, int, int> ti;
typedef tuple<int, int, int, int> qi;
typedef pair<ll, ll> pl;
typedef tuple<ll, ll, ll> tl;
typedef tuple<ll, ll, ll, ll> ql;

const ll INF = 1000000000000000000ll;
const ll MOD = 998244353ll;
const int BUCKET_SIZE = 244;

ll K, F[6], Q, N[100005], W[205], V[205], Ocnt, DP[1000005], DP2[6][1000005];
const ll P10[6] = {1, 10, 100, 1000, 10000, 100000};

int main()
{
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	
	cin >> K;
	
	for (ll p = 0; p < 6; p++)
	{
		cin >> F[p];
	}
	
	// 3(K-1) copies of F[p]
	ll b = 1;
	while (2 * b - 1 <= 3 * (K - 1))
	{
		for (ll p = 0; p < 6; p++)
		{
			Ocnt++;
			W[Ocnt] = b * 3 * P10[p];
			V[Ocnt] = b * F[p];
		}
		b <<= 1;
	}
	
	ll m = 3 * (K - 1) - (b - 1);
	for (ll p = 0; p < 6; p++)
	{
		Ocnt++;
		W[Ocnt] = m * 3 * P10[p];
		V[Ocnt] = m * F[p];
	}
	
	// check items
	/*
	for (ll i = 1; i <= Ocnt; i++)
	{
		cout << "i = " << i << ", W[i] = " << W[i] << ", V[i] = " << V[i] << endl;
	}
	cout.flush();
	*/
	
	// knapsack (K-1) numbers
	DP[0] = 0;
	
	for (ll j = 1; j <= 999999; j++)
	{
		DP[j] = -INF;
	}
	
	for (ll i = 1; i <= Ocnt; i++)
	{
		for (ll j = 999999; j >= W[i]; j--)
		{
			DP[j] = max(DP[j], DP[j - W[i]] + V[i]);
		}
	}
	
	// Kth number	
	
	for (ll j = 1; j <= 999999; j++)
	{
		DP2[0][j] = DP[j];
		
		for (ll d = 1; d <= 9 && d <= j; d++)
		{
			ll v = 0;
			if (d % 3 == 0) v = F[0] * d / 3;
			DP2[0][j] = max(DP2[0][j], DP[j - d] + v);
		}
	}
	
	for (ll p = 1; p < 6; p++)
	{		
		for (ll j = 1; j <= 999999; j++)
		{
			DP2[p][j] = DP2[p - 1][j];
			
			for (ll d = 1; d <= 9 && d * P10[p] <= j; d++)
			{
				ll v = 0;
				if (d % 3 == 0) v = F[p] * d / 3;
				DP2[p][j] = max(DP2[p][j], DP2[p - 1][j - d * P10[p]] + v);
			}
		}
	}
	
	cin >> Q;
	
	for (ll q = 1; q <= Q; q++)
	{
		cin >> N[q];
		cout << DP2[5][N[q]] << "\n";
	}
	
	return 0;
}




