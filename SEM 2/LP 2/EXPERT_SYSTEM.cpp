#include <bits/stdc++.h>
using namespace std;

class Disease {
    public:
        vector<string> symptoms;
        map<string, vector<string>> diseases;
        struct Rule {
            string category;
            vector<string> symptoms;
            string disease;
        };
        vector<Rule> rules;

        Disease() {
            symptoms = {"Fever", "Cough", "Headache", "Sore Throat", "Dizziness", "Nausea"};
            diseases = {
                {"Common Cold", {"Fever", "Cough", "Headache", "Sore Throat"}},
                {"Flu", {"Fever", "Cough", "Headache"}},
                {"Strep Throat", {"Fever", "Sore Throat"}},
                {"Migraine", {"Headache"}},
                {"Vertigo", {"Dizziness", "Nausea"}}
            };
            rules = {
                {"Respiratory", {"Fever", "Cough", "Sore Throat"}, "Common Cold"},
                {"Respiratory", {"Fever", "Cough", "Headache"}, "Flu"},
                {"Respiratory", {"Fever", "Sore Throat"}, "Strep Throat"},
                {"Neurological", {"Headache"}, "Migraine"},
                {"Neurological", {"Dizziness", "Nausea"}, "Vertigo"}
            };
        }

        vector<string> getUserInput();
        void diagnose();
};   

vector<string> Disease :: getUserInput() {
    vector<string> userSymptoms;
    
    for(int i = 0; i < symptoms.size(); i++) {
        char c;
        cout<<"Do you have "<<symptoms[i]<<" (y/n):";
        cin>>c;

        if(c == 'y') {
            userSymptoms.push_back(symptoms[i]);
        }
    }

    return userSymptoms;
}

void Disease :: diagnose() {
    vector<string> userSymptoms = getUserInput();
    vector<string> possibleDisease;
    vector<string> categoryDisease;
    
    for(int i = 0; i < rules.size(); i++) {
        bool match = true;

        for(int j = 0; j < rules[i].symptoms.size(); j++) {
            if(find(userSymptoms.begin(), userSymptoms.end(), rules[i].symptoms[j]) == userSymptoms.end()) {
                match = false;
                break;
            }
        }

        if(match) {
            possibleDisease.push_back(rules[i].disease);
            categoryDisease.push_back(rules[i].category);
        }
    }

    if(!possibleDisease.empty()) {
        const char separator = ' ';
        const int nameWidth = 30;
        cout<<"Possible Disease"<<endl;

        for(int i = 0; i < possibleDisease.size(); i++) {
            cout << left << setw(nameWidth) << setfill(separator) << possibleDisease[i];
            cout << left << setw(nameWidth) << categoryDisease[i];
            cout<<endl;
        }
    }
    else {
        cout<<"No matching disease found"<<endl;
    }
}

int main() {
    Disease D;
    D.diagnose();
    return 0;
}