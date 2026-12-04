#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <chrono>

int main() {
    std::ifstream infile("day03-input.txt");
    std::string program;
    std::string line;

    std::vector<std::string> map = {};

    while(std::getline(infile, line)) {
        map.push_back(line);
    }

    std::chrono::steady_clock::time_point begin = std::chrono::steady_clock::now();

    const int ROW_LIMIT = map[0].size() - 1;
    const int COL_LIMIT = map.size() - 1;

    uint64_t square_counter = 0;

    for(int row=0; row<COL_LIMIT; ++row) {
        for(int col=0; col<ROW_LIMIT; ++col) {
            if(map[row][col] == '#') {

                for(int i=col+1; i<=ROW_LIMIT; ++i) {
                    if(map[row][i] == '#') {
                        int length = i - col;
                        int second_row = row + length;
                        if(second_row > COL_LIMIT) { break; }
                        if(map[second_row][col] == '#' && map[second_row][i] == '#') {
                            ++square_counter;
                        }
                    }
                }

            }
        }
    }
    std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();
    
    std::cout << "time:"<< std::chrono::duration_cast<std::chrono::microseconds>(end - begin).count() << "[us]\n";

    std::cout << "Squares:"<<square_counter << '\n';

    return 0;
}