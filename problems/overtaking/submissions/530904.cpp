#include "overtaking.h"
#include <bits/stdc++.h>
using namespace std;
#define int long long 
#define debug(x) if(0) cout << #x << " is " << x << endl;
const int maxN = 1005;
const int maxM = 1005;
int N, X, M;
deque<pair<int,int>> mono[maxN];
int arrivalTime[maxM][maxN];
int ordering[maxM][maxN];
vector<int> S;
vector<int> T;
int endTime[maxM][maxN]; // spse reach station i at same time as bus j, what time will i reach the end
void init(int32_t L, int32_t n, vector<long long> t, vector<int32_t> W, int32_t x, int32_t m, vector<int32_t> s)
{
    for(auto i:s) S.push_back(i);
	for(auto i:t) T.push_back(i);
    vector<int> Tprime;
    vector<int32_t> Wprime;
    for(int i=0;i<n;i++){
		if(W[i] > x){
			Tprime.push_back(T[i]);
			Wprime.push_back(W[i]);
		}
		else continue;
	}
	T = Tprime;
	W = Wprime;
	N = T.size();
    X = x;
    M = m;
    for(int i=0;i<N;i++) arrivalTime[0][i] = T[i];
    for(int i=1;i<M;i++){
        vector<pair<int, int>> sortLol;
        for(int j=0;j<N;j++){
            sortLol.push_back({arrivalTime[i - 1][j], j});
        }
        sort(sortLol.begin(), sortLol.end());
        for(int j=0;j<N;j++) ordering[i-1][j] = sortLol[j].second;
        int maxx = 0;
        int prev = 0;
        for(int j=0;j<N;j++){
            int expected = arrivalTime[i - 1][ordering[i-1][j]] + W[ordering[i-1][j]] * (S[i] - S[i - 1]);
            arrivalTime[i][ordering[i-1][j]] = max(maxx, expected);
            if(j == N-1 || arrivalTime[i-1][ordering[i-1][j]] != arrivalTime[i-1][ordering[i-1][j+1]]){
                for(int k=prev;k<=j;k++){
                    maxx = max(maxx, arrivalTime[i - 1][ordering[i-1][k]] + W[ordering[i-1][k]] * (S[i] - S[i - 1]));
                }
                prev = j + 1;
            }
        }
    }
    vector<pair<int, int>> sortLol;
    int i = M;
    for(int j=0;j<N;j++){
        sortLol.push_back({arrivalTime[i - 1][j], j});
    }
    sort(sortLol.begin(), sortLol.end());
    for(int j=0;j<N;j++) ordering[i-1][j] = sortLol[j].second;
    for(int i=0;i<N;i++){
		deque<pair<int, int>> mononono;
		for(int j=M-1;j>=0;j--){
			int x = ordering[j][i]; bool gud=true;
            if(i>0){
                if(arrivalTime[j][x] == arrivalTime[j][ordering[j][i - 1]]){
                    endTime[j][x] = endTime[j][ordering[j][i-1]];
                    gud=false;
                }
            }
			if(gud){
			auto lb = lower_bound(mononono.begin(), mononono.end(), make_pair(arrivalTime[j][x] - X * S[j], 0LL));
			if(lb == mononono.end()){
                endTime[j][x] = arrivalTime[j][x] + X * (S[M - 1] - S[j]);
                debug(j)
                debug(x);
            }
			else{
                debug(arrivalTime[j][x] - X * S[j])
                endTime[j][x] = endTime[(*lb).second][ordering[(*lb).second][i - 1]];
                // debug(j)
                // debug(x)
                // debug((*lb).first)
                // debug((*lb).second)
            }}
			if(i != 0){
				while(!mononono.empty() && mononono.front().first <= arrivalTime[j][ordering[j][i-1]] - S[j] * X){
					mononono.pop_front();
					if(mononono.empty()) break;
				}
				mononono.push_front({arrivalTime[j][ordering[j][i-1]] - S[j] * X, j});
                // debug("moononono")
                // for(auto x:mononono) debug(x.first)
                // debug('mas')
			}
		}
	}
    // debug("ordering")
    // for(int i=0;i<M;i++){
    //     for(int j=0;j<N;j++) cout << ordering[i][j] << " ";
    //     cout << '\n';
    // }
//     debug("arrivalTime")
//     for(int i=0;i<M;i++){
//         for(int j=0;j<N;j++) cout << arrivalTime[i][j] << " ";
//         cout << '\n';
//     }
//     // debug("endTime")
// 	for(int i=0;i<M;i++){
//         for(int j=0;j<N;j++) cout << endTime[i][j] << " ";
//         cout << '\n';
//     }
    // debug("lol")
    for(int i=0;i<=N;i++){
        for(int j=M-1;j>0;j--){
            if(i != 0){
				while(!mono[i].empty() && mono[i].front().first <= arrivalTime[j][ordering[j][i-1]] - S[j] * X){
					mono[i].pop_front();
					if(mono[i].empty()) break;
				}
				mono[i].push_front({arrivalTime[j][ordering[j][i-1]] - S[j] * X, j});
                // debug("moononono")
                // for(auto x:mono[i]) debug(x.first)
                // debug('mas')
			}
        }
    }
	sort(T.begin(), T.end());
}

long long arrival_time(long long Y)
{
    debug("died")
   
    for(auto i:T) debug(i)
    int num = lower_bound(T.begin(), T.end(), Y) - T.begin();
    auto lb = lower_bound(mono[num].begin(), mono[num].end(), make_pair(Y, 0LL));
    debug(num)
    if(lb == mono[num].end()){
        debug("0")
        debug(num)
        return Y + X * (S[M - 1]);
    }
    else{
        for(auto i:mono[num]){
            debug(i.first)
            debug(i.second)

        }
        debug(Y - X * S[0])
        debug(endTime[(*lb).second][ordering[(*lb).second][num - 1]])
        return endTime[(*lb).second][ordering[(*lb).second][num - 1]];
        // debug(j)
        // debug(x)
        // debug((*lb).first)
        // debug((*lb).second)
    }
    return 0;
}