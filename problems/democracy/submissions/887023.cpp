#include <bits/stdc++.h>
using namespace std;

int32_t main(){
	int x, five=0, six=0, seven=0; cin>>x;
	for(int i=0; i<x; i++){
		int a; cin>>a;
		if(a == 5){five++;}
		else if(a==6){six++;}
		else{seven++;}
		}
	if(seven >= six and seven >= five){
		cout<<7;
		}
	else if(six >= five){
		cout<<6;
		}
	else{
		cout<<5;
		}
	}
