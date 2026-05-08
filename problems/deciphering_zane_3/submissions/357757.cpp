#include "deciphering_zane_3.h"
#include <bits/stdc++.h>
using namespace std;
#define all(x) (x).begin(),(x).end()
#define sz(x) (int)(x).size()
#define show(x) cerr << #x << " is " << x << endl;
#define show2(x,y) cerr << #x << " is " << x << " " << #y << " is " << y << endl;
typedef pair<int, int> ii;

map<char, int> pos;
map<char, char> btw;
string ans;
vector<char> stuff;
void record(char c){
	pos[c] = ans.length();
	ans.push_back(c);
}

void diff(int b){
	char x = -1, y = -1;
	for(char c : stuff){
		if(pos[btw[c]] == b){
			if(x == -1) x = c;
			else y = c;
		}
	}
	
	string qry = "??";
	qry[0] = ans[1];
	qry[1] = x;
	if(therapy(qry)[1] == btw[x]) record(x), record(y);
	else record(y), record(x);
}

///32 query
string determine_keyboard(){
	pos.clear();
	ans.clear();
	btw.clear();
	record('Z');
	
	stuff.clear();
	for(char c = 'a';c <= 'z';c++) stuff.push_back(c);
	for(char c = 'A';c <= 'Z';c++) stuff.push_back(c);
	
	
	
	queue<char> process;
	for(int i = 0;i < 52;i+=2){
		int c1 = stuff[i], c2 = stuff[i+1];
		
		string qry = "Z";
		qry += c1;
		qry += "ZZZZZZZ";
		qry += c2;
		
		string res = therapy(qry);
		char b1 = res[1];
		char b2 = res[9];
		btw[c1] = b1;
		btw[c2] = b2;
	}
	
	///determine 1
	for(char c : stuff){
		if(pos.find(c) != pos.end()) continue;
		if(btw[c] == c){
			record(c);
			break;
		}
	}
	
	map<char,int> occ;
	for(char c : stuff){
		if(c == ans[0] or c == ans[1]) continue;
		char x = c;
		while(x != ans[1]){
			occ[x]++;
			x = btw[x];
		}
	}
	
	for(auto p : occ) if(p.second == 50) record(p.first); ///settle 2
	for(auto p : occ) if(p.second == 31) record(p.first); ///settle 3
	for(auto p : occ) if(p.second == 18) record(p.first); ///settle 4
	
	diff(3); ///diff 5,6
	
	for(auto p : occ) if(p.second == 10) record(p.first); ///settle 7
	for(auto p : occ) if(p.second == 7 and btw[p.first] == ans[4]) record(p.first); ///settle 8
	
	diff(5); ///diff 9,10
	

	///determine b+1 to b+10 in one shot
	for(int b = 10;b <= 40;b += 10){
		vector<char> potenial;
		for(int half = (b+2)/2;half <= (b+10)/2;half++){
			for(char c : stuff){
				if(btw[c] == ans[half]) potenial.push_back(c);
			}
		}
		
		string qry = "";
		qry += ans[b];
		for(int i = 0;i < 9;i++) qry += potenial[i - (i%2)];
		
		string res = therapy(qry);
		
		bool late = true;
		for(int i = 0;i < 5;i++){
			///example (11 12) -> (13 14)
			if(late){
				if(res[i*2+1] == potenial[i*2]) late = false; /// (12 to 13)
				else late = true; /// (12 to 14)
			}
			else{
				if(res[i*2+1] == ans.back()) late = false; /// (11 to 13)
				else late = true; ///(11 to 14)
			}
			if(late) swap(potenial[i*2], potenial[i*2+1]);
			record(potenial[i*2]);
			record(potenial[i*2+1]);
		}
		//show(ans);
	}
	
	///determine 51
	for(char c : stuff){
		if(pos.find(c) == pos.end()) record(c);
	}
	
	return ans;
}

