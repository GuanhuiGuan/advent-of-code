#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <vector>
#include <cmath>

constexpr auto EPS = 1e-9;

using Coord = std::pair<double, double>;

Coord parse_coord(const std::string& str)
{
    auto comma = str.find(',');
    return {std::stoi(str.substr(0, comma)), std::stoi(str.substr(comma+1))};
}

int get_id(const std::string& name, int& idx, std::unordered_map<std::string, int>& indices)
{
    int id;
    if (indices.count(name)) {
        id = indices.at(name);
    } else {
        id = idx++;
        indices.emplace(name, id);
    }
    return id;
}

void build(const std::string& line, int& idx, std::unordered_map<std::string, int>& indices, 
    std::vector<std::unordered_map<int, double>>& lhs, std::vector<Coord>& rhs)
{
    auto name = line.substr(0, line.find(' '));
    auto id = get_id(name, idx, indices);
    auto& lit = lhs.emplace_back();
    if (line.find("at") != std::string::npos) {
        // 1*A = ()
        lit.emplace(id, 1);
        auto coord = parse_coord(line.substr(line.find("at")+3));
        rhs.emplace_back(coord);
    } else if (line.find("from") != std::string::npos) {
        // 1*A - 1*B = ()
        lit.emplace(id, 1);
        auto from = line.find("from");
        auto other = get_id(line.substr(from+5), idx, indices);
        lit.emplace(other, -1);
        auto offset_beg = line.find("is")+3;
        auto offset = parse_coord(line.substr(offset_beg, from-1-offset_beg));
        rhs.emplace_back(offset);
    } else if (line.find("between") != std::string::npos) {
        // 2*A - B - C = (0,0)
        auto b_beg = line.find("between") + 8;
        auto amp = line.find("and");
        auto b = get_id(line.substr(b_beg, amp-1-b_beg), idx, indices);
        auto c = get_id(line.substr(amp+4), idx, indices);

        lit.emplace(id, 2);
        lit.emplace(b, -1);
        lit.emplace(c, -1);
        rhs.emplace_back(0, 0);
    }

    // for (const auto& [k, v]: lit) std::cout << k << ':' << v << "; ";
    // std::cout << rhs.back().first << ',' << rhs.back().second << std::endl;
}

// gauss-jordan
void solve(const int& idx, std::vector<std::unordered_map<int, double>>& lhs, std::vector<Coord>& rhs)
{
    int row = 0;
    for (int col = 0; col < idx && row < lhs.size(); ++col) {
        // swap with max-coefficient row
        int max_r = row;
        for (int r = row; r < lhs.size(); ++r) {
            if (std::abs(lhs[r][col]) > std::abs(lhs[max_r][col])) max_r = r;
        }
        if (std::abs(lhs[max_r][col]) <= EPS) continue;
        std::swap(lhs[max_r], lhs[row]);
        std::swap(rhs[max_r], rhs[row]);
        // set coefficient to 1
        auto divisor = lhs[row][col];
        for (auto& e: lhs[row]) e.second /= divisor;
        rhs[row].first /= divisor;
        rhs[row].second /= divisor;
        // set all other rows to 0 for this col
        for (int r = 0; r < lhs.size(); ++r) {
            if (r == row) continue;
            auto multiplier = lhs[r][col];
            // subtracted by row, so we should iterate row instead of r
            for (auto& [c, coef]: lhs[row]) {
                lhs[r][c] -= multiplier * coef;
            }
            rhs[r].first -= multiplier * rhs[row].first;
            rhs[r].second -= multiplier * rhs[row].second;
        }
        ++row;
    }
}

void print(const int& id, const int& idx, 
    std::vector<std::unordered_map<int, double>>& lhs, std::vector<Coord>& rhs)
{
    for (int r = 0; r < lhs.size(); ++r) {
        bool valid = true;
        for (int c = 0; c < idx; ++c) {
            // valid if one-hot
            if (c == id && std::abs(lhs[r][c] - 1) > EPS
                || c != id && std::abs(lhs[r][c]) > EPS) {
                valid = false;
                break;
            }
        }
        if (valid) {
            std::cout << rhs[r].first << ',' << rhs[r].second << std::endl;
            return;
        }
    }
}

int main(int argc, char* argv[])
{
    if (argc < 3) {
        std::cerr << "not enough args" << std::endl;
        return 1;
    }
    std::string filename = argv[1];
    std::string target = argv[2];
    
    std::ifstream file(filename);
    std::string line;
    
    int idx = 0;
    std::unordered_map<std::string, int> indices; 
    std::vector<std::unordered_map<int, double>> lhs;
    std::vector<Coord> rhs;
    while (std::getline(file, line)) {
        build(line, idx, indices, lhs, rhs);
    }
    solve(idx, lhs, rhs);
    print(indices[target], idx, lhs, rhs);

    return 0;
}