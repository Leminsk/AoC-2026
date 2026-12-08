#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <chrono>
#include <unordered_map>

enum class INS_TYPE {
    ABSOLUTE_POSITION,
    RELATIVE_POSITION,
    HALFWAY_POSITION,
};

INS_TYPE get_instruction_type(const std::string& ins, int& relevant_index) {
    size_t i = ins.find("at");
    if(i != std::string::npos) {
        relevant_index = static_cast<int>(i) + 3; // start of X of coordinates
        return INS_TYPE::ABSOLUTE_POSITION;
    }
    i = ins.find("from");
    if(i != std::string::npos) {
        relevant_index = static_cast<int>(i) + 5; // reference label
        return INS_TYPE::RELATIVE_POSITION;
    }
    i = ins.find("between");
    relevant_index = static_cast<int>(i) + 8; // first reference label 
    return INS_TYPE::HALFWAY_POSITION;
}

bool is_allowed(const char& c) {
    static const char allowed[12] = {'-','+','0','1','2','3','4','5','6','7','8','9'};
    for(int i=0; i<12; ++i) {
        if(allowed[i] == c) {
            return true;
        }
    }
    return false;
}

INS_TYPE parse_instruction(
    const std::string& ins, 
    std::string& left_arg,
    int& x, int& y,
    std::string& label1, std::string& label2
) {
    std::string main_label = "";
    for(int i=0; ins[i] != ' '; ++i) {
        main_label += ins[i];
    }
    left_arg = main_label;

    int ref_index;
    INS_TYPE t = get_instruction_type(ins, ref_index);
    int i = ref_index;
    switch(t) {
        case INS_TYPE::ABSOLUTE_POSITION: {
            std::string sx = "";
            std::string sy = "";
            for(; ins[i] != ','; ++i) { sx += ins[i]; }
            ++i;
            for(; i<ins.size(); ++i) { sy += ins[i]; }
            x = std::stoi(sx);
            y = std::stoi(sy);
        } break;
        case INS_TYPE::RELATIVE_POSITION: {
            std::string label = "";
            for(; i<ins.size(); ++i) { label += ins[i]; }
            label1 = label;

            i = static_cast<int>(ins.find("is")) + 3;
            std::string rx = "";
            std::string ry = "";
            for(; ins[i] != ','; ++i) { rx += ins[i]; }
            ++i;
            for(; ins[i] != ' '; ++i) { ry += ins[i]; }
            x = std::stoi(rx);
            y = std::stoi(ry);
        } break;
        case INS_TYPE::HALFWAY_POSITION: {
            std::string label_1 = "";
            for(; ins[i] != ' '; ++i) { label_1 += ins[i]; }
            i += 5;
            std::string label_2 = "";
            for(; i<ins.size(); ++i) { label_2 += ins[i]; }
            label1 = label_1;
            label2 = label_2;
        } break;
    }

    return t;
}

// ain't this the silliest DFS
void dive_label(
    const std::string& label, 
    const std::vector<std::string>& instructions,
    const std::unordered_map<std::string, std::vector<int>>& label_instructions,
    const std::unordered_map<std::string, std::pair<int,int>>& known_locations,
    int& out_x, int& out_y
) {
    if(known_locations.find(label) != known_locations.end()) {
        // found it
        out_x = known_locations.at(label).first;
        out_y = known_locations.at(label).second;
        return;
    }

    // search for relative instruction of someone we know
    std::vector<int> ins_indices = label_instructions.at(label);
    for(const int& i : ins_indices) {
        std::string left_label;
        int x, y;
        std::string arg1, arg2;
        INS_TYPE t = parse_instruction(instructions[i], left_label, x, y, arg1, arg2);
        switch(t) {
            case INS_TYPE::RELATIVE_POSITION: {
                int refx, refy;
                dive_label(arg1, instructions, label_instructions, known_locations, refx, refy);
                out_x = x + refx;
                out_y = y + refy;
            } break;
            case INS_TYPE::HALFWAY_POSITION: {
                int refx1, refy1, refx2, refy2;
                dive_label(arg1, instructions, label_instructions, known_locations, refx1, refy1);
                dive_label(arg2, instructions, label_instructions, known_locations, refx2, refy2);
                out_x = (refx1 + refx2) / 2;
                out_y = (refy1 + refy2) / 2;
            } break;
            case INS_TYPE::ABSOLUTE_POSITION: {
                // won't happen because it would already be in known_locations
            } break;
        }
    }
}


int main() {
    std::ifstream infile("day07-input.txt");
    std::string line;
    std::vector<std::string> instructions = {};
    int shovel_index;
    int instructions_size = 0;

    std::unordered_map<std::string, std::pair<int,int>> known_locations;
    std::unordered_map<std::string, std::vector<int>> label_instruction;

    while(std::getline(infile, line)) {
        instructions.push_back(line);
        if(line.substr(0, 6) == "SHOVEL") {
            shovel_index = instructions_size;
        } else {
            std::string left_label, dum, dumb;
            int x, y;
            INS_TYPE t = parse_instruction(line, left_label, x, y, dum, dumb);
            if(label_instruction.find(left_label) != label_instruction.end()) {
                label_instruction[left_label].push_back(instructions_size);
            } else {
                label_instruction[left_label] = { instructions_size };
            }
            if(t == INS_TYPE::ABSOLUTE_POSITION) {
                known_locations[left_label] = { x, y };
            }
        }
        ++instructions_size;
    }

    std::chrono::steady_clock::time_point begin = std::chrono::steady_clock::now();
    
    int finalx, finaly;

    std::string left_arg;
    int x, y;
    std::string arg1, arg2;
    INS_TYPE t = parse_instruction(instructions[shovel_index], left_arg, x, y, arg1, arg2);
    switch(t) {
        case INS_TYPE::RELATIVE_POSITION: {
            int refx, refy;
            dive_label(arg1, instructions, label_instruction, known_locations, refx, refy);
            finalx = x + refx;
            finaly = y + refy;
        } break;
        case INS_TYPE::HALFWAY_POSITION: {
            int refx1, refy1, refx2, refy2;
            dive_label(arg1, instructions, label_instruction, known_locations, refx1, refy1);
            dive_label(arg2, instructions, label_instruction, known_locations, refx2, refy2);
            finalx = (refx1 + refx2) / 2;
            finaly = (refy1 + refy2) / 2;
        } break;
    }

    std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();
    
    std::cout << "time:"<< std::chrono::duration_cast<std::chrono::microseconds>(end - begin).count() << "[us]\n";

    std::cout << "coordinates:" << finalx <<','<< finaly << '\n';

    return 0;
}