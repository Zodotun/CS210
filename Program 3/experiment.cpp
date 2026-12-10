// experiment.cpp -- measurements for Part C.
//
// Name: Gregory Leong
// SDSU ID: 133207552
//
// Build:  make experiment
// Run:    ./experiment <your SDSU ID>
//
// The program writes four CSV files in the current directory. The headers
// are fixed so the instructor or ISA can re-run your program and compare
// results; do not change them. Fill in each TODO block.

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <numeric>
#include <random>
#include <string>
#include <unordered_set>
#include <vector>

#include "HashMap.h"
#include "TreeMap.h"

// ---- Provided helpers: do not modify ----

// These helpers use only the raw output of std::mt19937_64, which the C++
// standard fixes exactly, so results are identical on every compiler and OS.
// (std::uniform_int_distribution and std::shuffle are NOT portable this way.)

// n distinct random lowercase keys of length 8-12, reproducible from seed.
static std::vector<std::string> makeKeys(std::uint64_t seed, std::size_t n) {
    std::mt19937_64 rng(seed);
    std::unordered_set<std::string> seen;
    std::vector<std::string> keys;
    keys.reserve(n);
    while (keys.size() < n) {
        std::string s(static_cast<std::size_t>(8 + rng() % 5), 'a');
        for (char& c : s) c = static_cast<char>('a' + rng() % 26);
        if (seen.insert(s).second) keys.push_back(s);
    }
    return keys;
}

// The integers 0..n-1 in a random order, reproducible from seed (Fisher-Yates).
[[maybe_unused]] static std::vector<int> shuffledInts(std::uint64_t seed, int n) {
    std::vector<int> v(static_cast<std::size_t>(n));
    std::iota(v.begin(), v.end(), 0);
    std::mt19937_64 rng(seed);
    for (std::size_t i = v.size(); i > 1; --i)
        std::swap(v[i - 1], v[rng() % i]);
    return v;
}

// A deliberately weak hash: the sum of the character codes.
[[maybe_unused]] static std::size_t weakHash(const std::string& s) {
    std::size_t h = 0;
    for (unsigned char c : s) h += c;
    return h;
}

// Seconds elapsed while running f().
template <class F>
static double timeIt(F f) {
    auto start = std::chrono::steady_clock::now();
    f();
    auto stop = std::chrono::steady_clock::now();
    return std::chrono::duration<double>(stop - start).count();
}

// ---- Experiments ----

void hm_insertion_e4(HashMap<int>& thing1, size_t N) {
    for (int j = 0; j < N; ++j) {
        thing1.put(std::to_string(j), j);
    }
}

void hm_get_e4(HashMap<int>& thing1, size_t N) {
    for (int j = 0; j < N; ++j) {
        thing1.get(std::to_string(j));
    }
}

void tm_insertion_e4(TreeMap<std::string, int>& thing2, size_t N) {
    for (int j = 0; j < N; ++j) {
        thing2.put(std::to_string(j), j);
    }
}

