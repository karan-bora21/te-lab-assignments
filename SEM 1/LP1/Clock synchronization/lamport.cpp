#include <iostream>
using namespace std;
int max1(int a, int b){
    if(a > b){
        return a;
    }
    else{
        return b;
    }
}

void display(int e1, int e2, int p1[], int p2[]){
    cout<<"Time stamps for event in P1:";
    for(int i=0; i<e1; i++){
        cout<<p1[i]<<" ";
    }
    cout<<endl;
    cout<<"Time stamps for event in P2:";
    for(int i=0; i<e2; i++){
        cout<<p2[i]<<" ";
    }
    cout<<endl;
}

void lamportLogicalClock(int e1, int e2, int m[5][3]){
    int p1[e1], p2[e2];
    
    //Initialize P1 and P2
    for(int i=0; i<e1; i++){
        p1[i] = i+1;
    }
    for(int i=0; i<e2; i++){
        p2[i] = i+1;
    }

    for(int i=0; i<e2; i++){
        cout<<"\te2"<<i+1;
    }
    for(int i=0; i<e1; i++){
        cout<<"\ne1"<<i+1<<"\t";
        for(int j=0; j<e2; j++){
            cout<<m[i][j]<<"\t";
        }
    }
    cout<<endl;
    for(int i=0; i<e1; i++){
        for(int j=0; j<e2; j++){
            if(m[i][j] == 1){
                p2[j] = max1(p2[j], p1[i]+1);
                for(int k=j+1; k<e2; k++){
                    p2[k] = p2[k-1]+1;
                }
            }
            else if(m[i][j] == -1){
                p1[i] = max1(p1[i], p2[j]+1);
                for(int k=i+1; k<e1; k++){
                    p1[k] = p1[k-1]+1;
                }
            }
        }
    }

    display(e1, e2, p1, p2);
}
int main(){
    int e1 = 5, e2 = 3, m[5][3];
    m[0][0] = 0;
    m[0][1] = 0;
    m[0][2] = 0;
    m[1][0] = 0;
    m[1][1] = -1;
    m[1][2] = 1;
    m[2][0] = 0;
    m[2][1] = 0;
    m[2][2] = 0;
    m[3][0] = 1;
    m[3][1] = 0;
    m[3][2] = -1;
    m[4][0] = 0;
    m[4][1] = -1;
    m[4][2] = 0;
    lamportLogicalClock(e1, e2, m);
    return 0;
}