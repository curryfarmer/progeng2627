#include <iostream> 
#include <fstream> 
#include <string>
#include <vector>

int main(){

    //loading translations: 

    std::vector<std::string> before_tl, after_tl; 
    std::ifstream infile("translations.txt");
    if (!infile.is_open()){
        std::cout << "File could not be found" <<std::endl; 
        return 0; 
    }

    std::string first_word, second_word;    
    while(infile >> first_word >> second_word){
        before_tl.push_back(first_word);
        after_tl.push_back(second_word); 
    }

    infile.close();

    //loading text: 

    infile.open("text.txt"); 
    if (!infile.is_open()){
        std::cout << "File could not be found " <<std::endl; 
        return 0; 
    }
    
    std::string word; 
    std::vector<std::string> tmp; 
    std::string outstring; 

    //establishing outfile conn before writing: 
    while(infile >> word){
        tmp.clear();
        tmp.push_back(word); 

        //translator loop 
        for(int i = 0; i < before_tl.size(); i++){
            if(tmp[0] == before_tl[i]){
                tmp[0] = after_tl[i]; 
            }
        }

        outstring += tmp[0]; 
        outstring += " ";
        
    }
    std::ofstream outfile("out.txt"); 
    outfile << outstring << std::endl;
    outfile.close();



    
}