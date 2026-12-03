#include <iostream>
#include <unordered_set>
#include <unordered_map>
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
    void LRU(string s, int capacity);
};

int page :: get_hit(){
    return hit;
}

int  page :: get_miss(){
    return miss;
}

void page :: LRU(string s, int capacity){
    unordered_set <char> s_char;
    unordered_map <char, int> index;
    for(int i=0; i<s.size(); i++){
        if(s_char.size() < capacity){
            if(s_char.find(s[i]) == s_char.end()){
                s_char.insert(s[i]);
                miss++;
            }
            index[s[i]] = i;
        }
        else{
            if(s_char.find(s[i]) == s_char.end()){
                int lru = 99;
                char val;
                for(auto it=s_char.begin(); it!=s_char.end(); it++){
                    if(index[*it] < lru){
                        lru = index[*it];
                        val = *it;
                    }
                }
                s_char.erase(val);
                s_char.insert(s[i]);
                miss++;
            }
            index[s[i]] = i;
        }
    }
}
int main(){
    string s = "7012030423032";
    page p;
    p.LRU(s, 4);
    cout<<"No of page faults"<<p.get_miss()<<endl;
    return 0;
}