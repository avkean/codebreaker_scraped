#include<bits/stdc++.h>
using namespace std;
//qn:lvm 
// template algortihm for this type of qns 
/* 
->insturctions, stack/register,jumps(like IFZEOR here)
->simulation with instruction pointer, this pointer very important for jump

1.store instructions and arguments (like operation strings and value inputs)
2.maintain machine state 
3.execute instruction at ip(pointer)
*/
 
int main(){ 

    ios::sync_with_stdio(false);
    cin.tie(NULL);cout.tie(NULL);
    
    int n; 
    cin >> n;

    vector<string> op(n);
    vector<int> val(n,0);

    //read instructions
    //we use a separate for loop here because the number of time in the while loop later on is unsure 
    for (int i=0;i<n;i++){
        cin >> op[i];
        if(op[i]=="PUSH"||op[i]=="IFZERO"){
            cin >> val[i];
        }
    } 

    int reg=0;
    int ip=0;  //to track which step you are currently at
    //if you did one step then ip++ to track
    stack<int> st;//for simulation
    
    while(true){
        if(op[ip]=="PUSH"){
            st.push(val[ip]);
            ip++;
        }else if(op[ip]=="STORE"){
            reg=st.top();
            st.pop();
            ip++;
        }else if(op[ip]=="LOAD"){
            st.push(reg);
            ip++;
        }else if(op[ip]=="PLUS"){
            int top=st.top();
            st.pop();
            int se_top=st.top();
            st.pop();
            st.push(top+se_top);
            ip++;
        } else if(op[ip]=="TIMES"){
            int top=st.top();
            st.pop();
            int se_top=st.top();
            st.pop();
            st.push(top*se_top);
            ip++;
        }else if(op[ip]=="IFZERO"){
            int top=st.top();
            st.pop(); 
            
            if(top==0){
                ip=val[ip]; // this val[ip] means the nth step it wants to go back to 
                //thus the pointer will go to the number appointed
                //which means the nth step 
            }else{
                ip++;
            }
        }else if(op[ip]=="DONE"){
            cout << st.top()<<"\n";
            break;
        }
    }

  return 0;  
    
}
