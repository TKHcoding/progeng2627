#include <iostream>
#include <vector>
#include <string>

//checking horizontal rows
void find_words(const std::vector<std::string>& grid,
const std::vector<std::string>& words,
std::vector<std::string>& solution,
std::vector<std::string>& not_found){

    for(int i = 0; i < grid.size(); i++){//making the solution vector
        solution.push_back(std::string(grid[i].size(), '#'));
    }

    std::vector<bool> found(words.size(), false);


    for(int row = 0; row < grid.size(); row++){//row number
        for(int col = 0; col < grid[0].size(); col++){//taking advantage of the fact all elements in grid has same length, col counter
            for(int n = 0; n < words.size(); n++){//counting words in the list of words given

                if(col + words[n].size() <= grid[0].size()){
                    bool match = true;
                    int length = 0;

                    while(length < words[n].size() && match ==true){
                        if(words[n][length] != grid[row][col + length]){
                            match = false;
                        }

                        length++;
                    }

                    if(match){
                        found[n] = true; // to update not_found vector later

                        length = 0;

                        while(length < words[n].size()){ // overwriting of words onto solution vector
                            solution[row][length + col] = words[n][length];
                            length ++;
                        }
                    }

                }

            }
        }
    }

    //repeating overwriting and scanning for vertical rows
    for(int row = 0; row < grid.size(); row++){//row number
        for(int col = 0; col < grid[0].size(); col++){//taking advantage of the fact all elements in grid has same length, col counter
            for(int n = 0; n < words.size(); n++){//counting words in the list of words given

                if(row + words[n].size() <= grid.size()){
                    bool match = true;
                    int length = 0;

                    while(length < words[n].size() && match ==true){
                        if(words[n][length] != grid[row + length][col]){
                            match = false;
                        }

                        length++;
                    }

                    if(match){
                        found[n] = true; // to update not_found vector later

                        length = 0;

                        while(length < words[n].size()){ // overwriting of words onto solution vector
                            solution[row + length][col] = words[n][length];
                            length ++;
                        }
                    }

                }

            }
        }
    }

    //filling up not found vector
    for(int i = 0; i < found.size(); i++){
        if(!found[i]){
            not_found.push_back(words[i]);
        }
    }


}








int main(){

    std::vector<std::string> grid = {
        "xappleg",
        "dzeazkg",
        "zwazzbx",
        "dxnqzoy",
        "qyueytp",
        "pythtyg"
    };

    
    std::vector<std::string> words = {"peanut", "bot", "mango", "apple", "cinnamon"};
    std::vector<std::string> solution;
    std::vector<std::string> not_found;

    find_words(grid, words, solution, not_found); 

    std::vector<std::string> expected_solution = {
        "#apple#",
        "##e####",
        "##a##b#",
        "##n##o#",
        "##u##t#",
        "##t####"
    };

    std::vector<std::string> expected_not_found = {"mango", "cinnamon"};

    if( (solution == expected_solution) && (not_found == expected_not_found) ){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution.size(); i++){
        std::cout << solution[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl;
    }

}