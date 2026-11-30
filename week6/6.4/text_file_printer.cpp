#include <iostream>
#include <string>
#include <vector> 
#include <fstream>

// argc is the number of command line arguments
// argv is an array of C-style strings
// we'll see what this means more in detail later on

int main(int argc, char* argv[]){
    char* fileaddress; 
    fileaddress = argv[1]; //argv 0 is the .exe name
    std::ifstream infile(fileaddress);
    std::string tmp;
    std::string outstring; 
    if(!infile.is_open()){
        std::cout << "File DNE " <<std::endl; 
        return 0;
    }
    while(infile >> tmp){
        outstring += tmp;
        outstring += " ";
    }
    std::cout << outstring << std::endl;
    return 1;
}