#include <bits/stdc++.h>
using namespace std;
#define int long long 
void debug_out() {cerr<<endl;}
template <typename Head, typename... Tail>
void debug_out(Head _H, Tail... _T) {cerr<<" "<<to_string(_H);debug_out(_T...);}
#define debug(...) cerr<<"["<<#__VA_ARGS__<<"]:",debug_out(__VA_ARGS__)
const int MAXN = 100005;
const int inf=1000000500ll;
const int oo =1000000000000000000ll;
const int MOD = (int)1e9 + 7;
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
typedef pair<int,int> pi;
int n;
int A[MAXN];
const int G=15;
double dp[(1<<G)+5];
int P[MAXN][16];
int S[MAXN][16];
int pre[MAXN][16];
int preS[MAXN][16];
int sufS[MAXN][16];
int lst[MAXN];
int nxt[MAXN];
vector<int> V[MAXN];

int nc2(int x){
	return x*(x-1)/2;
}
int32_t main() 
{
	ios_base::sync_with_stdio(0); cin.tie(0);
	string str; cin >> str;
	n=str.size();
	for(int i=1;i<=n;i++)nxt[i]=n+1;
	for(int i=1;i<=n;i++){
		A[i] = str[i-1]-'A';
		if(V[A[i]].size()){
			lst[i] = V[A[i]].back();
			nxt[lst[i]]=i;
		}
		V[A[i]].push_back(i);
	}
	for(int i=1;i<=n;i++){
		for(int j=0;j<G;j++){
			P[i][j]=P[i-1][j];
		}
		P[i][A[i]]++;
		for(int j=0;j<G;j++){
			preS[i][j] = preS[lst[i]][j] + P[i][j]; // we want the accumulation of the prefix sums
		}
	}


	for(int i=n;i>=1;i--){
		for(int j=0;j<G;j++){
			S[i][j]=S[i+1][j];
		}
		S[i][A[i]]++;
		for(int j=0;j<G;j++){
			sufS[i][j] = sufS[nxt[i]][j] + S[i][j];
		}
		
	}


	for(int bm = 1; bm<(1<<G); bm++){
		dp[bm]=oo;

		vector<int> bits;
		for(int j=0;j<G;j++){
			if(bm&(1<<j)){
				bits.push_back(j);
			}
		}
		for(int j=0;j<G;j++){
			if(bm&(1<<j)){ // this is the newest element
				int obm=bm^(1<<j);
				if(V[j].empty()){
					dp[bm]=min(dp[bm],dp[obm]);
					continue;
				}
				
				int lo=-1,hi=V[j].size();
				while(lo<hi-1){
					int mid=(lo+hi)/2;
					int idx=V[j][mid];
					double lf=0,rg=0;
					for(auto b:bits){
						if(b^j){
							lf+=P[idx-1][b];
							rg+=S[idx+1][b];
						}
					}

					lf += (double)mid * 0.5;
					rg += (double)((int)V[j].size()-mid-1) * 0.5;
					if(lf<=rg)lo=mid;
					else hi=mid;
				}
				for(int idx=lo-5;idx<=lo+5;idx++){ // this is the last idx of the left boarders
					if(idx<-1 || idx>=(int)V[j].size())continue;
					double cost = 0;
					for(auto b:bits){
						if(b^j){

							if(idx!=-1)cost+=preS[V[j][idx]][b];
							if(idx+1<(int)V[j].size())cost+=sufS[V[j][idx+1]][b];
						}
					}

					cost+=(double)nc2(idx+1) * 0.5;

					cost+=(double)nc2((int)V[j].size()-1-idx) * 0.5;

					dp[bm]=min(dp[bm],dp[obm]+cost);
				}
			}

		}


	}
	cout<<fixed<<setprecision(10);
	cout<<dp[(1<<G)-1];
}

