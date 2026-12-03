#include <bits/stdc++.h>
using namespace std;

class expert_system{
    vector<string> symptoms;
    struct Rule{
        string category;
        vector<string> symptoms;
        string disease;
    };
    vector<Rule> rule;

    public:
    expert_system() {
        symptoms = {"Nausea", "Sore Throat", "Cough", "Fever", "Dizziness", "Headache"};
        rule = {
            {"Respiratory", {"Fever", "Cough", "Sore Throat"}, "Common Cold"},
            {"Respiratory", {"Fever", "Cough", "Headache"}, "Flu"},
            {"Respiratory", {"Fever", "Sore Throat"}, "Strep Throat"},
            {"Neurological", {"Headache"}, "Migraine"},
            {"Neurological", {"Dizziness", "Nausea"}, "Vertigo"}
        };
    }

    vector<string> input_user_symptoms();
    void diagnose();
    void display(vector<string> possible_disease, vector<string> category_disease);
};

vector<string> expert_system :: input_user_symptoms() {
    vector<string> user_symptoms;
    for(int i = 0; i < symptoms.size(); i++) {
        char c;
        cout<<"Do you have "<<symptoms[i]<<" (y / n): ";
        cin>>c;
        if(c == 'y') {
            user_symptoms.push_back(symptoms[i]);
        }
    }
    return user_symptoms;
}

void expert_system :: diagnose() {
    vector<string> user_symptoms = input_user_symptoms();
    vector<string> possible_disease;
    vector<string> category_disease;

    for(int i = 0; i < rule.size(); i++) {
        bool match = true;
        for(int j = 0; j < rule[i].symptoms.size(); j++) {
            if(find(user_symptoms.begin(), user_symptoms.end(), rule[i].symptoms[j]) == user_symptoms.end()) {
                match = false;
                break;
            }
        }

        if(match) {
            possible_disease.push_back(rule[i].disease);
            category_disease.push_back(rule[i].category);
        }
    }

    display(possible_disease, category_disease);
}

void expert_system :: display(vector<string> possible_disease, vector<string> category_disease) {
    const char separator = ' ';
    const int namewidth = 30;

    cout<<left<<setw(namewidth)<<setfill(separator)<<"Possible Disease";
    cout<<left<<setw(namewidth)<<setfill(separator)<<"Category Disease";
    cout<<endl;

    for(int i = 0; i < possible_disease.size(); i++) {
        cout<<left<<setw(namewidth)<<setfill(separator)<<possible_disease[i];
        cout<<left<<setw(namewidth)<<setfill(separator)<<category_disease[i];
        cout<<endl;
    }
}



int main() {
    expert_system es;

    es.diagnose();
    return 0;
}