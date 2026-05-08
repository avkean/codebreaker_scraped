#include "Bob.h"
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define pii pair<int, int>
#define mp make_pair
#define pb push_back
#define fi first
#define se second

pii chinese_remainder_theorem(pii a, pii b){
	if (b.se>a.se)swap(a, b);
	int aa=-1, bb=-1;
	for (int c=a.fi; bb==-1; c+=a.se){
		if (c>1000000000000000000ll)return mp(max(a.fi, aa), -1);
		if (c%b.se==b.fi){
			if (aa==-1)aa=c;
			else bb=c;
		}
	}
	return mp(aa, bb-aa);
}

int Bob(vector<pair<signed, signed> > vect){
	pii ans=mp(0, 1);
	for (int i=vect.size()-1; i>=0&&ans.se!=-1; --i)ans=chinese_remainder_theorem(ans, mp(vect[i].fi-1, vect[i].se-1));
	return ans.fi;
}