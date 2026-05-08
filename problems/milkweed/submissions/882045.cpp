#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
using namespace std;
int main(){
	int X,Y,Mx,My,current,pos,week_num;
	vector<int> distances;
	vector<char> pastures;
	string input;
	cin >> X >> Y >> Mx >> My;
	for(int i=0;i<Y;i++){
		cin >> input;
		for(int j=0;j<X;j++){
			pastures.push_back(input[j]);
		}
	}
	for(int i=0;i<32768;i++){
		distances.push_back(20000);
	}
	distances[(Y-My)*X+Mx-1+16384]=0;
	pos=((Y-My)*X+Mx-1+16384)/2;
	while(pos>0){
		distances[pos]=min(distances[2*pos],distances[2*pos+1]);
		pos/=2;
	}
	while(true){
		current=1;
		while(current<16384){
			if(distances[2*current]==distances[current]){
				current*=2;
			}
			else{
				current=2*current+1;
			}
		}
		if(distances[current]>=20000){
			cout << week_num-1;
			break;
		}
		week_num=distances[current]+1;
		if((current-16384)%X!=0){
			if(current-16384-X>=0){
				if(pastures[current-16384-X-1]=='.'&&distances[current-X-1]==20000){
					distances[current-X-1]=week_num;
					pos=(current-X-1)/2;
					while(pos>0){
						distances[pos]=min(distances[2*pos],distances[2*pos+1]);
						pos/=2;
					}
				}
			}
			if(pastures[current-16384-1]=='.'&&distances[current-1]==20000){
				distances[current-1]=week_num;
				pos=(current-1)/2;
				while(pos>0){
					distances[pos]=min(distances[2*pos],distances[2*pos+1]);
					pos/=2;
				}
			}
			if(current-16384+X<X*Y){
				if(pastures[current-16384+X-1]=='.'&&distances[current+X-1]==20000){
					distances[current+X-1]=week_num;
					pos=(current+X-1)/2;
					while(pos>0){
						distances[pos]=min(distances[2*pos],distances[2*pos+1]);
						pos/=2;
					}
				}
			}
		}
		if(current-16384-X>=0){
			if(pastures[current-16384-X]=='.'&&distances[current-X]==20000){
				distances[current-X]=week_num;
				pos=(current-X)/2;
				while(pos>0){
					distances[pos]=min(distances[2*pos],distances[2*pos+1]);
					pos/=2;
				}
			}
		}
		if(current-16384+X<X*Y){
			if(pastures[current-16384+X]=='.'&&distances[current+X]==20000){
				distances[current+X]=week_num;
				pos=(current+X)/2;
				while(pos>0){
					distances[pos]=min(distances[2*pos],distances[2*pos+1]);
					pos/=2;
				}
			}
		}
		if((current-16384+1)%X!=0){
			if(current-16384-X>=0){
				if(pastures[current-16384-X+1]=='.'&&distances[current-X+1]==20000){
					distances[current-X+1]=week_num;
					pos=(current-X+1)/2;
					while(pos>0){
						distances[pos]=min(distances[2*pos],distances[2*pos+1]);
						pos/=2;
					}
				}
			}
			if(pastures[current-16384+1]=='.'&&distances[current+1]==20000){
				distances[current+1]=week_num;
				pos=(current+1)/2;
				while(pos>0){
					distances[pos]=min(distances[2*pos],distances[2*pos+1]);
					pos/=2;
				}
			}
			if(current-16384+X<X*Y){
				if(pastures[current-16384+X+1]=='.'&&distances[current+X+1]==20000){
					distances[current+X+1]=week_num;
					pos=(current+X+1)/2;
					while(pos>0){
						distances[pos]=min(distances[2*pos],distances[2*pos+1]);
						pos/=2;
					}
				}
			}
		}
		distances[current]=30000;
		pos=current/2;
		while(pos>0){
			distances[pos]=min(distances[2*pos],distances[2*pos+1]);
			pos/=2;
		}
	}
}