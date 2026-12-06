#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <chrono>
#include <sstream>
#include <unordered_map>
#include <algorithm>
#include <queue>


void or_vecs(std::vector<bool>& result, const std::vector<bool>& aux) {
    for(int i=0; i<result.size(); ++i) {
        result[i] = result[i] | aux[i];
    }
}

uint64_t parse_button(uint64_t num, std::string b) {
    std::string original = std::to_string(num);
    switch(b[1]) {
        case '*': {
            uint64_t res = num * (b[2] - '0');
            std::string temp = std::to_string(res);
            if(temp.size() > 4) { return num; }
            return res;
        }
        case '/': {
            if(num > 0) { return num / (b[2] - '0'); }
            return 0;
        }
        case 'o': {
            if(num <= 7) { return num; }
            std::ostringstream str;
            str << std::oct << num;
            std::string temp = str.str();
            if(temp.size() > 4) { return num; }
            return std::stoi(temp);
        }
        case 'b': {
            std::string str_num = std::to_string(num);
            if(str_num.size() == 1) { return 0; }
            str_num.pop_back();
            return std::stoi(str_num); 
        }
        default:
            std::string str_num = std::to_string(num);
            if(b[2] == '-') {
                char ref = b[1];
                char sub = b[4];
                for(int i=0; i<str_num.size(); ++i) {
                    if(str_num[i] == ref) {
                        str_num[i] = sub;
                    }
                }
            } else {
                if(num == 0) { return b[1] - '0'; }
                str_num += b[1];
                if(str_num.size() > 4) { return num; }
            }
            return std::stoi(str_num);
    }
}

void BFS(
    const std::string& src, 
    const std::vector<std::string>& buttons,
    std::vector<bool>& numbers
) {
    uint64_t num = 0;
    numbers[num] = true;

    std::queue<std::pair<std::string, uint64_t>> q;
    q.push({ src, num });

    while(!q.empty()) {
        std::pair<std::string, uint64_t> curr_b = q.front();
        q.pop();

        uint64_t parsed = parse_button(curr_b.second, curr_b.first);
        if(numbers[parsed]) {
            continue;
        }
        numbers[parsed] = true;

        for(const std::string& neighbor : buttons) {
            q.push({ neighbor, parsed });
        }
    }
}



int main() {
    std::ifstream infile("day05-input.txt");
    std::string line;
    std::getline(infile, line);
    std::istringstream iss(line);
    std::string b;
    std::vector<std::string> buttons = {};
    while(std::getline(iss, b, ' ')) {
        buttons.push_back(b);
    }

    std::chrono::steady_clock::time_point begin = std::chrono::steady_clock::now();

    std::unordered_map< std::string, std::vector<std::string> > buttons_graph = {};
    // it's a clique alright
    for(std::string& b : buttons) {
        buttons_graph[b] = buttons;
    }

    uint64_t counter = 0;
    const int LIMIT = 10000;
    std::vector<bool> all_possible_numbers(LIMIT, false);

    for(std::string& b : buttons) {
        // numbers generated starting from each button
        std::vector<bool> possible_numbers(LIMIT, false);
        BFS(b, buttons, possible_numbers);
        or_vecs(all_possible_numbers, possible_numbers);
    }

    for(int i=1; i<LIMIT; ++i) {
        if(all_possible_numbers[i]) {
            counter += i;
        }
    }
    std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();
    
    std::cout << "time:"<< std::chrono::duration_cast<std::chrono::microseconds>(end - begin).count() << "[us]\n";

    std::cout << "sum:"<<counter << '\n';

    return 0;
}