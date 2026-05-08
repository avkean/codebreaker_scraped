#include <bits/stdc++.h>
using namespace std;

int val, counter=0, p=-1, ccc=0;

void InitA(int T, int X){
	val=X;
}

int GameA(int x, int y){
	++counter;
	if (counter<10){
		if (x==1)return -2;
		else if (x==2)return -2;
		else if (x==3){
			if (y!=1)return -3;
			return -4;
		}
		else return -1;
	}
	if (x==3){
		if (y>=3||ccc>=1000){
			++p;
			if ((1<<p)&val)return -1;
			else return -2;
		}
		else{
			if (y!=2)return -4;
			++ccc;
			return -3;
		}
	}
	else if (x==2){
		if (y!=4)return -4;
		return -3;
	}
	else{
		if (y!=4)return -4;
		return -3;
	}
}