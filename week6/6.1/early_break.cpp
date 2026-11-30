#include <iostream>
#include <fstream>
#include <cstdlib>
#include <string> 
#include <vector>

// cstdlib header needed for EXIT_FAILURE

int main(){
    std::ifstream infile; 
    std::string filename; 
    std::cin >> filename; 
    infile.open(filename + ".txt");
    std::vector<std::string> v;

    if(!infile.is_open()){ // note the !: "if the file is not open"...
        std::cout << "error opening file" << std::endl;
        return EXIT_FAILURE;
        // ...after we print an error message
        // we use the return to terminate function main
        // with code EXIT_FAILURE that represents something going wrong

    }

    // if the return is executed above (because the program enters the if)
    // then the following lines are not executed

    // the following lines are the same as in the corresponding example above

    std::string tmp;

    while(infile >> tmp){
        v.push_back(tmp);
    }
    for(int i=v.size() -1; i >= 0; i--){
        std::cout << v[i] << std::endl; 
    }

    infile.close();
}