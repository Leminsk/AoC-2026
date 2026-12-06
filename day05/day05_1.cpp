#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <chrono>
#include <sstream>
#include <unordered_map>
#include <algorithm>

bool is_in_vec(std::vector<uint64_t> v, uint64_t i) {
    return std::find(v.begin(), v.end(), i) != v.end();
}

void DFS(
    const std::string& src, int path_size_limit, 
    const std::unordered_map< std::string, std::vector<std::string> >& graph, 
    std::vector<std::string>& path,
    std::vector<std::vector<std::string>>& allPaths
) {
    // Add the current vertex to the path
    path.push_back(src);
    // Store the path when path is long enough (previously when reached dest)
    if (path.size() == path_size_limit){
        allPaths.push_back(path);
    } else{
        for (auto& adj_node : graph.at(src)){
            DFS(adj_node, path_size_limit, graph, path, allPaths);
        }
    }
    // remove the current vertex from the path
    path.pop_back();
}

std::vector<std::vector<std::string>> findPaths( 
    const std::unordered_map< std::string, std::vector<std::string> >& graph, 
    const std::string& src, int limit
) {
    std::vector<std::vector<std::string>> allPaths = {};
    std::vector<std::string> path = {};
    DFS(src, limit, graph, path, allPaths);
    return allPaths;
}

int parse_button(int num, std::string b) {
    switch(b[1]) {
        case '*': return num * (b[2] - '0');
        case '/': {
            if(num > 0) { return num / (b[2] - '0'); }
            return 0;
        }
        case 'o': {
            if(num <= 7) { return num; }
            std::ostringstream str;
            str << std::oct << num;
            return std::stoi(str.str());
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
            }
            return std::stoi(str_num);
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
        std::vector<std::string> neighbors = buttons;
        neighbors.push_back(b);
        buttons_graph[b] = neighbors;
    }

    uint64_t counter = 0;
    const int path_size_limit = 3;

    std::vector<uint64_t> all_numbers = {};

    for(std::string& b : buttons) {
        // paths starting from each button
        std::vector< std::vector<std::string> > paths = findPaths(buttons_graph, b, path_size_limit);
        
        for(std::vector<std::string>& p : paths) {
            // for each path
            int trip_number = 0;
            for(std::string& n : p) {
                trip_number = parse_button(trip_number, n);
            }
            if(!is_in_vec(all_numbers, trip_number)) {
                all_numbers.push_back(trip_number);
                counter += trip_number;
            }
        }
    }
    

    std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();
    
    std::cout << "time:"<< std::chrono::duration_cast<std::chrono::microseconds>(end - begin).count() << "[us]\n";

    std::cout << "sum:"<<counter << '\n';

    return 0;
}