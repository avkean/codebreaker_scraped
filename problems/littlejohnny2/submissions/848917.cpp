#include<bits/stdc++.h>
using namespace std;

map<string,int>words;

int main(){
		int n;
		int counter = 0;
		cin >> n;
		for(int i = 0;i<n;i++){
			string s;
			cin >> s;
			if(words[s]<2){
				words[s]++;
				counter++;
			}
			
		}
		cout << counter;
}
