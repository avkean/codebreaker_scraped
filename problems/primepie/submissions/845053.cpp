#include<bits/stdc++.h>
using namespace std;
using ll = long long;
int lim = 20000000;

long long int amountEaten(int N){
	long long int amt = 0;
	long long int cnt = 0;
	vector<bool> v(lim, true);
	v[0] = false; v[1] = false;
	long long int cur = 2;
	while (cnt < N){
		if (v[cur] == true){
			long long int p = cur;
			amt+=cur; cnt++;
			for (long long int i = p*p;i<lim;i+=p){
				v[i] = false;
			}
		}
		cur++;
	}
	return amt;
}