#include <bits/stdc++.h>
using namespace std;

int ans=0, p2=0, counter2=0;

void InitB(int T) {
}

int GameB(int x, int y){
	if (p2>=31)return ans;
	++counter2;
	if (counter2<10){
		if (x==1)return -2;
		else if (x==2)return -2;
		else if (x==3){
			if (y!=1)return -3;
			return -4;
		}
		else return -1;
	}
	if (x==2){
		ans+=(1<<p2);
		++p2;
		return -2;
	}
	else if (x==4){
		++p2;
		return -1;
	}
	else{
		if (y!=4)return -4;
		return -3;
	}
}