#include <iostream>
#include <unordered_set>
#include <unordered_map>
using namespace std;

class lru{
    int hit;
    int miss;
    public:
    lru(){
        hit = 0;
        miss = 0;
    }
    int get_hit();
    int get_miss();
    void page_replacement(string s, int capacity);
    void display(char arr[]);
    bool present(char s, char arr[]);
};

int lru :: get_hit(){
    return hit;
}

int lru :: get_miss(){
    return miss;
}

void lru :: display(char arr[]){
    for(int i=0; i<4; i++){
        cout<<arr[i]<<" ";
    }
    cout<<endl;
}

void lru :: page_replacement(string s, int capacity){
    unordered_set <char> schar;
    unordered_map <char, int> index;
    for(int i=0; i<s.size(); i++){
        if(schar.size() < capacity){
            if(schar.find(s[i]) == schar.end()){
                schar.insert(s[i]);
                miss++;
            }
            index[s[i]] = i;
        }
        else{
            if(schar.find(s[i]) == schar.end()){
                unordered_set<char> :: iterator it;
                char val;
                int lru = 99;
                for(it=schar.begin(); it!=schar.end(); it++){
                    if(index[*it] < lru){
                        lru = index[*it];
                        val = *it;
                    }
                }
                schar.erase(val);
                schar.insert(s[i]);
                miss++;
            }
            else{
                hit++;
            }
        }
        index[s[i]] = i;
        
    }
}

int main(){
    string s;
    cout<<"Enter a string:";
    cin>>s;
    int frame;
    cout<<"Enter the number of Frame:";
    cin>>frame;
    lru l;
    l.page_replacement(s, frame);
    cout<<"Number of page fault:"<<l.get_miss()<<endl;
    return 0;
}