#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_set>
#include <functional>
#include <utility>

struct Hash
{
    template<class T1, class T2>
    std::size_t operator()(const std::pair<T1, T2>& p) const
    {
        auto h1 = std::hash<T1>{}(p.first);
        auto h2 = std::hash<T2>{}(p.second);
        return h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2));
    }
};

template<typename T1, typename T2>
void print(const std::pair<T1, T2>& p, bool newline = false)
{
    std::cout << p.first << ',' << p.second;
    if (newline) std::cout << std::endl;
    else std::cout << ' ';
}

int solve(std::unordered_set<std::pair<int, int>, Hash>& trees)
{
    int sqs = 0;
    for (auto it = trees.begin(); it != trees.end(); ++it) {
        auto it2 = it;
        while (++it2 != trees.end()) {
            if (it->first != it2->first) continue;
            auto len = abs(it->second - it2->second);
            if (trees.find({it->first + len, it->second}) != trees.end() && 
                trees.find({it2->first + len, it2->second}) != trees.end()) {
                ++sqs;
            }
        }
    }
    return sqs;
}

int solve2(std::unordered_set<std::pair<int, int>, Hash>& trees)
{
    int sqs = 0;
    for (auto p = trees.begin(); p != trees.end(); ++p) {
        for (auto q = trees.begin(); q != trees.end(); ++q) {
            auto dr = (q->first - p->first);
            auto dc = (q->second - p->second);
            
            if (dr < 0 || dc <= 0) continue;

            std::pair<int, int> lp {p->first + dc, p->second - dr};
            std::pair<int, int> lq {q->first + dc, q->second - dr};
            if (trees.find(lp) != trees.end() && trees.find(lq) != trees.end()) {
                ++sqs;
            }
        }
    }
    return sqs;
}

int main(int argc, char* argv[])
{
    if (argc < 2) {
        std::cerr << "not enough args" << std::endl;
        return 1;
    }
    std::string filename = argv[1];
    
    std::ifstream file(filename);
    std::string line;
    std::unordered_set<std::pair<int, int>, Hash> trees;
    // std::vector<std::string> grid;
    int row = 0;
    while (std::getline(file, line)) {
        // grid.emplace_back(line);
        for (int i = 0; i < line.size(); ++i) {
            if (line[i] == '#') {
                trees.emplace(row, i);
            }
        }
        ++row;
    }
    // for (const auto& p: trees) {
    //     print(p);
    // }
    // std::cout << std::endl;

    if (argc > 2) {
        std::cout << solve2(trees) << std::endl;
    } else {
        std::cout << solve(trees) << std::endl;
    }

    return 0;
}