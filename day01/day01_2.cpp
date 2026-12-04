#include <iostream>
#include <fstream>
#include <string>
#include <chrono>

int main() {
    std::ifstream infile("day01-input.txt");
    std::string line;
    int ids[1000] = { 0 };
    while(std::getline(infile, line)) {
        ++(ids[ std::stoi(line) ]);
    }

    std::chrono::steady_clock::time_point begin = std::chrono::steady_clock::now();
    int first_counter  = INT32_MAX;  int first_id;
    int second_counter = INT32_MAX;  int second_id;
    int third_counter  = INT32_MAX;  int third_id;

    for(int i=0; i<1000; ++i) {
        if(ids[i] == 0) { continue; }
        if(ids[i] < first_counter) {
            third_counter = second_counter; third_id = second_id;
            second_counter = first_counter; second_id = first_id;
            first_counter = ids[i]; first_id = i;
        } else if(ids[i] < second_counter) {
            third_counter = second_counter; third_id = second_id;
            second_counter = ids[i]; second_id = i;
        } else if(ids[i] < third_counter) {
            third_counter = ids[i]; third_id = i;
        }
    }

    std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();
    
    std::cout << "time:"<< std::chrono::duration_cast<std::chrono::microseconds>(end - begin).count() << "[us]\n";

    std::cout << "first_id: " << first_id << " ("<<first_counter<<")\n";
    std::cout << "second_id: " << second_id << " ("<<second_counter<<")\n";
    std::cout << "third_id: " << third_id << " ("<<third_counter<<")\n";
    std::cout << "Multiplying: " << first_id * second_id * third_id << '\n';

    return 0;
}