#include <iostream>
#include <fstream>
#include <string>
#include <format>
#include <vector>
#include <unordered_set>
#include <functional>
#include <sstream>
#include <numeric>
#include <format>

bool PHASE2 = false;

std::vector<std::string> parse(const std::string& line)
{
    std::stringstream ss(line);
    std::string arg;
    std::vector<std::string> args;
    while (std::getline(ss, arg, ' ')) {
        arg = arg.substr(1, arg.size()-2);
        // std::cout << arg << std::endl;
        args.emplace_back(arg);
    }
    return args;
}

std::string process(const std::string& disp, const std::string& btn)
{
    std::string ret;
    if (btn == "oct") {
        ret = std::format("{:o}", std::stoi(disp));
    } else if (btn == "bksp") {
        ret = disp;
        ret.pop_back();
        if (ret.empty() || ret == "-") ret = "0";
    } else if (btn[0] == '+') {
        auto num = std::stoll(btn.substr(1));
        ret = std::to_string(std::stoi(disp) + num);
    } else if (btn[0] == '-') {
        auto num = std::stoll(btn.substr(1));
        ret = std::to_string(std::stoi(disp) - num);
    } else if (btn[0] == '*') {
        auto num = std::stoll(btn.substr(1));
        ret = std::to_string(std::stoi(disp) * num);
    } else if (btn[0] == '/') {
        auto num = std::stoll(btn.substr(1));
        if (num == 0) return "*";
        ret = std::to_string(std::stoi(disp) / num);
    } else if (auto arrow = btn.find("->"); arrow != std::string::npos) {
        ret = disp;
        for (auto& c: ret) {
            if (c == btn[0]) c = btn[3];
        }
        ret = std::to_string(std::stoll(ret));
    } else {
        ret = disp.empty() ? btn : disp + btn;
    }
    auto val = std::stoll(ret);
    if (PHASE2 && (val < 0 && ret.size() > 5 || val > 0 && ret.size() > 4)) return disp;
    return ret;
}

void bt(std::string& disp, std::unordered_set<int>& ret, const std::vector<std::string>& buttons, int depth)
{
    if (disp == "*") {
        return;
    }
    if (depth <= 3) {
        ret.emplace(std::stoi(disp));
        if (depth == 3) return;
    }
    for (const auto& btn: buttons) {
        auto res = process(disp, btn);
        if (res != "*") {
            bt(res, ret, buttons, depth+1);
        }
    }
}

void bt2(std::string& disp, std::unordered_set<int>& ret, const std::vector<std::string>& buttons)
{
    if (disp == "*") {
        return;
    }
    if (!ret.emplace(std::stoi(disp)).second) {
        return;
    }
    for (const auto& btn: buttons) {
        auto res = process(disp, btn);
        if (res != "*" && res != disp) {
            bt2(res, ret, buttons);
        }
    }
}

std::unordered_set<int> solve(const std::vector<std::string>& buttons)
{
    std::unordered_set<int> ret;
    std::string disp = "0";
    if (PHASE2) bt2(disp, ret, buttons);
    else bt(disp, ret, buttons, 0);
    return ret;
}

int main(int argc, char* argv[])
{
    if (argc < 2) {
        std::cerr << "not enough args" << std::endl;
        return 1;
    }
    PHASE2 = argc > 2;
    std::string filename = argv[1];
    
    std::ifstream file(filename);
    std::string line;
    long long ret = 0;
    while (std::getline(file, line)) {
        auto buttons = parse(line);
        auto values = solve(buttons);
        ret += std::accumulate(values.begin(), values.end(), 0LL);
    }
    std::cout << ret << std::endl;

    return 0;
}