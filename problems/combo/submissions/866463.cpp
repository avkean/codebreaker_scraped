#include "combo.h"

#include <bits/stdc++.h>
using namespace std;
#pragma GCC optimize("O3","unroll-loops")

// defines
#define inf LLONG_MAX/20
#define fastio() ios_base::sync_with_stdio(false);cin.tie(0);cout.tie(0);
#define pb push_back
#define pf push_front
#define popb pop_back
#define popf pop_front
#define fr front
#define bk back
#define fi first
#define se second

// typedefs
typedef long long ll;
typedef long double ld;
typedef pair<ll,ll> pi;
typedef pair<string, ll> psi;
typedef pair<ll, pi> pii;
typedef pair<pi, pi> piii;

const int m=4;
const char bt[]={'A','B','X','Y'};

int guess(string s){
	int nextlen=s.length()+1;
	if(press(s+bt[0]+s+bt[1])>=nextlen){
		if(press(s+bt[0])==nextlen){
			return 0;
		}
		else{
			return 1;
		}
	}
	else{
		if(press(s+bt[2])==nextlen){
			return 2;
		}
		else{
			return 3;
		}
	}
}

string guess_sequence(int N) {
	int ans[m];
	for(int i=0;i<m;i++){
		ans[i]=i;
	}
	string s;
	int fl=guess(s);
	s+=bt[fl];
	swap(ans[fl],ans[m-1]);
	
	while((int)s.length()<N-1){
		random_shuffle(ans,ans+3);
		string temp=s+bt[ans[0]]+bt[ans[1]]+s+bt[ans[0]]+bt[ans[2]]+s+bt[ans[0]]+bt[ans[0]]+bt[ans[0]]+s+bt[ans[1]];
		int templen=press(temp);
		if(templen==(int)s.length()+3){
			s+=bt[ans[0]];
			s+=bt[ans[0]];
		}
		else if(templen==(int)s.length()+2){
			s+=bt[ans[0]];
		}
		else if(templen==(int)s.length()+1){
			s+=bt[ans[1]];
		}
		else{
			s+=bt[ans[2]];
		}
	}
	
	if((int)s.length()<N){
		int wlen=s.length()+1;
		if(press(s+bt[ans[0]]+s+bt[ans[1]])==wlen){
			if(press(s+bt[ans[0]])==wlen){
				s+=bt[ans[0]];
			}
			else{
				s+=bt[ans[1]];
			}
		}
		else{
			s+=bt[ans[2]];
		}
	}
	
	return s;
	
}
