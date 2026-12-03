#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

class opra{
    int hit;
    int miss;
    public:
    opra(){
        hit = 0;
        miss = 0;
    }
    int get_hit();
    int get_miss();
    void page_replacement(string s, int capacity);
    void display(vector <char> v);
    int predict(vector <char> v, int index, string s);
};

int opra :: get_hit(){
    return hit;
}

int opra :: get_miss(){
    return miss;
}

void opra :: display(vector <char> v){
    for(int i=0; i<v.size(); i++){
        cout<<v[i]<<" ";
    }
    cout<<endl;
}

int opra :: predict(vector <char> v, int index, string s){
    
    int far = 0;
    int i,j;
    int res;
    int flag = 0;
    for(int i=0; i<v.size(); i++){
        for(j=index+1; j<s.size(); j++){
            if(s[j] == v[i]){
                if(j > far){
                    far = j;
                    res = i;
                }
                flag = 1;
            }
        }
        if(j == s.size() && flag == 0){
            // cout<<far<<endl;
            return i;
        }
        flag = 0;
    }
    return res;
}

void opra :: page_replacement(string s, int capacity){
    vector <char> v;
    vector <char> :: iterator it;
    for(int i=0; i<s.size(); i++){
        if(v.size() < capacity){
            it = find(v.begin(), v.end(), s[i]);
            if(it == v.end()){
                v.push_back(s[i]);
                miss++;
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
                int x = predict(v, i, s);
                v[x] = s[i];
                display(v);
                miss++;
            }
        }
    }
}
int main(){
    string s;
    cout<<"Enter a string:";
    cin>>s;
    cout<<"Enter the number of frames:";
    int frame;
    cin>>frame;
    opra o;
    o.page_replacement(s, frame);
    cout<<"Number of page faults:"<<o.get_miss()<<endl;
    cout<<"Number of hits:"<<o.get_hit()<<endl;
    return 0;
}