#include<iostream>
#include<string>
#include "lexer.h"

using std::string;
using std::cin;
using std::cout;
using std::endl;

void run(const string& input){
    cout<<"input: "<<input<<endl;
    Lexer lexer(input);
    vector<Token> tokens = lexer.generate_tokens();
    for(const auto& token : tokens){
        cout<<"Token: "<<token.type<<", Value: "<<token.value<<endl;
    }
}

int main(){
    string input;
    while(true){
        getline(cin, input);
        run(input);
    }
}