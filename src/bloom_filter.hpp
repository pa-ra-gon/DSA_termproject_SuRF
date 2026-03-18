#pragma once
#include <vector>
#include <string>
#include <functional>

using namespace std;

class BloomFilter
{
private:
    vector<bool> bit_array;
    int num_hashes;
    int size;

public:
    BloomFilter(int n_keys, int bits_per_key = 10)
    {
        size = n_keys * bits_per_key;
        bit_array.resize(size, false);
        num_hashes = 7; 
    }

    void add(const string &key)
    {
        for (int i = 0; i < num_hashes; ++i)
        {
            hash<string> hasher;
            size_t seed = i * 2654435761U;
            size_t hash_val = seed ^ hasher(key);
            bit_array[hash_val % size] = true;
        }
    }
    bool point_query(const string &key)
    {
        for (int i = 0; i < num_hashes; ++i)
        {
            hash<string> hasher;
            size_t seed = i * 2654435761U;
            size_t hash_val = seed ^ hasher(key);
            if (!bit_array[hash_val % size])
                return false;
        }
        return true;
    }
    bool range_query(const string &lower, const string &upper)
    {
        return true;
    }
};