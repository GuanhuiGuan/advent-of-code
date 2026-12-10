#include <iostream>
#include <fstream>
#include <string>
#include <optional>

bool eq(std::string& s1, std::string_view s2)
{
    for (int i = 0; i < s1.size() && i < s2.size(); ++i) {
        if (s1[i] != s2[i] && s1[i] != '?' && s2[i] != '?') {
            return false;
        }
        if (s1[i] == '?' && s2[i] != '?') {
            s1[i] = s2[i];
        }
    }
    return true;
}

int solve(std::string_view line)
{
    int len = 1;
    while (len < line.size()) {
        int i = 0;
        for (; i < len; ++i) {
            int j = i;
            std::optional<char> c;
            for (; j < line.size(); j += len) {
                if (line[i] != '?') {
                    if (line[i] != line[j] && line[j] != '?') {
                        break;
                    }
                } else if (line[j] != '?') {
                    if (c) {
                        if (*c != line[j]) break;
                    } else {
                        c = line[j];
                    }
                }
            }
            if (j < line.size()) break;
        }
        if (i == len) return len;
        ++len;
    }
    return len;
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
    std::string concat;
    int ret = 0;
    while (std::getline(file, line)) {
        concat += line;
        auto v = solve(line);
        // std::cout << v << std::endl;
        ret += v;
    }
    std::cout << ret << std::endl;

    std::cout << solve(concat) << std::endl;
    
    return 0;
}