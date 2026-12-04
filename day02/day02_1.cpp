#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <chrono>

const std::unordered_map<char, int> from_r = { {'r', 6}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5} };
const std::unordered_map<char, int> from_o = { {'r', 5}, {'o', 6}, {'y', 1}, {'g', 2}, {'b', 3}, {'v', 4} };
const std::unordered_map<char, int> from_y = { {'r', 4}, {'o', 5}, {'y', 6}, {'g', 1}, {'b', 2}, {'v', 3} };
const std::unordered_map<char, int> from_g = { {'r', 3}, {'o', 4}, {'y', 5}, {'g', 6}, {'b', 1}, {'v', 2} };
const std::unordered_map<char, int> from_b = { {'r', 2}, {'o', 3}, {'y', 4}, {'g', 5}, {'b', 6}, {'v', 1} };
const std::unordered_map<char, int> from_v = { {'r', 1}, {'o', 2}, {'y', 3}, {'g', 4}, {'b', 5}, {'v', 6} };


int main() {
    std::ifstream infile("day02-input.txt");
    std::string program;
    std::getline(infile, program);

    std::chrono::steady_clock::time_point begin = std::chrono::steady_clock::now();
    char curr_waypoint = 'r';
    uint64_t distance = 0;
    for(uint64_t i=0; i<program.size(); ++i) {
        char c = program[i];
        switch(curr_waypoint) {
            case 'r': distance += from_r.at(c); break;
            case 'o': distance += from_o.at(c); break;
            case 'y': distance += from_y.at(c); break;
            case 'g': distance += from_g.at(c); break;
            case 'b': distance += from_b.at(c); break;
            case 'v': distance += from_v.at(c); break;
        }
        curr_waypoint = c;
    }
    std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();
    
    std::cout << "time:"<< std::chrono::duration_cast<std::chrono::microseconds>(end - begin).count() << "[us]\n";
    
    std::cout << "Distance:"<<distance << '\n';

    return 0;
}