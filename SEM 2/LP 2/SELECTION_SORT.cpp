#include <iostream>
#include <vector>
using namespace std;

void selection_sort(vector<int> &v, int n) {
    for(int i = 0; i < n; i++) {
        int min = 9999999;
        int min_idx;
        for(int j = i; j < n; j++) {
            if(v[j] < min) {
                min = v[j];
                min_idx = j;
            }
        }
        int temp = v[i];
        v[i] = v[min_idx];
        v[min_idx] = temp;
    }
}

int main() {
    int n;
    cout<<"Enter the number of elements:";
    cin>>n;

    //64 25 12 22 11
    vector<int> v(n);

    for(int i = 0; i < n; i++) {
        cout<<"Enter element:";
        cin>>v[i];
    }

    cout<<"Unsorted Array: ";
    for(int i = 0; i < n; i++) {
        cout<<v[i]<<" ";
    }
    cout<<endl;

    cout<<"Sorted Array: ";
    selection_sort(v, n);
    for(int i = 0; i < n; i++) {
        cout<<v[i]<<" ";
    }
    cout<<endl;
    return 0;
}