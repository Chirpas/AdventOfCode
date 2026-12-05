#include <iostream>
#include <fstream>
#include <unordered_map>
#include <vector>
#include <algorithm>
#include <string>
#include <cstdint>


int main(int argc, char** argv){
    if(argc != 2){
        std::cerr << "This program expects a input file containing a list of ids!" << std::endl;
        return 1;
    }
    std::cout << "Input File: " << argv[1] << std::endl;
    std::ifstream file_input(argv[1]);
    if(!file_input.is_open()){
        std::cerr << "Failed to open input file!" << std::endl;
        return 2;
    }

    //read input file
    std::unordered_map<uint64_t, int> _ids = {};
    std::string buffer;
    while(std::getline(file_input, buffer)){
        uint64_t id = std::stoull(buffer);
        
        //c++ map automatically sets to 0 if item doesnt exist when accessed.
        //_ids.find(id) == _ids.end() ? _ids[id] = 1 : _ids[id]++;
        _ids[id]++;
    }
    file_input.close();

    //sort map
    std::vector<std::pair<uint64_t, int>> ids(_ids.begin(), _ids.end());
    std::sort(ids.begin(), ids.end(), [](const std::pair<uint64_t, int>& a, const std::pair<uint64_t, int>& b){
        return a.second > b.second;
    });

    //multiply largest 3 ids
    auto it = ids.cbegin();
    uint64_t result = 1;
    std::cout << "Problem 1\n";
    std::cout << "IDs: ";
    for(int idx = 0; idx < 3; idx++){
        result *= it->first;
        std::cout << it->first << " (Count:" << it->second << ")";

        if(idx != 2){
            std::cout << ", ";
        }
        it++;
    }

    std::cout << "\nResult: " << result << std::endl;

    //Problem 2
    std::cout << "Problem 2\n";
    result = 1;
    it = ids.cend();
    std::cout << "IDs: ";
    for(int idx = 0; idx < 3; idx++){
        it--;
        result *= it->first;
        std::cout << it->first << " (Count:" << it->second << ")";

        if(idx != 2){
            std::cout << ", ";
        }
    }
    std::cout << "\nResult: " << result << std::endl;
}