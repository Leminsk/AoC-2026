#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <chrono>

int iterate_for_squares(int row, int col, int col_limit, int row_limit, const std::vector<std::string>& m) {
    
    // root is m[row][col]
    char root_pair, parallel_root, parallel_pair;
    int counter = 0;
    for(int i=col+1; i<=row_limit; ++i) {
        // axis-aligned square
        if(m[row][i] == '#') { // root_pair
            int length = i - col;
            int second_row = row + length;
            if(second_row > col_limit) { break; }
            // parallel_root and parallel_pair
            if(m[second_row][col] == '#' && m[second_row][i] == '#') { 
                ++counter;
            }
        }
        // rotated squares
        for(int j=row+1; j<=col_limit; ++j) {
            root_pair = m[j][i];

            int rowdiff = j - row;
            int coldiff = i - col;
            int parallel_root_col = col - rowdiff;
            if(parallel_root_col < 0) { break; }

            if(rowdiff == coldiff) { // 45 degrees
                if(j + rowdiff > col_limit) { break; }
                parallel_root = m[j][parallel_root_col]; // conceptually the same as (col - coldiff)
                parallel_pair = m[j + rowdiff][col];
            } else {
                int pr_row = row + coldiff;
                if(pr_row + rowdiff > col_limit) { break; }
                parallel_root = m[pr_row][parallel_root_col];
                parallel_pair = m[pr_row + rowdiff][parallel_root_col + coldiff];
            }

            if(root_pair == '#' && parallel_root == '#' && parallel_pair == '#') {
                ++counter;
            }
        }
    }
    return counter;
}

int main() {
    std::ifstream infile("day03-input.txt");
    std::string program;
    std::string line;

    std::vector<std::string> map = {};

    while(std::getline(infile, line)) {
        map.push_back(line);
    }

    // last allowed
    const int ROW_LIMIT = map[0].size() - 1;
    const int COL_LIMIT = map.size() - 1;

    uint64_t square_counter = 0;

    std::chrono::steady_clock::time_point begin = std::chrono::steady_clock::now();
    for(int row=0; row<COL_LIMIT; ++row) {
        for(int col=0; col<ROW_LIMIT; ++col) {
            if(map[row][col] == '#') {
                square_counter += iterate_for_squares(row, col, COL_LIMIT, ROW_LIMIT, map);
            }
        }
    }
    std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();
    
    std::cout << "time:"<< std::chrono::duration_cast<std::chrono::milliseconds>(end - begin).count() << "[ms]\n";

    std::cout << "Squares:"<<square_counter << '\n';

    return 0;
}