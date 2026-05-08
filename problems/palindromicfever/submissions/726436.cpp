#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 1e5+5;

ll N;
string S[maxn];
bool ispal[maxn];
ll sec[10],fst[11],sec2[10],fst2[10];

int main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> N;
    for(int i=0;i<N;i++) cin >> S[i];

    for(int i=0;i<N;i++){
        for(int j=1;j<S[i].size();j++){
            ispal[i] = ispal[i] || (S[i][j-1]==S[i][j]) || (j+1<S[i].size() && S[i][j-1]==S[i][j+1]);
        }
    }

    ll ans = 0;
    for(int i=0;i<N;i++){
        ll cur = 1;

        cur = max(cur,fst[S[i][0]-'0']+1);
        cur = max(cur,sec[S[i][0]-'0']+1);
        cur = max(cur,fst[S[i][1]-'0']+1);
        cur = max(cur,fst[10]+1);

        if(ispal[i]){
            cur = *max_element(fst,fst+11)+1;
            fst[10] = max(fst[10],cur);//universal
        }
        else{
            fst[S[i].back()-'0'] = max(fst[S[i].back()-'0'],cur);
            sec[S[i][S[i].size()-2]-'0'] = max(sec[S[i][S[i].size()-2]-'0'],cur);
        }
    }

    cout << *max_element(fst,fst+11) << '\n';
}