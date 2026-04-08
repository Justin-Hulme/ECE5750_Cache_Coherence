#include <iostream>
#include <cstdlib>
#include <fstream>
#include <string>

int main (int argc, char* argv[]){
    if (argc != 5){
        std::cout << "invalid arguments. Follow the format <cache size> <associativity> <block_size> <cache_dump_file>" << std::endl;
        return 1;
    }

    int cache_size = atoi(argv[1]);
    int associativity = atoi(argv[2]);
    int block_size = atoi(argv[3]);
    const char* cache_dump_file = argv[4];

    std::ifstream infile(cache_dump_file);
    if (!infile) {
        std::cerr << "Failed to open file: " << cache_dump_file << std::endl;
        return 1;
    }

    std::string line;
    int cache_number;
    while (std::getline(infile, line)) {
        int temp_cache_number;
        int num_ret = std::sscanf(line.c_str(), "====================== SHOWING CACHE %d", &temp_cache_number);

        if (num_ret == 1){
            cache_number = temp_cache_number;
            std::cout << "====================== SHOWING CACHE " << cache_number << std::endl;
            continue;
        }
        
        int set_number;
        int addrs[8], states[8];
        num_ret = std::sscanf(line.c_str(), "set %d: %x %d %x %d %x %d %x %d %x %d %x %d %x %d %x %d ", 
            &set_number,
            &addrs[0], &states[0],
            &addrs[1], &states[1],
            &addrs[2], &states[2],
            &addrs[3], &states[3],
            &addrs[4], &states[4],
            &addrs[5], &states[5],
            &addrs[6], &states[6],
            &addrs[7], &states[7]
        );

        if (num_ret != 17){
            std::cout << "Something went wrong when parsing the file" << std::endl;
            continue;
        }

        std::cout << "set " << set_number << ": ";

        for (int i = 0; i < 8; i++){
            std::cout << std::hex << addrs[i] << std::dec << " " << states[i] << " ";
        }

        std::cout << std::endl;
    }

    infile.close();
    return 0;
}