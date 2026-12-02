#include <vector>
#include <string>
#include <iostream> 
#include <fstream>

//functions: 

void get_row(const std::vector<std::string>& grid, int r,  std::string& out){
    out = grid[r]; 
}

void get_column(const std::vector<std::string>& grid, int r, int n_rows, std::string& out){
    out = "";
    for(int i=0; i< n_rows; i++){
        out += grid[i][r]; 
    }
}

//Helper function: Row-based wordsearch
// i: str, o: indexes of word as a vector, else  -1 -1 or some false flag value. 

std::vector<int> wordsearch(const std::string& searched_string, const std::string& target_word){
    int searching_pointer_max = searched_string.size() - target_word.size();
    int target_word_size = target_word.size();
    std::vector<int> word_indices;
    for(int i = 0; i <= searching_pointer_max; i++){
        int search_outcome; 
        search_outcome = searched_string.compare(i, target_word_size, target_word);
        if(search_outcome == 0){ 
            word_indices = {i, i + target_word_size};
            return word_indices; 
        }
    }
    word_indices = {-1};
    return word_indices; 
}

//Helper function: Map editing 
// i: bitmap in the form of vector<str>, o: bitmap in the form of vector<str> 
void edit_bitmap(std::vector<std::vector<int>>& bitmap, const std::vector<int>& word_indices, const bool& r_or_c, const int& target_row_or_column)
{
    if(word_indices[0] == -1){
        // for when the word doesnt exist 
        return; 
    }
    if(r_or_c == 0){
        //this is where we treat rows 
        for(int i = word_indices[0]; i < word_indices[1]; i++){
            bitmap[target_row_or_column][i] = 1; 
        }

    }else{
        //this is where we treat columns
        for(int i = word_indices[0]; i < word_indices[1]; i++){
            bitmap[i][target_row_or_column] = 1; 
        }
    }
}

bool search_lines(const std::vector<std::string>& lines,
                  const std::string& word,
                  std::vector<std::vector<int>>& bitmap,
                  bool is_column)
{
    for(int i = 0; i < static_cast<int>(lines.size()); i++){
        std::vector<int> indices = wordsearch(lines[i], word);
        if(indices[0] != -1){
            edit_bitmap(bitmap, indices, is_column, i);
            return true;
        }
    }
    return false;
}

void find_words(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
){
    //Basics: 
    solution.clear();
    not_found.clear();
    //Part 1: 
    //We obtain important constants from the grid, such as n rows and n columns 
    int n_rows = grid.size();
    int n_columns = grid[0].size();
    //We initiate a blank map 
    std::vector<std::vector<int>> bitmap; 

    for(int i = 0; i < n_rows; i++){
        std::vector<int> tmp_row; 
        for(int q = 0; q < n_columns; q++){
            tmp_row.push_back(0);
        }
        bitmap.push_back(tmp_row);
        tmp_row.clear();
    }
    //Helper function: get column, get row, see top. 

    std::vector<std::string> columnset; 
    std::vector<std::string> rowset; 
    //the output should be a columnset and a rowset 

    for(int r=0; r < n_rows; r++){
        std::string out; 
        get_row(grid, r, out);
        rowset.push_back(out);
    }

    for(int r=0; r < n_columns; r++){
        std::string out; 
        get_column(grid, r, n_rows, out);
        columnset.push_back(out);
    }

    //Part 2: 
    //Wordsearch

    //While loop that calls wordsearch, map editing, and edits the search list. 
    //This should edit the bitmask to its final form, and give the final notfound list 

    bool word_found = false; 
    std::vector<int> indices;

    for(int q = 0; q< words.size(); q++){
        std::string current_word = words[q];

        bool word_found = search_lines(rowset, current_word, bitmap, false);
        if(!word_found){
            word_found = search_lines(columnset, current_word, bitmap, true);
        }
        if(!word_found){
            not_found.push_back(current_word);
        }

    }


    //Part 3: 
    //We fit the bitmask over the original grid, to give an output grid (solution)

    solution = grid; 

    for(int i = 0; i < bitmap.size(); i++){
        for(int q = 0; q < bitmap[0].size(); q++){
            if(bitmap[i][q] == 0){
                solution[i][q] = '#';
            }
        }
    }


}

int main(int argc, char* argv[]){
    //Part 4: 
    //input for grid and words, i think use files
    if(argc < 5){
        std::cout << "insufficient arguments: gridfile, wordfile, outfile, notfound" << std::endl; 
        return 1;
    }

    std::ifstream infile(argv[1]);

    if(! infile.is_open()){
        std::cout << "Grid file not found " << std::endl; 
        return 1; 
    }

    std::string tmp; 
    std::vector<std::string> grid; 

    while(infile >> tmp){
        grid.push_back(tmp);
    }

    infile.close();

    infile.open(argv[2]); 

    if(! infile.is_open()){
        std::cout << "Word file not found " << std::endl; 
        return 1; 
    }

    std::vector<std::string> words; 

    while(infile >> tmp){
        words.push_back(tmp); 
    }
    
    std::vector<std::string> solution; 
    std::vector<std::string> not_found; 

    find_words(grid, words, solution, not_found); 

    std::ofstream outfile(argv[3]); 

    for(int i = 0; i < solution.size(); i++){
        outfile << solution[i] << std::endl; 
    }

    outfile.close();

    outfile.open(argv[4]);

    for(int i = 0; i < not_found.size(); i++){
    outfile << not_found[i] << std::endl; 
    }

    return 0;
}