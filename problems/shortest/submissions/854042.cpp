#include <iostream>
#include <string>
#include <algorithm>
#include <vector>
using namespace std;
int num(char A){
	if(A=='0'){
		return 0;
	}
	else if(A=='1'){
		return 1;
	}
	else if(A=='2'){
		return 2;
	}
	else if(A=='3'){
		return 3;
	}
	else if(A=='4'){
		return 4;
	}
	else if(A=='5'){
		return 5;
	}
	else if(A=='6'){
		return 6;
	}
	else if(A=='7'){
		return 7;
	}
	else if(A=='8'){
		return 8;
	}
	else if(A=='9'){
		return 9;
	}
}
char digit(int A){
	if(A==0){
		return '0';
	}
	else if(A==1){
		return '1';
	}
	else if(A==2){
		return '2';
	}
	else if(A==3){
		return '3';
	}
	else if(A==4){
		return '4';
	}
	else if(A==5){
		return '5';
	}
	else if(A==6){
		return '6';
	}
	else if(A==7){
		return '7';
	}
	else if(A==8){
		return '8';
	}
	else if(A==9){
		return '9';
	}
}
string addition(string A,string B){
	int carry=0;
	vector<int> C;
	string D;
	for(int i=0;i<max(A.size(),B.size());i++){
		if(i>=A.size()){
			C.push_back((num(B[B.size()-i-1])+carry)%10);
			carry=(num(B[B.size()-i-1])+carry)/10;
		}
		else if(i>=B.size()){
			C.push_back((num(A[A.size()-i-1])+carry)%10);
			carry=(num(A[A.size()-i-1])+carry)/10;
		}
		else{
			C.push_back((num(A[A.size()-i-1])+num(B[B.size()-i-1])+carry)%10);
			carry=(num(A[A.size()-i-1])+num(B[B.size()-i-1])+carry)/10;
		}
	}
	if(carry!=0){
		C.push_back(carry);
	}
	for(int i=C.size()-1;i>=0;i--){
		D.push_back(digit(C[i]));
	}
	return D;
}
string multiplication(string A,string B){
	for(int i=0;i<B.size();i++){
		A.push_back('0');
	}
	string answer="0";
	for(int i=0;i<B.size();i++){
		A.pop_back();
		for(int j=0;j<num(B[i]);j++){
			answer=addition(answer,A);
		}
	}
	return answer;
}
bool lessthan(string A,string B){
	if(A.size()<B.size()){
		return true;
	}
	else if(B.size()<A.size()){
		return false;
	}
	else if(A==B){
		return false;
	}
	else{
		for(int i=0;i<A.size();i++){
			if(num(A[i])<num(B[i])){
				return true;
			}
			else if(num(B[i])<num(A[i])){
				return false;
			}
		}
	}
}
int main(){
	vector<string> pow2={"1"};
	string S,pos,newpos;
	pos="0";
	cin >> S;
	for(int i=0;i<333;i++){
		pow2.push_back(multiplication(pow2.back(),"2"));
	}
	for(int i=333;i>=0;i--){
		newpos=addition(pos,pow2[i]);
		if(multiplication(newpos,newpos)==S){
			cout << newpos;
			break;
		}
		else if(lessthan(multiplication(newpos,newpos),S)){
			pos=newpos;
		}
	}
}