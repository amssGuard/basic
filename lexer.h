#pragma once

#include<iostream>
#include<string>
#include<vector>

using std::vector;
using std::string;
using std::cin;
using std::cout;
using std::endl;

const string digit = "0123456789";
const string TT_INT = "INT";
const string TT_FLOAT = "FLOAT";
const string TT_PLUS = "PLUS";
const string TT_MINUS = "MINUS";
const string TT_MUL = "MUL";
const string TT_DIV = "DIV";
const string TT_LPAREN = "LPAREN";
const string TT_RPAREN = "RPAREN";

struct Token{
    string type;
    string value;
};

class Lexer{
private:
    string text;
    int pos;
    char current_char;

public:
    Lexer(const string& text): text(text), pos(0), current_char(text[0]){}

    void advance(){
        pos++;
        if(pos < text.length()){
            current_char = text[pos];
        } else {
            current_char = '\0';
        }
    }

    bool numeric(const char& c) const {
        return digit.find(c) != string::npos;
    }

    Token make_number(){
        string value;
        int dot_cnt = 0;
        while(current_char !='\0' && (numeric(current_char) || (current_char == '.'))){
            if(current_char == '.'){
                if(dot_cnt>=1)break;
                dot_cnt++;
                value += '.';
            }else{
                value += current_char;
            }
            advance();
        }
        if(dot_cnt == 0)
            return {TT_INT, value};
        return {TT_FLOAT, value};
    }

    vector<Token> generate_tokens(){
        vector<Token> tokens;
        while(current_char != '\0'){
            if(current_char == '\t' || current_char==' '){
                advance();
                continue;
            }
            if(current_char == '+'){
                tokens.push_back({TT_PLUS, "+"});
                advance();
            }else if(current_char == '-'){
                tokens.push_back({TT_MINUS, "-"});
                advance();
            }else if(current_char == '*'){
                tokens.push_back({TT_MUL, "*"});
                advance();
            }else if(current_char == '/'){
                tokens.push_back({TT_DIV, "/"});
                advance();
            }else if(numeric(current_char)){
                tokens.push_back(make_number());
            }else{
                cout<<"Illegal character: "<<current_char<<endl;
                return {};
            }
        }
        return tokens;
    }
};


