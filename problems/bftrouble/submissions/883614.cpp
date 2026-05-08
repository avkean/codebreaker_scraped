#include <iostream>
#include <deque>
using namespace std;
int main(){
	long long n,main_rating,side_rating,lower_than_main = 0;
	cin >> n >> main_rating;
	while(n > 0){
		cin >> side_rating;
		if(side_rating < main_rating)lower_than_main+=1;
		n--;
	}
	cout << lower_than_main;
}