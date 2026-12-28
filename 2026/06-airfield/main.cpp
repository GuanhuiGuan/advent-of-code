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

struct Point {
    double x, y;
};

struct GridPos {
    int r, c;
};

struct Anchor {
    int id;
    Point real;
};

void get_real_coord(
    const std::unordered_map<int, std::unordered_set<int>>& graph,
    const std::array<Anchor, 3>& anchors,
    int targetId)
{
    // 1. Start at any degree-2 corner so the whole grid stays in r >= 0, c >= 0
    int start = -1;
    for (const auto& [node, nbrs] : graph) {
        if (nbrs.size() == 2) {
            start = node;
            break;
        }
    }

    auto it = graph.at(start).begin();
    int right = *it++;
    int down = *it;

    std::unordered_map<int, GridPos> rel;
    std::unordered_set<long long> used;
    auto key = [](int r, int c) -> long long {
        return (static_cast<long long>(r) << 32) | static_cast<unsigned int>(c);
    };

    auto place = [&](int node, int r, int c, std::queue<int>& q) {
        rel[node] = {r, c};
        used.emplace(key(r, c));
        q.emplace(node);
    };

    std::queue<int> q;
    place(start, 0, 0, q);
    place(right, 0, 1, q);
    place(down, 1, 0, q);

    constexpr int dr[4] = {-1, 1, 0, 0};
    constexpr int dc[4] = {0, 0, -1, 1};

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        GridPos pu = rel[u];

        for (int v : graph.at(u)) {
            if (rel.contains(v)) continue;

            for (int d = 0; d < 4; ++d) {
                int nr = pu.r + dr[d];
                int nc = pu.c + dc[d];
                if (nr < 0 || nc < 0 || used.contains(key(nr, nc))) continue;

                // Candidate cell must match adjacency with every already-placed node
                bool ok = true;
                for (const auto& [other, po] : rel) {
                    int manhattan = std::abs(po.r - nr) + std::abs(po.c - nc);
                    bool connected = graph.at(v).contains(other);
                    if ((manhattan == 1) != connected) {
                        ok = false;
                        break;
                    }
                }

                if (ok) {
                    place(v, nr, nc, q);
                    break;
                }
            }
        }
    }

    // 2. Calibrate affine transform from the 3 non-collinear anchors
    GridPos g0 = rel.at(anchors[0].id);
    GridPos g1 = rel.at(anchors[1].id);
    GridPos g2 = rel.at(anchors[2].id);

    Point p0 = anchors[0].real;
    Point p1 = anchors[1].real;
    Point p2 = anchors[2].real;

    double dr1 = g1.r - g0.r, dc1 = g1.c - g0.c;
    double dr2 = g2.r - g0.r, dc2 = g2.c - g0.c;
    double det = dr1 * dc2 - dr2 * dc1;

    double dx1 = p1.x - p0.x, dy1 = p1.y - p0.y;
    double dx2 = p2.x - p0.x, dy2 = p2.y - p0.y;

    double a  = (dx1 * dc2 - dx2 * dc1) / det;
    double b  = (dr1 * dx2 - dr2 * dx1) / det;
    double tx = p0.x - a * g0.r - b * g0.c;

    double d  = (dy1 * dc2 - dy2 * dc1) / det;
    double e  = (dr1 * dy2 - dr2 * dy1) / det;
    double ty = p0.y - d * g0.r - e * g0.c;

    // 3. Map targetId (default 2026) and print
    GridPos gt = rel.at(targetId);
    double rx = a * gt.r + b * gt.c + tx;
    double ry = d * gt.r + e * gt.c + ty;

    std::cout << "(" << rx << ", " << ry << ")\n";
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

    std::array<Anchor, 3> anchors {{{1, {47, 30}}, {2, {29, 59}}, {3, {56, 35}}}};
    get_real_coord(graph, anchors, 2026);

    return 0;
}