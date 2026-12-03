#include <iostream>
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
    void display(char arr[]);
    void page_replacement(string s);
    bool present(char s, char arr[]);
};

int page :: get_hit(){
    return hit;
}

int page :: get_miss(){
    return miss;
}

void page :: display(char arr[]){
    for(int i=0; i<4; i++){
        cout<<arr[i]<<" ";
    }
    cout<<endl;
}

bool page :: present(char s, char arr[]){
    for(int i=0; i<4; i++){
        if(arr[i] == s){
            return true;
        }
    }
    return false;
}

void page :: page_replacement(string s){
    char arr[4];
    int least_count = 0;
    for(int i=0; i<4; i++){
        arr[i] = s[i];
        miss++;
    }
    display(arr);
    for(int i=4; i<s.size(); i++){
        if(present(s[i], arr)){
            hit++;
        }
        else{
            arr[least_count] = s[i];
            display(arr);
            least_count = (least_count+1)%4;
            miss++;
        }
    }
}
int main(){
    page p;
    string s;
    cout<<"Enter a string:";
    cin>>s;
    p.page_replacement(s);
    cout<<"Total number of page faults:"<<p.get_miss()<<endl;
    return 0;
}