#include <iostream>
using namespace std;

struct process {
    int pid;
    int bt;
    int at;
};

void findWaitingTime(process proc[], int n, int wt[]){
    int rt[n];

    for(int i=0; i<n; i++){
        rt[i] = proc[i].bt;
    }

    int complete = 0;
    int t = 0;
    int minm = 999;
    int shortest = 0;
    int finish_time;
    bool check = false;

    while(complete != n){
        for(int i=0; i<n; i++){
            if((proc[i].at <= t) && (rt[i] < minm) && (rt[i] > 0)){
                minm = rt[i];
                shortest = i;
                check = true;
            }
        }
        if(check == false){
            t++;
            continue;
        }
        rt[shortest]--;
        minm = rt[shortest];
        if(minm == 0){
            minm = 999;
        }
        if(rt[shortest] == 0){
           check = false;
           finish_time = t+1;
           complete++;
           wt[shortest] = finish_time - proc[shortest].bt - proc[shortest].at;
           if(wt[shortest] < 0){
            wt[shortest] = 0;
           }
        }
        t++;
    }
}

void findTurnAroundTime(process proc[], int n, int wt[], int tat[]){
    for(int i=0; i<n; i++){
        tat[i] = proc[i].bt + wt[i];
    }
}

void findAvgTime(process proc[], int n){
    int wt[n], tat[n];
    findWaitingTime(proc, n, wt);
    findTurnAroundTime(proc, n, wt, tat);

    cout<<"PID\tBurstTime\tArrivalTime\tWaitTime\tTAT"<<endl;

    for(int i=0; i<n; i++){
        cout<<proc[i].pid<<"\t\t"<<proc[i].bt<<"\t\t"<<proc[i].at<<"\t\t"<<wt[i]<<"\t\t"<<tat[i]<<endl;
    }
    int total_tat = 0;
    for(int i=0; i<n; i++){
        total_tat += tat[i];
    }
    cout<<"Average turn around time is:"<<(float)total_tat/(float)n<<endl;
}

int main(){
    int n;
    cout<<"Enter the number of processes:";
    cin>>n;
    process proc[] = { { 1, 6, 0 }, { 2, 4, 1 }, { 3, 2, 2 }, { 4, 3, 3}}; 
    findAvgTime(proc, n);
    return 0;
}