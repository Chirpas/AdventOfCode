#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <iostream>
#include <sstream>
#include <string>
#include <stdexcept>
#include <format>
#include <cstdint>

#define BUFFER_SIZE 1024

const char tree = '#';
typedef struct {
    uint64_t x;
    uint64_t y;
    std::vector<uint64_t> trees;
} Forrest;

typedef struct {
    uint64_t x;
    uint64_t y;
} Coord;

uint64_t PackCoord(Coord coord){
    return (coord.y << 32) | coord.x;
}

Coord UnpackCoord(uint64_t hash){
    Coord coord {
        .x = hash & 0xFFFFFFFF,
        .y = hash >> 32
    };

    return coord;
}

const Forrest LoadInput(const std::string& filepath){
    std::cout << "Input File: " << filepath << std::endl;

    Forrest forrest = {
        .x = 0,
        .y = 0,
        .trees = {}
    };

    std::ifstream file_input(filepath);
    if(!file_input.is_open()){
        std::cerr << "Failed to open input file!" << std::endl;
        throw std::invalid_argument("filepath is invalid");
    }

    //read input file and make sure that map is indeed a nxm map
    for(std::string buffer; std::getline(file_input, buffer);){
        if(forrest.y == 0){
            forrest.x = buffer.size();
        }
        
        std::vector<uint64_t> trees = {};
        for(uint64_t x = 0; x < buffer.size(); x++){
            if(buffer[x] != '#'){continue;}
            trees.insert(trees.end(), PackCoord({.x = x, .y = forrest.y}));
        }

        forrest.trees.insert(forrest.trees.end(), trees.begin(), trees.end());
        
        forrest.y++;
        if(buffer.size() != forrest.x){
            throw std::invalid_argument(std::format("Invalid input. Line {}. Expects size of {} but got {}", forrest.x, forrest.y, buffer.size()));
        }
    }
    std::cout << std::format("Loaded forrest {{x:{}, y:{}}}", forrest.x, forrest.y) << std::endl;
    return forrest;
}

void DisplayForrest(Forrest& forrest){
    if(forrest.x == 0 || forrest.y == 0){
        std::cout << "There are no tiles in the forrest! {x:" << forrest.x << ", y:" << forrest.y << "}\n";
        return;
    }

    std::cout << "==== FORREST ====\n";
    for (uint64_t y = 0; y < forrest.y; ++y) {
        for (uint64_t x = 0; x < forrest.x; ++x) {
            uint64_t key = PackCoord({.x = x, .y = y});
            bool is_tree = std::binary_search(forrest.trees.begin(), forrest.trees.end(), key);
            std::cout << (is_tree ? '#' : '.');
        }
        std::cout << '\n';
    }
    std::cout << std::endl;
}

size_t CountForrestSquares(Forrest& forrest){
    size_t count = 0;
    for(const auto& t : forrest.trees){
        Coord c = UnpackCoord(t);
        
        //check for trees on the same row
        for(size_t _x = c.x + 1; _x < forrest.x; _x++){
            //if cant find tree on same row, then definitely not a square. continue on.
            if(!std::binary_search(forrest.trees.begin(), forrest.trees.end(), PackCoord({.x = _x, .y = c.y}))){continue;};
            
            //distance between trees on the edge of the square
            size_t d = _x - c.x;

            //otherwise, check to see if bottom corners exist
            if(!std::binary_search(forrest.trees.begin(), forrest.trees.end(), PackCoord({.x = c.x, .y = c.y + d}))){continue;};
            if(!std::binary_search(forrest.trees.begin(), forrest.trees.end(), PackCoord({.x = _x, .y = c.y + d}))){continue;};

            //square found, increment counter!
            count++;
        }
    }
    return count;
}

size_t CountForrestSquaresGeneral(Forrest& forrest){
    size_t count = 0;
    for(const auto& t1 : forrest.trees){
        for(const auto& t2 : forrest.trees){
            if(t1 == t2){continue;}

            //find the vector components between the two trees
            Coord c1 = UnpackCoord(t1);
            Coord c2 = UnpackCoord(t2);
            int64_t c1_x = static_cast<int64_t>(c1.x);
            int64_t c1_y = static_cast<int64_t>(c1.y);
            int64_t c2_x = static_cast<int64_t>(c2.x);
            int64_t c2_y = static_cast<int64_t>(c2.y);

            int64_t dx = c2_x - c1_x;
            int64_t dy = c2_y - c1_y;

            //rotate the vector components by 90 degrees
            int64_t c3_x = c1_x - dy;
            int64_t c3_y = c1_y + dx;
            int64_t c4_x = c2_x - dy;
            int64_t c4_y = c2_y + dx;

            //bounds checks for both projected corners
            if((c3_x < 0) || (c3_y < 0)){continue;}
            if((c4_x < 0) || (c4_y < 0)){continue;}
            
            //check if coordinates exist
            if(!std::binary_search(forrest.trees.begin(), forrest.trees.end(), PackCoord(
                {
                    .x = static_cast<uint64_t>(c3_x),
                    .y = static_cast<uint64_t>(c3_y)
                }
            ))){continue;};
            if(!std::binary_search(forrest.trees.begin(), forrest.trees.end(), PackCoord(
                {
                    .x = static_cast<uint64_t>(c4_x),
                    .y = static_cast<uint64_t>(c4_y)
                }
            ))){continue;};

            //if both checks pass, we've found a square!
            count++;
        }
    }

    //due to rotation, if a point makes a square, each of its corners will also count towards the total. so count must be divided by 4.
    return count / 4;
}

int main(int argc, char** argv){
    if(argc != 2){
        std::cerr << "This program expects a input file containing instructions!" << std::endl;
        return 1;
    }

    Forrest forrest = LoadInput(argv[1]);
    DisplayForrest(forrest);

    std::cout << "Problem 1: " << std::endl;
    std::cout << "Count: " << CountForrestSquares(forrest) << "\n\n";
    std::cout << "Problem 2: " << std::endl;
    std::cout << "Count: " << CountForrestSquaresGeneral(forrest) << "\n\n";
}