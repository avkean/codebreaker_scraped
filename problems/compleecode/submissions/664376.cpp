#include <iostream>
#include <vector>
#include <map>
#include <set>
#include <queue>
#include <stack>
#include <algorithm>
#include <unistd.h>
using namespace std;

///task1, return 990919441 (9 chars)
int solve1(){ 
	int a = 65537, b = 15120;
	
	//<begin 1>
	b=-a+b+2;
	//<end 1>
	
	int res = a*b; 
	return res;
}

///task2, return any positive multiple of a (65 chars)
int solve2(int a){
	
	//<begin 2>
	#define solve2
	#define b &v[0]
	#define p v.size()
	#define z swap(v[i],v[i-1
	//<end 2>
	
    int res = 0;
    return res;
}

///task3, given a vector v, sort it (41 chars)
vector<int> solve3(vector<int> v){
	
	//<begin 3>
	for (char i=p;i--;) v[i]<v[i-1]&&(z]),i=p);
    //<end 3>
	
	return v;
}

///task 4, given vector v, find max element of v (21 chars)
int solve4(vector<int> v){
	int res = 0;
	
	//<begin 4>
	res=solve3(v).back();
	//<end 4>
	
	return res;
}
///task 5, given vector v, count number of unique elements in v (34 chars)
int solve5(vector<int> v){
	int res = 0;
	
	//<begin 5>
	v=solve3(v);
	res=unique(b,b+p)-b;
	//<end 5>
	
	return res;
}

int main(){ 
	int TC; cin >> TC;
	
	while(TC--){
		int ST; cin >> ST;
		if(ST == 1){
			cout << solve1();
		}
		else if(ST == 2){
			int a; cin >> a;
			cout << solve2(a);
		}
		else if(ST == 3){
			int n; cin >> n; vector<int> v(n);
			for(int i = 0;i < n;i++) cin >> v[i];
			v = solve3(v);
			for(int i = 0;i < n;i++) cout << v[i] << " ";
		}
		else if(ST == 4){
			int n; cin >> n; vector<int> v(n);
			for(int i = 0;i < n;i++) cin >> v[i];
			cout << solve4(v);
		}
		else{
			int n; cin >> n; vector<int> v(n);
			for(int i = 0;i < n;i++) cin >> v[i];
			cout << solve5(v);
		}
		cout << '\n';
	}
}



