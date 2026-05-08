#include <bits/stdc++.h>
#include "turbo.h"

using namespace std;
 void turbo(int N){
  initialPosition(0);
  int x=0;
  if (not move(1)){
    x=0;
  }
  
  else {
    x+=1;
    while (move(4)){
      x +=1;
    }
  }
  initialPosition(0);
  if (x!=0 && x!= N-1){
    for (int i=1; i<=x; i++){
      move(4);
    }
    move(3); move(1);
    if (move(1)){
      move(1); move(4);
      for (int i=1; i<=N-2; i++){
        move(1);
      }
    }
    else {initialPosition(0);
    for (int i=1; i<=x; i++){
      move(4);
    }
    move(4); move(1); move(1); move(3);
    for (int i=1; i<=N-2; i++){
        move(1);
      }
    }
  }
  else if (x==0){
    int a=0; int b=0;
    while (a<=N-2 && move(4)){
      a+=1;
      if (move(1)){b+=1;}
      else {break;}
    }
    if (a==N-1 && b==N-1){move(1);}
    
    else if (a==b){
      initialPosition(0);
      for (int i=1; i<=a; i++){
        move(4); move(1);
      }
      for (int i=1; i<=a; i++){
        move(3);
      }
      for (int i=1; i<=N-a; i++){
        move(1);
      }
    }
    
    else if (a>b){
      initialPosition(0);
      for (int i=1; i<=b; i++){
        move(4); move(1);
      }
      move(1);
      move(3);
      for (int i=1; i<=N-a; i++){
        move(1);
      }
    }
  
  }
  else if (x==N-1){
    for (int i=1; i<N; i++){
      move(4);
    }
    int a=0; int b=0;
    while (a<=N-2 && move(3)){
      a+=1;
      if (move(1)){b+=1;}
      else {break;}
    }
    if (a==N-1 && b==N-1){move(1);}
    
    else if (a==b){
      initialPosition(N-1);
      for (int i=1; i<=a; i++){
        move(3); move(1);
      }
      for (int i=1; i<=a; i++){
        move(4);
      }
      for (int i=1; i<=N-a; i++){
        move(1);
      }
    }
    
    else if (a>b){
      initialPosition(N-1);
      for (int i=1; i<=b; i++){
        move(3); move(1);
      }
      move(1);
      move(4);
      for (int i=1; i<=N-a; i++){
        move(1);
      }
    }
  
  }
}