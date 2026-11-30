#include <iostream>
#include <fstream>
#include <cstdlib>
#include <vector>
#include <string>

int main(){
    std::ifstream infile; 
    std::string infilename, outfilename;
    std::cin >> infilename; 
    infile.open(infilename + ".txt");

    std::vector<int> v;

    if(!infile.is_open()){ 
        std::cout << "error opening file" << std::endl;
        return EXIT_FAILURE;
    }

    int tmp;

    while(infile >> tmp){
        v.push_back(tmp); 
    }

    infile.close(); 

    std::ofstream outfile;
    std::cin >> outfilename; 

    outfile.open(outfilename + ".txt");


    if(!outfile.is_open()){ 
        std::cout << "error opening file" << std::endl;
        return EXIT_FAILURE;
    }

   for(int i = v.size()-1; i >=0; i--){
    outfile << v[i];
   }
   outfile.close();
    // TODO: print the content of v in reversed order
    // onto a different text file

}