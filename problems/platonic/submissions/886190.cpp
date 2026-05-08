#include <iostream>
int main(){
	long long A,B,C;
	std::cin >> A >> B >> C;
	if(A>=B&&A>=C){
		std::cout << A;
	}
	else if(B>=C){
		std::cout << B;
	}
	else{
		std::cout << C;
	}
}