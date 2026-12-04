#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <chrono>

int main() {
    std::ifstream infile("day02-input.txt");
    std::string program;
    std::getline(infile, program);

    std::chrono::steady_clock::time_point begin = std::chrono::steady_clock::now();
    std::map<char, int, std::greater<int>> waypoint_counter = { {'r', 0}, {'o', 0}, {'y', 0}, {'g', 0}, {'b', 0}, {'v', 0} };
    for(uint64_t i=0; i<program.size(); ++i) {
        ++(waypoint_counter[program[i]]);
    }

    uint64_t distance = 0;
    char curr_waypoint = 'r';
    if(waypoint_counter['r'] > 0) { 
        distance += waypoint_counter['r'] * 6; 
    }
    if(waypoint_counter['v'] > 0) { 
        distance += 5 + ((waypoint_counter['v']-1) * 6); 
        curr_waypoint = 'v';
    }
    if(waypoint_counter['b'] > 0) { 
        int offset;
        switch(curr_waypoint) {
            case 'r': offset = 4; break;
            case 'v': offset = 5; break;
        }
        distance += offset + ((waypoint_counter['b']-1) * 6); 
        curr_waypoint = 'b';
    }
    if(waypoint_counter['g'] > 0) { 
        int offset;
        switch(curr_waypoint) {
            case 'r': offset = 3; break;
            case 'v': offset = 4; break;
            case 'b': offset = 5; break;
        }
        distance += offset + ((waypoint_counter['g']-1) * 6); 
        curr_waypoint = 'g';
    }
    if(waypoint_counter['y'] > 0) { 
        int offset;
        switch(curr_waypoint) {
            case 'r': offset = 2; break;
            case 'v': offset = 3; break;
            case 'b': offset = 4; break;
            case 'g': offset = 5; break;
        }
        distance += offset + ((waypoint_counter['y']-1) * 6); 
        curr_waypoint = 'y';
    }
    if(waypoint_counter['o'] > 0) { 
        int offset;
        switch(curr_waypoint) {
            case 'r': offset = 1; break;
            case 'v': offset = 2; break;
            case 'b': offset = 3; break;
            case 'g': offset = 4; break;
            case 'y': offset = 5; break;
        }
        distance += offset + ((waypoint_counter['o']-1) * 6); 
    }
    std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();
    
    std::cout << "time:"<< std::chrono::duration_cast<std::chrono::microseconds>(end - begin).count() << "[us]\n";
    std::cout << "Distance:"<<distance << '\n';

    return 0;
}