#include "deciphering_zane_3.h"
#include <bits/stdc++.h>
#include <map>
#include <vector>
#include <cmath>
#include <algorithm>
#include <unistd.h> //usleep(1000000) for 1 second
#include <cstdio>
#include <random>

using namespace std;

typedef long long ll;
typedef unsigned int uint;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
typedef tuple<ll,ll,ll> tll;
typedef tuple<int,int,int> tii;
using namespace std;
struct node{
	char next = '-';
};
class randomThing { //I love optimzing
	vector<char> sBias, pickme, bias;
	public:
	int findInd(vector<char>& arr, char& targ){
		for (int i = 0; i < (int)arr.size(); i++){
			if (arr[i] == targ) return i;
		}
		return -1;
	}
	void sBiasIns(char c){
		int a1 = findInd(pickme, c), a2 = findInd(bias, c), a3 = findInd(sBias, c);
		if (a2 != -1) return;
		if (a1 != -1) pickme.erase(pickme.begin() + a1);
		if (a3 == -1) sBias.push_back(c);
	}
	void del(char c){
		int a1 = findInd(pickme, c), a2 = findInd(bias, c), a3 = findInd(sBias, c);
		if (a1 != -1) pickme.erase(pickme.begin() + a1);
		if (a2 != -1) bias.erase(bias.begin() + a2);
		if (a3 != -1) sBias.erase(sBias.begin() + a3);
	}
	char getRandom(){
		if (!sBias.empty()){
			char sel = sBias[ rand() % (int)(sBias.size()) ];
			sBias.erase( sBias.begin() + findInd(sBias, sel) );
			bias.push_back(sel);
			return sel;
		}
		if (pickme.empty()){
			assert(!bias.empty());
			return bias[ rand() % (int)(bias.size()) ];
		}
		char sel = pickme[ rand() % (int)(pickme.size()) ];
		pickme.erase( pickme.begin() + findInd(pickme, sel) );
		bias.push_back(sel);
		return sel;
	}
	randomThing(){
		for (char a = 'A'; a < 'Z'; a++)  pickme.push_back(a);
		for (char a = 'a'; a <= 'z'; a++) pickme.push_back(a);
	}
};
char getNxt(string s, char lim, char p, int l, int r){
	for (int i = r; i >= l; i--){
		if (s[i] == lim) continue;
		return s[i];
	}
	return p;
}
string determine_keyboard(){
	unordered_map<char, node> mp;
	char res[52], lChar = 'Z'; res[0] = 'Z';
	int currInd = 1; randomThing rt;
	for (char a = 'A'; a < 'Z'; a++)  mp[a] = node();
	for (char a = 'a'; a <= 'z'; a++) mp[a] = node();
	
	while (currInd < 52){
		if (mp[lChar].next != '-'){
			lChar = mp[lChar].next;
			res[ currInd++ ] = lChar;
			rt.del(lChar);
			continue;
		}
		char c = rt.getRandom();
		string quer;  quer += lChar;
		for (int i = 0; i < 4; i++) quer += c;
		for (int i = 0; i < 5; i++) quer += lChar;
		quer = therapy(quer);
		
		char begNxt = getNxt(quer, lChar, c, 5, 9), endPrev = getNxt(quer, c, lChar, 0, 4);
		mp[lChar].next = begNxt;
		if (c == quer[4] || currInd >= 21) mp[endPrev].next = c; 
		else {
			for (int i = 7; i >= 5; i--){
				rt.sBiasIns( quer[i] );
			}
			rt.sBiasIns( quer[1] );
		}
	}
	string bigRes;
	for (int i = 0; i < 52; i++) bigRes += res[i];
	return bigRes;
}