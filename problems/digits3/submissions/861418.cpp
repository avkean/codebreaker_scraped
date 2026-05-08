#include <bits/stdc++.h>
using namespace std;
#define endl "\n"
#include "digits3.h"

string send_number(int k, int v){
	if(k == 9)
		return to_string(v-1);
	else
		return bitset<30>(v).to_string();
}

int receive_number(int k, string s){
	if(k == 9)
		return stoi(s)+1;
	else
		return stoi(s, nullptr, 2);
}
