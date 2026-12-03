#include <bits/stdc++.h>
using namespace std;

class SimpleChatbot {
    public:
        string getResponse(string &user_input) {
            transform(user_input.begin(), user_input.end(), user_input.begin(), ::tolower);
            if(containsKeyword(user_input, "hello")) {
                return "Hi there";
            }
            else if(containsKeyword(user_input, "how are you")) {
                return "I'm doing well, thank you.";
            }
            else if(containsKeyword(user_input, "how you doing")) {
                return "Ohh Joey plzzz";
            }
            else if(containsKeyword(user_input, "best colleges from pune")) {
                return "COEP, PICT, VIT, CUMMINS, PCCOE";
            }
            else if(containsKeyword(user_input, "best engineering branches")) {
                return "Computer Engineering, IT Engineering, ENTC Engineering";
            }
            else if(containsKeyword(user_input, "cut-offs for pict")) {
                return "\nComputer Engineering: 99.4 percentile\n IT Engineering: 98.6 percentile\n ENTC Engineering: 97.2 percentile";
            }
            else if(containsKeyword(user_input, "admissions start")) {
                return "Adimissions generally start around August";
            }
            else {
                return "I'm not sure how to respond to that";
            }
        }

        bool containsKeyword(const string &input, const string &keyword) {
            size_t found = input.find(keyword);
            return found != string :: npos;
        }
};

int main() {
    SimpleChatbot s;
    string user_input;

    cout<<"Simple ChatBot: Hello! This is Nuskaaaa"<<endl;
    while(true) {
        cout<<"You: ";
        getline(std::cin, user_input);

        if(user_input == "bye") {
            cout<<"Simple Chatbot: Goodbye! Have a great day"<<endl;
            break;
        }

        string response = s.getResponse(user_input);
        cout<<"Simple chatbot: "<<response<<endl;
    }

    return 0;
}