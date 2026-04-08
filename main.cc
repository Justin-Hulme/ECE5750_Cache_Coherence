#include <iostream>
#include <cstdlib>
#include <fstream>
#include <string>
#include <map>
#include <vector>
#include <cstdint>

enum AddressState{
    MODIFIED,
    EXCLUSIVE,
    SHARED,
    INVALID
};

struct AddressEntry
{
    int cache_num;
    int set_num;
    AddressState state;
};

int main (int argc, char* argv[]){
    if (argc != 5){
        std::cout << "invalid arguments. Follow the format <cache size> <associativity> <block_size> <cache_dump_file>" << std::endl;
        return 1;
    }

    // int _cache_size = atoi(argv[1]);
    // int _associativity = atoi(argv[2]);
    // int _block_size = atoi(argv[3]);
    const char* cache_dump_file = argv[4];

    std::ifstream infile(cache_dump_file);
    if (!infile) {
        std::cerr << "Failed to open file: " << cache_dump_file << std::endl;
        return 1;
    }

    std::string line;
    int cache_number = -1;

    std::map<uint64_t, std::vector<AddressEntry>> address_map;

    while (std::getline(infile, line)) {
        int temp_cache_number;
        int num_ret = std::sscanf(line.c_str(), "====================== SHOWING CACHE %d", &temp_cache_number);

        if (num_ret == 1){
            cache_number = temp_cache_number;
            continue;
        }
        
        int set_number;
        uint64_t addrs[8];
        int state_nums[8];

        num_ret = std::sscanf(line.c_str(), "set %d: %lx %d %lx %d %lx %d %lx %d %lx %d %lx %d %lx %d %lx %d ", 
            &set_number,
            &addrs[0], &state_nums[0],
            &addrs[1], &state_nums[1],
            &addrs[2], &state_nums[2],
            &addrs[3], &state_nums[3],
            &addrs[4], &state_nums[4],
            &addrs[5], &state_nums[5],
            &addrs[6], &state_nums[6],
            &addrs[7], &state_nums[7]
        );

        if (num_ret != 17){
            std::cout << "Something went wrong when parsing the file" << std::endl;
            continue;
        }

        for (int i = 0; i < 8; i++){
            AddressEntry entry;
            entry.cache_num = cache_number;
            entry.set_num = set_number;
            entry.state = static_cast<AddressState>(state_nums[i]);

            address_map[addrs[i]].push_back(entry);
        }
    }

    infile.close();

    for (const auto& [key, vec] : address_map) {
        std::cout << key << '\n';

        for (const auto& entry : vec) {
            std::cout << '\t'
                    << entry.cache_num << " "
                    << entry.set_num   << " "
                    << entry.state     << '\n';
        }
    }
    
    return 0;
}