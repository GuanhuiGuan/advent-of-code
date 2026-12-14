#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <sstream>
#include <queue>

void build(const std::string& line, std::unordered_map<int, std::unordered_set<int>>& graph)
{
    auto arrow = line.find('-');
    auto a = std::stoi(line.substr(0, arrow));
    auto ss = std::stringstream(line.substr(arrow+1));
    std::string bs;
    while (std::getline(ss, bs, ',')) {
        auto b = std::stoi(bs);
        graph[a].emplace(b);
        graph[b].emplace(a);

        // std::cout << a << "->" << b << std::endl;
    }
}

int solve(std::unordered_map<int, std::unordered_set<int>>& graph)
{
    // center: node with shortest max dist to another node (BFS)
    int min_order = INT_MAX;
    int ret = -1;
    
    std::queue<int> q;
    std::unordered_map<int, int> dist;
    int max_len;
    for (const auto& [node, _]: graph) {
        dist.clear();
        max_len = 0;
        
        q.emplace(node);
        dist[node] = 0;

        while (q.size()) {
            auto n = q.front();
            q.pop();
            max_len = std::max(max_len, dist[n]);
            for (const auto& c: graph[n]) {
                if (!dist.contains(c)) {
                    dist[c] = dist[n] + 1;
                    q.emplace(c);
                }
            }
        }

        if (min_order > max_len) {
            min_order = max_len;
            ret = node;
        }
    }
    return ret;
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
    std::unordered_map<int, std::unordered_set<int>> graph;
    while (std::getline(file, line)) {
        build(line, graph);
    }
    std::cout << solve(graph) << std::endl;

    return 0;
}