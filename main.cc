#include <iostream>
#include <cstdlib>
#include <fstream>
#include <string>
#include <map>
#include <vector>
#include <cstdint>

enum AddressState{
    INVALID = 0,
    MODIFIED = 1,
    EXCLUSIVE = 2,
    SHARED = 3
};

struct AddressEntry
{
    int cache_num;
    int set_num;
    AddressState state;
};

const bool illegal_state_table[4][4] = 
{
    {0, 0, 0, 0},
    {0, 1, 1, 1},
    {0, 1, 1, 1},
    {0, 1, 1, 0}
};

enum InvalidState{
    MM,
    ME,
    MS,
    EE,
    ES,
    VA
};

const InvalidState illegal_state_table_types[4][4] = 
{
    {VA, VA, VA, VA},
    {VA, MM, ME, MS},
    {VA, ME, EE, ES},
    {VA, MS, ES, VA}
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
        int num_ret = std::sscanf(line.c_str(), "%*[^S]SHOWING CACHE %d", &temp_cache_number);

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
            std::cout << "Something went wrong when parsing the file: " << line.c_str() << std::endl;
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

    bool was_incoherent = false;

    for (const auto& [address, address_entries] : address_map) {
        if (address_entries.size() == 1){
            continue;
        }

        for (long unsigned int i = 0; i < address_entries.size(); i++){
            for (long unsigned int j = i + 1; j < address_entries.size(); j++){
                AddressEntry elm1 = address_entries.at(i);
                AddressEntry elm2 = address_entries.at(j);

                bool incoherent = illegal_state_table[elm1.state][elm2.state];

                int max_cache_num = std::max(elm1.cache_num, elm2.cache_num);
                int min_cache_num = std::min(elm1.cache_num, elm2.cache_num);

                if (incoherent){
                    #ifdef DEBUG
                    std::cout << min_cache_num << ", " << max_cache_num << ", " << address << ", ";
                    
                    switch (illegal_state_table_types[elm1.state][elm2.state])
                    {
                        case MM:
                            std::cout << "MM" << std::endl;
                            break;
                        case ME:
                            std::cout << "ME" << std::endl;
                            break;
                        case MS:
                            std::cout << "MS" << std::endl;
                            break;
                        case EE:
                            std::cout << "EE" << std::endl;
                            break;
                        case ES:
                            std::cout << "ES" << std::endl;
                            break;
                        case VA:
                            std::cout << "VA" << std::endl;
                            break;
                    }
                    
                    #else
                    std::cout << "Cache " << min_cache_num << " incoherent with Cache " << max_cache_num << " Violating Address: " << std::hex << address << std::dec << std::endl;
                    #endif
                    was_incoherent = true;
                }
            }
        }
    }

    if (!was_incoherent){
        std::cout << "protocol appears coherent" << std::endl;
    }
    
    return 0;
}