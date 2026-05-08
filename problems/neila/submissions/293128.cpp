#include <bits/stdc++.h>
using namespace std;
#define int long long
int N, K;
vector<int> pwrs;
bool maintain[10000010];
int runsum;
int flag;
#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

int expo(int x, int k){
    if(k == 0){
        return 1;
    }
    else if(k == 1){
        return x;
    }
    int ret = expo(x, k/2);
    if(ret > 10000000LL){
		flag = false;
        return -1;
    }
    return ret * ret * ((k % 2) ? x : 1);
}

int32_t main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin >> N >> K;
	if(N == 1){
		cout << 1;
		return 0;
	}
    int thing = 2;
    bool brk = true;
    while(brk){
		flag = true;
        int t = expo(thing, K);
        if(!flag){
            brk = false;
        }
        else{
            pwrs.push_back(t);
            thing++;
        }
    }
    for(auto it: pwrs){
        for(int a=it; a<=10000000LL; a+=it){
            maintain[a] = true;
        }
    }
    int cnt = 1;
    for(int a=2; a<=10000000LL; a++){
		
        if(!maintain[a]){
            cnt++;
            if(cnt == N){
                cout << a;
                return 0;
            }
        }
    }
}