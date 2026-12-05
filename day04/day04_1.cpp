#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <chrono>
#include <algorithm>

bool is_in_vec(std::vector<char> v, char c) {
    return std::find(v.begin(), v.end(), c) != v.end();
}

bool all_strings_match(std::vector<std::string>& strings) {
    for(int i=0; i<strings[0].size(); ++i) {
        char ref_color = '?';

        if(strings[0][i] != '?') { 
            ref_color = strings[0][i]; 
        } else {
            for(int j=1; j<strings.size(); ++j) {
                if(strings[j][i] != '?') {
                    ref_color = strings[j][i];
                    break;
                }
            }
        }
        if(ref_color == '?') { continue; }


        for(int j=1; j<strings.size(); ++j) {
            if(strings[j][i] == '?') { 
                continue; 
            } else if(strings[j][i] != ref_color) {
                return false;
            }
        }
    }
    return true;
}

std::string replicate_permutation(std::string p, int limit) {
    int p_size = p.size();
    if(p_size > limit) { return "WRONG"; }

    std::string result = "";
    while(result.size() < limit) {
        result += p;
    }
    if(result.size() > limit) {
        result.erase(limit);
    }
    return result;
}

int main() {
    std::ifstream infile("day04-input.txt");
    std::string program;
    std::string line;

    std::vector<std::string> barcodes = {};

    while(std::getline(infile, line)) {
        barcodes.push_back(line);
    }

    int counter = 0;

    std::chrono::steady_clock::time_point begin = std::chrono::steady_clock::now();

    for(std::string& barcode : barcodes) {
        std::vector<char> allowed_chars = {};
        int non_question_marks = 0;
        for(char& c : barcode) {
            if(c != '?') {
                ++non_question_marks;
                if( !is_in_vec(allowed_chars, c) ) {
                    allowed_chars.push_back(c);
                }
            }
        }

        if(non_question_marks == 0 || allowed_chars.size() == 1) {
            ++counter;
            continue;
        }
       
        // oh boy
        int match_size = 2;
        while(match_size <= barcode.size()) {
            std::vector<std::string> substrings = {};
            size_t limit = barcode.size() - match_size;
            int i;
            for(i=0; i<=limit; i+=match_size) {
                substrings.push_back(barcode.substr(i, match_size));
            }
            if(i + match_size > barcode.size()) {
                std::string temp = barcode.substr(i);
                while(temp.size() < match_size) { temp += '?'; }
                substrings.push_back(temp);
            }

            if(all_strings_match(substrings)) {
                counter += match_size;
                break;
            } else {
                ++match_size;
            }
        }
    }

    std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();
    
    std::cout << "time:"<< std::chrono::duration_cast<std::chrono::microseconds>(end - begin).count() << "[us]\n";

    std::cout << "Instructions:"<<counter << '\n';

    return 0;
}