#include <iostream>
#include <string>
#include <vector>

// for std::pair
#include <utility>

std::string char_to_string(char c){
    std::string s;
    s.push_back(c);
    return s;
}

bool is_palindrome(std::string s){
    // complete this function

    //1) treating inputs
    std::string clean_string; 
    for(int i = 0; i < s.size(); i ++){
        if(s[i] != ' '){
            clean_string += s[i];
        }
    }

    //3) reverse string 
    std::string reverse_string; 
    for(int i = clean_string.size() - 1; i >= 0; i--){
        reverse_string += clean_string[i];
    }

    //4) equality check 
    return(reverse_string == clean_string);m2
}

int main(){

    std::vector<std::pair<std::string, bool>> test_cases = 
    {
        {"a man a plan a canal panama", true}, 
        {"a man plan a canal panama", false},
        {"a toyota", true},
        {"never odd or even", true},
        {"never even or odd", false}
    };

    for(int i = 0; i < test_cases.size(); i++){
        // each variable of type std::pair has two fields called first and second

        bool test = is_palindrome(test_cases[i].first);

        if(test == test_cases[i].second){
            std::cout << "passed" << std::endl;
        }
        else{
            std::cout << "FAILED" << std::endl;
            std::cout << test_cases[i].first << std::endl;
            std::cout << "expected: " << test_cases[i].second << std::endl;
            std::cout << "got: " << test << std::endl;
        }
    }
}