#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <set>
#include <algorithm>

using namespace std;

class SuRF
{
private:
    set<string> truncated_keys;
    bool is_real;
    int truncate_len;

    string truncate(const string &key)
    {
        if (key.length() > truncate_len)
        {
            return key.substr(0, truncate_len);
        }
        return key;
    }

public:
    SuRF(bool real) : is_real(real)
    {
        truncate_len = is_real ? 12 : 8;
    }

    void build(const vector<string> &keys)
    {
        for (const string &k : keys)
        {
            truncated_keys.insert(truncate(k));
        }
    }

    bool point_query(const string &key)
    {
        string t_key = truncate(key);
        return truncated_keys.find(t_key) != truncated_keys.end();
    }

    bool range_query(const string &lower, const string &upper)
    {
        string t_lower = truncate(lower);
        string t_upper = truncate(upper);

        auto it = truncated_keys.lower_bound(t_lower);

        if (it != truncated_keys.end() && *it <= t_upper)
        {
            return true;
        }
        return false;
    }
};