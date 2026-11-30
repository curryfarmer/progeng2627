#include <fstream> 
#include <vector> 
#include <string> 
#include <iostream> 

int main(){
    std::vector<std::string> words; 
    std::vector<int> wordcount; 
    //read words file 
    std::ifstream infile("words.txt");
    if (!infile.is_open()){
        std::cout << "could not open file" << std::endl; 
        return 1; 
    }
    std::string word; 
    while (infile >> word){
        words.push_back(word); 
        wordcount.push_back(0); 
    }
    infile.close();

    //read text file 
    infile.open("text.txt"); 
    if (!infile.is_open()){
        std::cout << "could not open file" << std::endl; 
        return 1; 
    }
    while (infile >> word){
        for(int i = 0; i < words.size(); i++){
            if(word== words[i]){
                wordcount[i] ++; 
            }
        }
    }
    infile.close();

    for(int i = 0; i < words.size(); i++){
        std::cout << words[i] <<  " : " << wordcount[i] << std::endl; 
    }

}