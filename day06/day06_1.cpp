#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <chrono>
#include <unordered_set>
#include <queue>

void distance_BFS(int src, bool** grid, const int max, int64_t** distances) {
    bool* visited = (bool*)malloc(max * sizeof(bool));
    for(int i=0; i<max; ++i) { visited[i] = false; }

    // v, distance
    std::queue<std::pair<int, int64_t>> q;
    visited[src] = true;
    distances[src][src] = 0;
    q.push({ src, 0 });    

    while(!q.empty()) {
        std::pair<int, int64_t> curr_v = q.front();
        q.pop();

        int v = curr_v.first;
        for(int n=0; n<max; ++n) {    
            if(grid[v][n] && !visited[n]) { // neighbors
                visited[n] = true;
                int64_t distance = curr_v.second + 1;
                distances[src][n] = distance;
                distances[n][src] = distance;
                q.push({ n, distance });
            }
        }
    }

    free(visited);
}

int main() {
    std::ifstream infile("day06-input.txt");
    std::string line;
    const int MAX = 2048;
    bool** grid = new bool*[MAX];
    int64_t** distances = new int64_t*[MAX];
    for(int i=0; i<MAX; ++i) {
        grid[i] = new bool[MAX];
        distances[i] = new int64_t[MAX];
        for(int j=0; j<MAX; ++j) {
            grid[i][j] = false;
            distances[i][j] = -1;
        }
    }
    std::unordered_set<int> nodes;
    while(std::getline(infile, line)) {
        int index;
        int i;
        for(i=0; i<line.size(); ++i) {
            if(line[i] == '-') {
                index = std::stoi( line.substr(0, i+1) );
                break;
            }
        }
        nodes.insert(index);
        ++i;
        std::string temp = "";
        for(; i<line.size(); ++i) {
            if(line[i] == ',') {
                int int_temp = std::stoi(temp);
                grid[index][int_temp] = true;
                grid[int_temp][index] = true;
                nodes.insert(int_temp);
                temp = "";
            } else {
                temp += line[i];
            }
        }
        // leftover
        int int_temp = std::stoi(temp);
        grid[index][int_temp] = true;
        grid[int_temp][index] = true;
        nodes.insert(int_temp);
    }    

    std::chrono::steady_clock::time_point begin = std::chrono::steady_clock::now();
    // std::cout << "adjacency matrix:\n";
    // for(int i=0; i<MAX; ++i) {
    //     std::cout << i << ": ";
    //     for(int j=0; j<MAX-1; ++j) {
    //         std::cout << grid[i][j] << ',';
    //     }std::cout << grid[i][MAX-1] << '\n';
    // }

    int64_t curr_min = INT64_MAX;
    int center_node = 0;
    for(const int& n : nodes) {
        distance_BFS(n, grid, MAX, distances);
        int64_t sum = 0;
        for(int i=0; i<MAX; ++i) {
            if(distances[n][i] > 0) {
                sum += distances[n][i];
            }
        }
        std::cout << "node:"<<n << " sum:"<<sum << '\n';
        if(sum < curr_min) {
            curr_min = sum;
            center_node = n;
        }
    }

    // std::cout << "distance matrix:\n";
    // for(int i=0; i<MAX; ++i) {
    //     std::cout << i << ": ";
    //     for(int j=0; j<MAX-1; ++j) {
    //         std::cout << distances[i][j] << ',';
    //     }std::cout << distances[i][MAX-1] << '\n';
    // }

    std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();
    for(int i=0; i<MAX; ++i) { delete[] grid[i]; }
    delete[] grid;
    
    std::cout << "time:"<< std::chrono::duration_cast<std::chrono::microseconds>(end - begin).count() << "[us]\n";

    std::cout << "ID:"<<center_node << '\n';

    return 0;
}