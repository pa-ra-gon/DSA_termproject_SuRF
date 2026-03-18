#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
#include <random>
#include "bloom_filter.hpp"
#include "surf_core.hpp"

using namespace std;
vector<string> generate_data(int count, string prefix)
{
    vector<string> data;
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dis(1000000, 9999999);

    for (int i = 0; i < count; ++i)
    {
        data.push_back(prefix + to_string(dis(gen)));
    }
    return data;
}

int main()
{
    int NUM_KEYS = 100000;
    int NUM_QUERIES = 20000;

    cout << "1. Generating Dataset (" << NUM_KEYS << " keys)..." << endl;
    vector<string> exist_keys = generate_data(NUM_KEYS, "user_account_");

    vector<string> non_exist_keys = generate_data(NUM_QUERIES, "guest_account_");

    cout << "2. Building Filters..." << endl;
    BloomFilter bf(NUM_KEYS, 10);
    SuRF surf_base(false);
    SuRF surf_real(true);

    for (const string &k : exist_keys)
        bf.add(k);
    surf_base.build(exist_keys);
    surf_real.build(exist_keys);

    cout << "3. Running Benchmark Queries..." << endl;

    double fpr_bf[3] = {0}, fpr_base[3] = {0}, fpr_real[3] = {0};

    int fp_bf = 0, fp_base = 0, fp_real = 0;
    for (const string &q : non_exist_keys)
    {
        if (bf.point_query(q))
            fp_bf++;
        if (surf_base.point_query(q))
            fp_base++;
        if (surf_real.point_query(q))
            fp_real++;
    }
    fpr_bf[0] = (double)fp_bf / NUM_QUERIES;
    fpr_base[0] = (double)fp_base / NUM_QUERIES;
    fpr_real[0] = (double)fp_real / NUM_QUERIES;

    fp_bf = 0;
    fp_base = 0;
    fp_real = 0;
    for (int i = 0; i < NUM_QUERIES; ++i)
    {
        string lower = non_exist_keys[i];
        string upper = lower + "a";
        if (bf.range_query(lower, upper))
            fp_bf++;
        if (surf_base.range_query(lower, upper))
            fp_base++;
        if (surf_real.range_query(lower, upper))
            fp_real++;
    }
    fpr_bf[1] = (double)fp_bf / NUM_QUERIES;
    fpr_base[1] = (double)fp_base / NUM_QUERIES;
    fpr_real[1] = (double)fp_real / NUM_QUERIES;

    fp_bf = 0;
    fp_base = 0;
    fp_real = 0;
    for (int i = 0; i < NUM_QUERIES; ++i)
    {
        string lower = non_exist_keys[i];
        string upper = lower + "zzzz";
        if (bf.range_query(lower, upper))
            fp_bf++;
        if (surf_base.range_query(lower, upper))
            fp_base++;
        if (surf_real.range_query(lower, upper))
            fp_real++;
    }
    fpr_bf[2] = (double)fp_bf / NUM_QUERIES;
    fpr_base[2] = (double)fp_base / NUM_QUERIES;
    fpr_real[2] = (double)fp_real / NUM_QUERIES;

    cout << "4. Exporting to benchmark_results.csv..." << endl;
    ofstream out("benchmark_results.csv");
    out << "Algorithm,Point,RangeSmall,RangeLarge\n";
    out << "BloomFilter," << fpr_bf[0] << "," << fpr_bf[1] << "," << fpr_bf[2] << "\n";
    out << "SuRF-base," << fpr_base[0] << "," << fpr_base[1] << "," << fpr_base[2] << "\n";
    out << "SuRF-real," << fpr_real[0] << "," << fpr_real[1] << "," << fpr_real[2] << "\n";
    out.close();

    cout << "Done! Now run the Python script to plot." << endl;
    return 0;
}