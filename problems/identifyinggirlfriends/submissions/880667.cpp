#include <iostream>
#include <unordered_map>
#include <string>
using namespace std;
int main(){
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	unordered_map <string,string>name;
	unordered_map <string,string>nickname;
	long long n,q;
	int command;
	string s,x,a;
	cin >> n >> q;
	for(long long i = 0;i < n;i++){
		cin >> s >> x;
		name[s] = x;
		nickname[x] = s;
	}
	for(long long o = 0;o < q;o++){
		cin >> command >> a;
		if(command == 1){
			cout << name[a] << "\n";
		}
		else{
			cout << nickname[a] << "\n";
		}
		
	}
}