#include <bits/stdc++.h>
#include "thanossort.h"
using namespace std;

int thanosSort(int n){
	int ans=0, c=0;
	for (int i=1, p=-1, a; i<=n; ++i){
		a=nextInt();
		if (a>=p)++c;
		else c=1;
		p=a;
		ans=max(ans, min(i&-i, 1<<(31-__builtin_clz(c))));
	}
	return ans;
}