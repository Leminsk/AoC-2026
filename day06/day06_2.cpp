#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <chrono>
#include <unordered_set>
#include <queue>

int distance_BFS(int src, int dest, bool** grid, const int max) {
    bool* visited = (bool*)malloc(max * sizeof(bool));
    for(int i=0; i<max; ++i) { visited[i] = false; }

    // v, distance
    std::queue<std::pair<int, int>> q;
    visited[src] = true;
    q.push({ src, 0 });    

    int distance = -1;
    while(!q.empty()) {
        std::pair<int, int> curr_v = q.front();
        q.pop();
        int v = curr_v.first;
        if(v == dest) {
            distance = curr_v.second + 1;
            break;
        }
        for(int n=0; n<max; ++n) {    
            if(grid[v][n] && !visited[n]) { // neighbors
                visited[n] = true;
                int64_t distance = curr_v.second + 1;
                q.push({ n, distance });
            }
        }
    }

    free(visited);
    return distance;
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

    std::unordered_set<int> corners;
    for(const int& n : nodes) {
        int neighbors = 0;
        for(int i=1; i<MAX; ++i) {
            neighbors += grid[n][i];
        }
        if(neighbors == 2) { // corner
            corners.insert(n);
        }
        if(corners.size() == 4) {
            break;
        }
    }

    const int node_1[2] = { 47, 30 };
    const int node_2[2] = { 29, 59 };
    const int node_3[2] = { 56, 35 };
    // fixed from puzzle, so node 1 MUST be the one closest to the corner closest to the origin
    // from closest to farthest: 1, 2, 3
    const int origin_manhattan_1 = 77;
    const int origin_manhattan_2 = 88;
    const int origin_manhattan_3 = 91;
    /* 
    a BFS from those three nodes to a corner which yields distances in the following orders will mean:
    1, 2, 3 : bottom-left corner (origin)
    2, 1, 3 : top-left corner
    3, 1, 2 : bottom-right corner
    3, 2, 1 : top-right corner

    light 2026 from the origin corner will have a manhattan distance of 
    d1 = x1 + y1
    light 2026 from the top-left corner will have a manhattan distance of
    d2 = x2 + y2, but x2 must be equal to x1, therefore d2 = x1 + y2
    light 2026 form the bottom-right corner will have a manhattan distance of
    d3 = x3 + y3, but y3 must be equal to y1, therefore d3 = x3 + y1

    d1 = x1 + y1
    d2 = x1 + y2
    d3 = x3 + y1

    but we can also find the distance between bottom-left corner and top-left corner easily
    and that distance must be the HEIGHT of the grid, which in turn
    HEIGHT = y1 + y2
    same thing for the distance between bottom-left corner and bottom-right corner 
    which must be the WIDTH of the grid, and also
    WIDTH = x1 + x3

    so

    d1 + d2 = x1 + x1 + y1 + y2
    d1 + d2 = 2*x1 + HEIGHT

    and

    d1 + d3 = x1 + x3 + y1 + y1
    d1 + d3 = WIDTH + 2*y1

    to find (x1,y1) of light 2026 (or any light) we have to find:
    d1, d2, d3, HEIGHT, WIDTH
    then
    x1 = ((d1 + d2) - HEIGHT)/2
    y1 = ((d1 + d3) - WIDTH)/2

    then if we already know the {x,y} of a given light (1, 2 and 3), 
    if we run the calculations on that light, we will get the relative 
    coordinates in the grid {gx,gy}
    since the grid has been transformed uniformly (no deformation), we 
    can safely subtract the coordinates of the original {x,y} by {gx,gy}
    which gives us a translation vector {x-gx, y-gy} which when added to any
    relative grid coordinate, will yield the proper cordinates.
    
    That is, given any other light with relative grid position of {p,q},
    its coordinates are {p + (x-gx), q + (y-gy)}
    */

    int bottom_left, top_left, bottom_right; // don't need top_right corner

    int d1, d2, d3;
    for(const int& corner : corners) {
        d1 = distance_BFS(corner, 1, grid, MAX);
        d2 = distance_BFS(corner, 2, grid, MAX);
        d3 = distance_BFS(corner, 3, grid, MAX);

        bool is_bottom_left = (d1 <= d2) && (d2 <= d3);
        bool is_top_left = (d2 <= d1) && (d1 <= d3);
        bool is_bottom_right = (d3 <= d1) && (d1 <= d2);

        if(is_bottom_left) {
            bottom_left = corner;
        } else if(is_top_left) {
            top_left = corner;
        } else if(is_bottom_right) {
            bottom_right = corner;
        }
    }

    const int HEIGHT = distance_BFS(bottom_left, top_left, grid, MAX);
    const int WIDTH = distance_BFS(bottom_left, bottom_right, grid, MAX);

    // using ref light 1
    d1 = distance_BFS(bottom_left, 1, grid, MAX);
    d2 = distance_BFS(top_left, 1, grid, MAX);
    d3 = distance_BFS(bottom_right, 1, grid, MAX);
    int gx = ( ((d1+d2) - HEIGHT) / 2 );
    int gy = ( ((d1+d3) - WIDTH) / 2 );
    int tx = node_1[0] - gx;
    int ty = node_1[1] - gy;

    const int TARGET = 2026;
    d1 = distance_BFS(bottom_left, TARGET, grid, MAX);
    d2 = distance_BFS(top_left, TARGET, grid, MAX);
    d3 = distance_BFS(bottom_right, TARGET, grid, MAX);
    gx = ( ((d1+d2) - HEIGHT) / 2 );
    gy = ( ((d1+d3) - WIDTH) / 2 );
    int x1 = gx + tx;
    int y1 = gy + ty;

    std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();
    for(int i=0; i<MAX; ++i) { 
        delete[] grid[i]; 
        delete[] distances[i];
    }
    delete[] grid;
    delete[] distances;
    
    std::cout << "time:"<< std::chrono::duration_cast<std::chrono::microseconds>(end - begin).count() << "[us]\n";

    std::cout << x1 << ',' << y1 << '\n';

    return 0;
}