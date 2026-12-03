#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

class page{
    int hit;
    int miss;
    public:
    page(){
        hit = 0;
        miss = 0;
    }
    int get_hit();
    int get_miss();
    void OPRA(string s, int capacity);
    int predict(vector<char>v, char c, int index, string s);
    void display(vector <char> v);
};

int page :: get_hit(){
    return hit;
}

int page :: get_miss(){
    return miss;
}

void page :: display(vector<char>v){
    for(int i=0; i<v.size(); i++){
        cout<<v[i]<<" ";
    }
    cout<<endl;
}

int page :: predict(vector<char>v, char c, int index, string s){
    int farthest = s.size()+1;
    int i,j;
    int res;
    for(i=0; i<v.size(); i++){
        for(j=index+1; j<s.size(); j++){
            if(s[j] == v[i]){
                if(farthest < j){
                    farthest = j;
                    res = i;
                }
            }
        }
        if(j == s.size()){
            return i;
        }
    }
    return res;
}

void page :: OPRA(string s, int capacity){
    vector <char> v;
    vector <char> :: iterator it;
    for(int i=0; i<s.size(); i++){
        if(v.size() < capacity){
            it = find(v.begin(), v.end(), s[i]);
            if(it == v.end()){
                v.insert(v.begin(), s[i]);
                display(v);
            }
        }
        else{
            it = find(v.begin(), v.end(), s[i]);
            if(it != v.end()){
                hit++;
                display(v);
            }
            else{
                int x = predict(v, s[i], i, s);
                v[x] = s[i];
                display(v);
                miss++;
            }
        }
    }
}

int main(){
    page p;
    string s = "1783020354061";
    p.OPRA(s, 3);
    cout<<"Page faults:"<<p.get_miss()<<endl;
    return 0;
}