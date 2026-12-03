#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

static bool cmp(pair<int, int> a, pair<int, int> b) {
    if(a.first == b.first) {
        return a.second < b.second;
    }

    return a.first < b.first;
}

void waiting_time(int n, vector<int> at, vector<int> bt, vector<int> &wt) {
    vector<pair<int, int>> v;

    for(int i = 0; i < n; i++) {
        v.push_back(make_pair(at[i], bt[i]));
    }

    sort(v.begin(), v.end(), cmp);

    int complete = 0;
    int currTime = v[0].first;
    int waitTime = 0;

    while(complete != n) {
        int min = 999999;
        int min_idx;

        for(int i = 0; i < n; i++) {
            if(v[i].first <= currTime && min > v[i].second && v[i].first != -1) {
                min = v[i].second;
                min_idx = i;
            }
        }

        wt[min_idx] = currTime - v[min_idx].first;
        currTime += v[min_idx].second;
        v[min_idx].first = -1;
        complete++;
    }
}

int main() {
    int n;
    cout<<"Enter the number of processes:";
    cin>>n;
    vector<int> at(n);
    vector<int> bt(n);
    vector<int> wt(n);

    for(int i = 0; i < n; i++) {
        cout<<"Enter the arrival time for process "<<i<<":";
        cin>>at[i];
        cout<<"Enter the burst time for process "<<i<<":";
        cin>>bt[i];
    }

    waiting_time(n, at, bt, wt);

    for(int i = 0; i < n; i++) {
        cout<<wt[i]<<" ";
    }
    cout<<endl;
    return 0;
}