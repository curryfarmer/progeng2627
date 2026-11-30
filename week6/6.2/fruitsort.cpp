#include <iostream>
#include <fstream>
#include <cstdlib>
#include <vector>
#include <string>

int search_vector(std::string s, const std::vector<std::string>& vin){
    for(std::size_t i = 0; i < vin.size(); i++){
        if(vin[i] == s){
            return i;
        }
    }
    return -1;
}

void union_vector(const std::vector<std::string>& vin1, const std::vector<std::string>& vin2, std::vector<std::string>& vout){
    vout.clear();
    for(std::size_t i = 0; i < vin1.size(); i++){
        if(search_vector(vin1[i], vout) == -1){
            vout.push_back(vin1[i]);
        }
    }
    for(std::size_t i = 0; i < vin2.size(); i++){
        if(search_vector(vin2[i], vout) == -1){
            vout.push_back(vin2[i]);
        }
    }
}

void intersection_vector(const std::vector<std::string>& vin1, const std::vector<std::string>& vin2, std::vector<std::string>& vout){
    vout.clear();
    for(std::size_t i = 0; i < vin1.size(); i++){
        if(search_vector(vin1[i], vin2) != -1 && search_vector(vin1[i], vout) == -1){
            vout.push_back(vin1[i]);
        }
    }
}

bool read_file(const std::string& filename, std::vector<std::string>& v){
    std::ifstream infile(filename);
    if(!infile.is_open()){
        return false;
    }
    std::string tmp;
    while(infile >> tmp){
        v.push_back(tmp);
    }
    return true;
}

bool write_file(const std::string& filename, const std::vector<std::string>& v){
    std::ofstream outfile(filename);
    if(!outfile.is_open()){
        return false;
    }
    for(std::size_t i = 0; i < v.size(); i++){
        outfile << v[i] << std::endl;
    }
    return true;
}

int main(){
    std::string filename1, filename2;
    std::cout << "first input file: ";
    std::cin >> filename1;
    std::cout << "second input file: ";
    std::cin >> filename2;

    std::vector<std::string> vin1, vin2;
    if(!read_file(filename1, vin1) || !read_file(filename2, vin2)){
        std::cout << "error opening input file" << std::endl;
        return EXIT_FAILURE;
    }

    std::vector<std::string> vunion, vinter;
    union_vector(vin1, vin2, vunion);
    intersection_vector(vin1, vin2, vinter);

    if(!write_file("union.txt", vunion) || !write_file("intersection.txt", vinter)){
        std::cout << "error opening output file" << std::endl;
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}