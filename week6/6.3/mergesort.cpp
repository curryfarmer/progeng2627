#include <iostream> 
#include <vector>

void merge_vectors_int(const std::vector<int>& v1, const std::vector<int>& v2, std::vector<int>& merged){
    //Takes v1 and v2 and returns merged which is the sorted version of v1 and v2 
    //Im thinking pointer approach

    int pointer_1 = 0; 
    int pointer_2 = 0; 

    merged.clear(); 

    //Flush merged first 

    while((pointer_1 < v1.size()) && (pointer_2 < v2.size())){
        // look at v1[p1] and v2[p2] and see which one is lower. Add that to the merged vector. 
        if(v1[pointer_1] <= v2[pointer_2]){
            merged.push_back(v1[pointer_1]);
            pointer_1 ++ ;
        }else{
            merged.push_back(v2[pointer_2]) ;
            pointer_2 ++ ;
        }
    }
    while(pointer_1 < v1.size()){
        merged.push_back(v1[pointer_1]);
        pointer_1 ++ ;
    }
    while(pointer_2 < v2.size()){
        merged.push_back(v2[pointer_2]);
        pointer_2 ++ ;
    }


}

void run_test(const std::string& name,
              const std::vector<int>& v1,
              const std::vector<int>& v2,
              const std::vector<int>& expected,
              std::vector<int> out = {}) {
    merge_vectors_int(v1, v2, out);
    std::cout << (out == expected ? "passed   " : "FAILED   ") << name << std::endl;
}

int main() {
    run_test("original",            {1, 3, 5, 6},  {4, 6, 10},          {1, 3, 4, 5, 6, 6, 10});
    run_test("both empty",          {},            {},                  {});
    run_test("v1 empty",            {},            {1, 2, 3},           {1, 2, 3});
    run_test("v2 empty",            {4, 5},        {},                  {4, 5});
    run_test("v1 all below v2",     {1, 2},        {3, 4, 5},           {1, 2, 3, 4, 5});
    run_test("v2 all below v1",     {7, 8, 9},     {1, 2},              {1, 2, 7, 8, 9});
    run_test("perfect interleave",  {1, 3, 5},     {2, 4, 6},           {1, 2, 3, 4, 5, 6});
    run_test("all equal",           {2, 2},        {2, 2, 2},           {2, 2, 2, 2, 2});
    run_test("equal last elements", {1, 6},        {6},                 {1, 6, 6});
    run_test("single elements",     {5},           {3},                 {3, 5});
    run_test("negatives",           {-5, 0, 3},    {-2, -1, 4},         {-5, -2, -1, 0, 3, 4});
    run_test("uneven lengths",      {50},          {1, 2, 3, 4, 5, 6},  {1, 2, 3, 4, 5, 6, 50});
    run_test("out pre-filled",      {1},           {2},                 {1, 2},  {9, 9, 9});
}