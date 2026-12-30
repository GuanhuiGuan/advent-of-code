#include <iostream>
#include <fstream>
#include <string>
#include <vector>

std::vector<std::string> grid;

int print_ms[256] {0};
void setup()
{
    print_ms['|'] = 2;
    print_ms['-'] = 3;
    print_ms['F'] = 5;
    print_ms['7'] = 7;
    print_ms['L'] = 11;
    print_ms['J'] = 13;
}

void log_grid()
{
    for (const auto& row: grid) std::cout << row << std::endl;
}

bool top_blk(int r, int c)
{
    return r == 0 || grid[r-1][c] == '#' || grid[r-1][c] == '-' || grid[r-1][c] == 'L' || grid[r-1][c] == 'J';
}
bool bot_blk(int r, int c)
{
    return r == grid.size()-1 || grid[r+1][c] == '#' || grid[r+1][c] == '-' || grid[r+1][c] == 'F' || grid[r+1][c] == '7';
}
bool lft_blk(int r, int c)
{
    return c == 0 || grid[r][c-1] == '#' || grid[r][c-1] == '|' || grid[r][c-1] == '7' || grid[r][c-1] == 'J';
}
bool rgt_blk(int r, int c)
{
    return c == grid[0].size()-1 || grid[r][c+1] == '#' || grid[r][c+1] == '|' || grid[r][c+1] == 'F' || grid[r][c+1] == 'L';
}

bool top_thr(int r, int c)
{
    return r > 0 && (grid[r-1][c] == '|' || grid[r-1][c] == 'F' || grid[r-1][c] == '7');
}
bool bot_thr(int r, int c)
{
    return r < grid.size()-1 && (grid[r+1][c] == '|' || grid[r+1][c] == 'L' || grid[r+1][c] == 'J');
}
bool lft_thr(int r, int c)
{
    return c > 0 && (grid[r][c-1] == '-' || grid[r][c-1] == 'F' || grid[r][c-1] == 'L');
}
bool rgt_thr(int r, int c)
{
    return c < grid[0].size() && (grid[r][c+1] == '-' || grid[r][c+1] == '7' || grid[r][c+1] == 'J');
}

int64_t print_confirmed_once()
{
    int64_t ret = 0;
    for (int r = 0; r < grid.size(); ++r) {
        for (int c = 0; c < grid[0].size(); ++c) {
            if (grid[r][c] == '#') continue;
            if (grid[r][c] == '.') {
                auto tb = top_blk(r, c);
                auto bb = bot_blk(r, c);
                auto lb = lft_blk(r, c);
                auto rb = rgt_blk(r, c);
                auto tt = top_thr(r, c);
                auto bt = bot_thr(r, c);
                auto lt = lft_thr(r, c);
                auto rt = rgt_thr(r, c);
                if (tb && lb || bt && rt) grid[r][c] = 'F';
                if (tb && rb || bt && lt) grid[r][c] = '7';
                if (bb && lb || tt && rt) grid[r][c] = 'L';
                if (bb && rb || tt && lt) grid[r][c] = 'J';
                if (tb && bb || lt && rt) grid[r][c] = '-';
                if (lb && rb || tt && bt) grid[r][c] = '|';
            }
            if (grid[r][c] != '.')
                ret += (1 + r + 1000*c) * print_ms[grid[r][c]];
        }
    }
    return ret;
}

int64_t print_confirmed()
{
    int64_t cur = 0, next = 0;
    do {
        cur = next;
        next = print_confirmed_once();
    } while (next > cur);
    return cur;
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

    while (std::getline(file, line)) {
        grid.emplace_back(line);
    }

    setup();
    std::cout << print_confirmed() << std::endl;
    // log_grid();

    return 0;
}