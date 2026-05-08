#include "turbo.h"
#include <bits/stdc++.h>
using namespace std;

void turbo(int N){
	initialPosition(0);
	if (move(1)){
		int c;
		for (c=1;c<N;c++){
			if (!move(4)) break;
		}
		if (c<N-1){
			initialPosition(c-1);
			move(1);
			if (!move(1)){
				initialPosition(c+1);
				move(1);
				move(1);
				move(3);
			}else{
				move(4);
			}
			for (int i=0;i<N-2;i++) move(1);
		}else{
			initialPosition(N-2),move(1);
			for (int i=0;i<N-2;i++){
				if (!move(3)){
					initialPosition(N-2),move(1);
					for (int j=0;j<i;j++) move(3),move(1);
					for (int j=0;j<i+1;j++) move(4);
					while (true) move(1);
				}
				if (!move(1)){
					initialPosition(N-2),move(1);
					for (int j=0;j<i;j++) move(3),move(1);
					move(1);
					for (int j=0;j<i+1;j++) move(4);
					while (true) move(1);
				}
			}
			move(1);
		}
	}else{
		initialPosition(1),move(1);
		for (int i=0;i<N-2;i++){
			if (!move(4)){
				initialPosition(1),move(1);
				for (int j=0;j<i;j++) move(4),move(1);
				for (int j=0;j<i+1;j++) move(3);
				while (true) move(1);
			}
			if (!move(1)){
				initialPosition(1),move(1);
				for (int j=0;j<i;j++) move(4),move(1);
				move(1);
				for (int j=0;j<i+1;j++) move(3);
				while (true) move(1);
			}
		}
		move(1);
	}
}
