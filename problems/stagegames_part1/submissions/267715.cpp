#include <bits/stdc++.h>
using namespace std;

//#define int long long
#include "stagegames_part1.h"
#define ft fwerwrt
#define query qioherqoir
#define pi pair<int, int>
#define pii pair<int, pi>
#define fi first
#define se second
#ifdef _WIN32
#define getchar_unlocked _getchar_nolock
#endif
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

int tmp[100005], ft[100005];
void upd(int p, int v){
	for(;p<=100000;p+=(p & -p))ft[p] += v;
}
int query(int p){
	int sum = 0;
	for(;p;p-=(p & -p))sum += ft[p];
	return sum;
}
void play1(int N) {
	for(int i=0;i<=2*N;i++)ft[i] = tmp[i] = 0;
	int A[N];
	for(int i=0;i<N;i++)A[i] = i + 1;
	int E = ask1(A);
	tmp[N] = 1;
		upd(N, 1);
		for(int i=N;i>=3;i--){
			swap(A[i-1], A[0]);
			int x = ask1(A);
			if(x > E){
				//cout << x - E << " ";
				int diff = x - E - 1;
				diff /= 2;
				int s = N, e = 2 * N, ans = e + 1;
				while(s <= e){
					int m = (s + e)>>1;
					if(m-N + 1 - (query(m) - query(N-1)) >= diff + 1)ans = m, e = m - 1;
					else s = m + 1;
				}
				tmp[ans] = i;
				upd(ans, 1);
			}
			else{
				//cout << E - x << " ";
				int diff = E - x - 1;
				diff /= 2;
				int s = 1, e = N, ans = 0;
				while(s <= e){
					int m = (s + e)>>1;
					if(N - m + 1 - (query(N) - query(m-1)) >= diff + 1)ans = m, s = m + 1;
					else e = m - 1;
				}
				tmp[ans] = i;
				upd(ans, 1);
			}
			swap(A[i-1], A[0]);
		}
		int ans[N];
		//for(int i=1;i<=N;i++)cout << tmp[i] << " ";
		int os = 0, fst = 2 * N, lst = 0;
		for(int i=1;i<=2*N;i++){
			if(tmp[i]){
				os = i - 1;
				break;
			}
		}
		for(int i=1;i<=2*N;i++){
			if(tmp[i])fst = min(fst, i), lst = max(lst, i);
		}
		//for(int i=1;i<=2*N;i++)cout << tmp[i] << " ";
		if(lst - fst + 1 == N)for(int i=0;i<N;i++)ans[i] = (tmp[i+1 + os] == 0 ? 2 : tmp[i+1+os]);
		else{
			for(int i=1;i<=N;i++)tmp[i] = tmp[i+os];
			for(int i=1;i<=2*N;i++)ft[i] = 0;
			int cur = 0;
			for(int i=1;i<=N;i++){
				if(!tmp[i])continue;
				cur += (query(N) - query(tmp[i]));
				upd(tmp[i], 1);
			}
			if(cur == E - 1){
				ans[0] = 2;
				for(int i=2;i<=N;i++)ans[i-1] = tmp[i-1];
			}
			else{
				for(int i=1;i<=N;i++)ans[i - 1] = tmp[i];
				ans[N - 1] = 2;
			}
		}
		answer(ans);
}
