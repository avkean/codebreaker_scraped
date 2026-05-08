#include <iostream>
int main(){
	int N,input,answer;
	std::cin >> N;
	answer=0;
	for(int i=0;i<N;i++){
		std::cin >> input;
		if(input>9999){
			answer++;
		}
	}
	std::cout << answer;
}