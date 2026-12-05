#include <iostream>
#include <fstream>
#include <unordered_map>
#include <map>
#include <iostream>
#include <sstream>
#include <string>
#include <algorithm>

size_t evaluateEndPosition(std::unordered_map<char, int> program, std::string waypoints){
    size_t position = 0;
    int current_waypoint = 0;
    for(const char wp : waypoints){
        int distance = program[wp] - current_waypoint;
        distance = distance > 0 ? distance : program.size() + distance;
        //std::cout << "c: " << current_waypoint << ", wp: " << wp << ", d: " << distance << ", p: " << position << "\n";
        position += distance;
        current_waypoint = program[wp];
    }
    return position;
}

int main(int argc, char** argv){
    if(argc != 2){
        std::cerr << "This program expects a input file containing instructions!" << std::endl;
        return 1;
    }

    std::cout << "Input File: " << argv[1] << std::endl;
    std::ifstream file_input(argv[1]);
    if(!file_input.is_open()){
        std::cerr << "Failed to open input file!" << std::endl;
        return 2;
    }

    std::ostringstream buffer;
    buffer << file_input.rdbuf();
    std::string input = buffer.str();

    std::cout << "Problem 1: " << std::endl;
    std::unordered_map<char, int> program = {
        {'r' , 0},
        {'o' , 1},
        {'y' , 2},
        {'g' , 3},
        {'b' , 4},
        {'v' , 5}
    };


    std::cout << "Distance: " << evaluateEndPosition(program, input) << std::endl;
    std::cout << "Problem 2: " << std::endl;

    /**
     * sort input buffer by distance
     * Note: you cant just sort all characters alphabetically. they have to be sorted on reverse distance
     * To do this, reverse the index order of the program
     */
    std::sort(input.begin(), input.end(), [&program](const char& a, const char& b){     
        return (6 - program[a])%6 < (6 - program[b])%6;
    });

    std::cout << input << std::endl;
    std::cout << "Distance: " << evaluateEndPosition(program, input) << std::endl;
}