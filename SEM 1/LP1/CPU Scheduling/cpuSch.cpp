#include <iostream>
using namespace std;

void fcfs(int processes[], int n, int bt[], int at[]){
    int wt[n], tat[n], ct[n];
    //Calculating wait time
    wt[0] = 0;
    for(int i=1; i<n; i++){
        wt[i] = bt[i-1] + wt[i-1] - (at[i] - at[i-1]);
    }
    //Calculating Turn around Time
    for(int i=0; i<n; i++){
        tat[i] = bt[i] + wt[i];
        ct[i] = tat[i] + at[i];
    }
    //Displaying data
    cout<<"ProcessID\tBurstTime\tArrivalTime\tWaitTime\tTurnAroundTime\tCompletionTime"<<endl;
    for(int i=0; i<n; i++){
        cout<<processes[i]<<"\t\t"<<bt[i]<<"\t\t"<<at[i]<<"\t\t"<<wt[i]<<"\t\t"<<tat[i]<<"\t\t"<<ct[i]<<endl;
    }
    //Calculating total wait time and total turn around time
    int total_wt = 0;
    int total_tat = 0;
    int total_ct = 0;
    for(int i=0; i<n; i++){
        total_wt += wt[i];
        total_tat += tat[i];
        total_ct += ct[i];
    }
    cout<<"Average wait time:"<<(float)total_wt/(float)n<<endl;
    cout<<"Average turn around time:"<<(float)total_tat/(float)n<<endl;
    cout<<"Average completion time:"<<(float)total_ct/float(n)<<endl;
}

int main(){
    int processes[] = {1, 2, 3, 4, 5, 6};
    int n = sizeof processes/sizeof processes[0];
    int bt[] = {9, 3, 2, 4, 3, 2};
    int at[] = {0, 1, 1, 1, 2, 3};
    fcfs(processes, n, bt, at);
    return 0;
}