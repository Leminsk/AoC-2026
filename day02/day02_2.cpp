#include <iostream>
#include <fstream>
#include <string>
#include <map>

const std::map<int, char, std::greater<int>> from_r = { {6, 'r'}, {5, 'v'}, {4, 'b'}, {3, 'g',}, {2, 'y',}, {1, 'o'} };
const std::map<int, char, std::greater<int>> from_o = { {6, 'o'}, {5, 'r'}, {4, 'v'}, {3, 'b',}, {2, 'g',}, {1, 'y'} };
const std::map<int, char, std::greater<int>> from_y = { {6, 'y'}, {5, 'o'}, {4, 'r'}, {3, 'v',}, {2, 'b',}, {1, 'g'} };
const std::map<int, char, std::greater<int>> from_g = { {6, 'g'}, {5, 'y'}, {4, 'o'}, {3, 'r',}, {2, 'v',}, {1, 'b'} };
const std::map<int, char, std::greater<int>> from_b = { {6, 'b'}, {5, 'g'}, {4, 'y'}, {3, 'o',}, {2, 'r',}, {1, 'v'} };
const std::map<int, char, std::greater<int>> from_v = { {6, 'v'}, {5, 'b'}, {4, 'g'}, {3, 'y',}, {2, 'o',}, {1, 'r'} };


int main() {
    std::ifstream infile("day02-input.txt");
    std::string program;
    std::getline(infile, program);

    std::map<char, int, std::greater<int>> waypoint_counter = { {'r', 0}, {'o', 0}, {'y', 0}, {'g', 0}, {'b', 0}, {'v', 0} };
    for(uint64_t i=0; i<program.size(); ++i) {
        ++(waypoint_counter[program[i]]);
    }

    char curr_waypoint = 'r';
    uint64_t distance = 0;
    const std::map<int, char, std::greater<int>>* p;
    while(
        waypoint_counter['r'] > 0 || waypoint_counter['o'] > 0 || waypoint_counter['y'] > 0 ||
        waypoint_counter['g'] > 0 || waypoint_counter['b'] > 0 || waypoint_counter['n'] > 0
    ) {
        switch(curr_waypoint) {
            case 'r': p = &from_r; break;
            case 'o': p = &from_o; break;
            case 'y': p = &from_y; break;
            case 'g': p = &from_g; break;
            case 'b': p = &from_b; break;
            case 'v': p = &from_v; break;
        }

        for(auto const& [val, instruction] : *p) {
            if(waypoint_counter[instruction] > 0) {
                distance += val;
                --(waypoint_counter[instruction]);
                curr_waypoint = instruction;
                break;
            }
        }        
    }
    
    std::cout << "Distance:"<<distance << '\n';

    return 0;
}