void tm_get_e4(TreeMap<std::string, int>& thing2, size_t N) {
    for (int j = 0; j < N; ++j) {
        thing2.get(std::to_string(j));
    }
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "usage: " << argv[0] << " <SDSU ID>\n";
        return 1;
    }
    const std::uint64_t seed = std::strtoull(argv[1], nullptr, 10);
    const std::size_t N = 200000;
    const std::vector<std::string> keys = makeKeys(seed, N);

    // E1: HashMap growth. Insert all N keys into one HashMap<int>, starting
    // from the default constructor. After every 1000th insert, write one row.
    {
        HashMap<int> experiment;
        std::ofstream out("hash_growth.csv");
        out << "n,bucket_count,load_factor,longest_chain\n";
        // TODO
        for (int i = 0; i < N; ++i) {
            // const std::size_t n = experiment.longestChain();
            experiment.put(std::to_string(i), seed);
            size_t n = i + 1;
            if (i % 1000 == 0) {
                out << n << "," << experiment.bucketCount() << "," << experiment.loadFactor() << "," << experiment.longestChain() << "\n";
            }
        }
    }

    std::cout << "done with writing hash_growth.csv" << std::endl;

    // E2: Hash quality. For both weakHash and HashMap<int>::hashString,
    // place all N keys into 65536 buckets (index = hash % 65536) WITHOUT
    // using the HashMap class, then count how many buckets have each chain
    // length. Write one row per (hash, chain_length) pair that occurs.
    {
        std::ofstream out("hash_quality.csv");
        out << "hash,chain_length,bucket_count\n";   // hash is "weak" or "mine"
        // TODO


        std::vector<size_t> keys_counts(65536, 0);

        // WeakHash Section

        std::vector<size_t> bucket_counts(65536, 0);
        std::vector<size_t> chain(N, 0);
        bucket_counts.reserve(65536);
        for (int i = 0; i < N; ++i) {
            // 1. Putting N keys into 65536
            size_t t = weakHash(std::to_string(i)) % 65536;
            // 2. Counts how many hits made against the index
            ++bucket_counts[t];
        }
        // 3. Go through all the list
        // Worst case is const N
        for (int i = 0; i < 65536; ++i) {
            // Reason: They access the number of keys assigned to each bucket
            ++chain[bucket_counts[i]];
        }
        for (int i = 0; i < chain.size(); ++i) {
            if (chain[i] > 0) {
                out << "weak," << chain[i] << "," << bucket_counts[i] << "\n";
            }
        }

        std::cout << "halfway done with writing hash_quality.csv" << std::endl;

        // HashMap Section

        std::vector<size_t> bucket_counts2(65536, 0);
        std::vector<size_t> chain2(N, 0);



        for (int i = 0; i < N; ++i) {
            // 1. Putting N keys into 65536
            int t = HashMap<int>::hashString(std::to_string(i)) % 65536;
            // 2. Counts how many hits made against the index
            ++bucket_counts2[t];
        }
        for (int i = 0; i < 65536; ++i) {
            ++chain2[bucket_counts2[i]];
        }
        for (int i = 0; i < chain2.size(); ++i) {
            if (chain2[i] > 0) {
                out << "mine," << chain2[i] << "," << bucket_counts2[i] << "\n";
            }
        }

    }
    std::cout << "done with writing hash_quality.csv" << std::endl;

    // E3: Tree height. For n = 2^10, 2^11, ..., 2^17, build a TreeMap<int,int>
    // from keys 0..n-1 inserted (a) in ascending order and (b) in the order
    // given by shuffledInts(seed, n).
    {
        std::ofstream out("tree_height.csv");
        out << "n,order,height,log2_n,bound_2log2_n_plus_1\n";  // order is "sorted" or "random"

        // Ordered
        for (int i = 0; i < 8; i++) {
            TreeMap<int, int> tree;
            size_t sizeLimit = std::pow(2, 10 + i);
            for (size_t j = 0; j < sizeLimit; j++) {
                tree.put(j, j);
            }
            out << sizeLimit << "," << "sorted," << tree.height() << "," << std::log2(sizeLimit) << "," << 2 * std::log2(sizeLimit + 1)  << "\n";
        }

        std::cout << "done with 1/2 of tree_height.csv" << std::endl;


        for (int i = 0; i < 8; i++) {
            size_t sizeLimit = std::pow(2, 10 + i);
            TreeMap<int, int> tree;
            for (int j : shuffledInts(seed, sizeLimit)) {
                tree.put(j, j);
            }
            out << sizeLimit << "," << "random," << tree.height() << "," << std::log2(tree.height()) << "," << std::log2(tree.height()) + 1 << "\n";
        }
    }

    std::cout << "done with writing tree_height.csv" << std::endl;
    // E4: Timing. Using the N string keys, time (a) putting every key and
    // (b) getting every key, for HashMap<int> and TreeMap<std::string,int>.
    // Repeat each measurement 3 times and report the median.
    {

        std::ofstream out("timing.csv");
        out << "structure,operation,n,median_seconds\n";  // structure is "hash" or "tree"; operation is "put" or "get"
        // TODO
        // HashMap

        std::vector<double> hm_put_times;
        std::vector<double> hm_get_times;

        // HM -> Put Section
        for (int i = 0; i < 3; ++i) {
            HashMap<int> thing1;
            double put_time = timeIt([&]() {
                hm_insertion_e4(thing1, N);
            });
            hm_put_times.push_back(put_time);
            double get_time = timeIt([&]() {
                    hm_get_e4(thing1, N);
            });
            hm_get_times.push_back(get_time);
        }
        std::sort(hm_put_times.begin(), hm_put_times.end());
        out << "hash,put," << 200000 << "," << hm_put_times[1] <<"\n";
        std::sort(hm_get_times.begin(), hm_get_times.end());
        out << "hash,get," << 200000 << "," << hm_get_times[1] <<"\n";

        std::cout << "halfway done with writing hash_quality.csv" << std::endl;

        std::vector<double> tm_put_times;
        std::vector<double> tm_get_times;
        // TM -> Put Time
        for (int i = 0; i < 3; ++i) {
            TreeMap<std::string, int> thing2;
            double put_time = timeIt([&]() {
               tm_insertion_e4(thing2, N);
            });
            tm_put_times.push_back(put_time);
            double get_time = timeIt([&]() {
                            tm_get_e4(thing2, N);
            });
            tm_get_times.push_back(get_time);
        }

        std::sort(tm_put_times.begin(), tm_put_times.end());
        out << "tree,put," << 200000 << "," << tm_put_times[1] <<"\n";
        std::sort(tm_get_times.begin(), tm_get_times.end());
        out << "tree,get," << 200000 << "," << tm_get_times[1] <<"\n";
    }

    std::cout << "Wrote hash_growth.csv, hash_quality.csv, tree_height.csv, timing.csv\n";
    return 0;
}
