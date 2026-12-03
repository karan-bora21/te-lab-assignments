#include <iostream>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <algorithm>
using namespace std;
class page_replacement{
    int hit;
    int miss;
    public:
    page_replacement(){
        hit = 0;
        miss = 0;
    }
    int get_hit();
    int get_miss();
    void FIFO(string s, int frame);
    void LRU(string s, int frame);
    void OPRA(string s, int frame);
    void display(char arr[], int frame);
    void display_lru(vector<char> v, int frame);
    int farthest(string s, vector <char> v, int index);
    bool present(char arr[], char x, int frame);
};

int page_replacement :: get_hit(){
    return hit;
}

int page_replacement :: get_miss(){
    return miss;
}

void page_replacement :: display(char arr[], int frame){
    for(int i=0; i<frame; i++){
        cout<<arr[i]<<" ";
    }
    cout<<endl;
}

void page_replacement :: display_lru(vector <char> v, int frame){
    for(int i=0; i<frame; i++){
        cout<<v[i]<<" ";
    }
    cout<<endl;
}

bool page_replacement :: present(char arr[], char x, int frame){
    for(int i=0; i<frame; i++){
        if(arr[i] == x){
            return true;
        }
    }
    return false;
}

int page_replacement :: farthest(string s, vector <char> v, int index){
    int far = 0;
    int res;
    int j;
    for(int i=0; i<v.size(); i++){
        for(j=index+1; j<s.size(); j++){
            if(v[i] == s[j]){
                if(j > far){
                    far = j;
                    res = i;
                }
                break;
            }
        }
        if(j == s.size()){
            return i;
        }
    }
    return res;
}

void page_replacement :: FIFO(string s, int frame){
    char arr[frame];
    int index = 0;
    for(int i=0; i<frame; i++){
        arr[i] = 'i';
    }
    for(int i=0; i<s.length(); i++){
       if(present(arr, s[i], frame)) {
        hit++;
       }
       else{
        if(arr[index] == 'i'){
            arr[index] = s[i];
            index = (index+1)%frame;
            display(arr, frame);
            miss++;
        }
        else{
            arr[index] = s[i];
            miss++;
            display(arr, frame);
            index = (index+1)%frame;
        }
       }
    }
}

void page_replacement :: LRU(string s, int frame){
    vector <char> v;
    unordered_map <char, int> index;
    vector <char> :: iterator it;
    for(int i=0; i<s.length(); i++){
        if(v.size() < frame){
            it = find(v.begin(), v.end(), s[i]);
            if(it == v.end()){
                miss++;
                v.push_back(s[i]);
            }
            else{
                hit++;
            }
            index[s[i]] = i;
        }
        else{
            it = find(v.begin(), v.end(), s[i]);
            if(it == v.end()){
                int lru = 99;
                char change;
                for(int i=0; i<v.size(); i++){
                    if(index[v[i]] < lru){
                        lru = index[v[i]];
                        change = v[i];
                    }
                }
                replace(v.begin(), v.end(), change, s[i]);
                miss++;
            }
            else{
                hit++;
            }
        }
        display_lru(v, frame);
        index[s[i]] = i;
    }
}

void page_replacement :: OPRA(string s, int frame){
    vector <char> v;
    vector <char> :: iterator it;
    for(int i=0; i<s.length(); i++){
        if(v.size() < frame){
            it = find(v.begin(), v.end(), s[i]);
            if(it == v.end()){
                v.push_back(s[i]);
                miss++;
            }
            else{
                hit++;
            }
        }
        else{
            it = find(v.begin(), v.end(), s[i]);
            if(it == v.end()){
                int index_replace = farthest(s, v, i);
                v[index_replace] = s[i];
                miss++;
            }
            else{
                hit++;
            }
        }
        display_lru(v, frame);
    }
}

int main(){
    page_replacement p;
    string s;
    int frame;
    cout<<"Enter string:";
    cin>>s;
    cout<<"Enter the number of Frames:";
    cin>>frame;
    p.OPRA(s, frame);
    cout<<"No of page faults:"<<p.get_miss()<<endl;
    return 0;
}