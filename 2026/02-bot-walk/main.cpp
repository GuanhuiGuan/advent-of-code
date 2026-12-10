#include <iostream>
#include <fstream>
#include <string>

int main(int argc, char* argv[])
{
    std::cout << argv[0] << std::endl;
    if (argc < 2) {
        std::cerr << "not enough argv" << std::endl;
        return 1;
    }
    std::string filename = argv[1];
    std::ifstream f(filename);
    std::string prog;
    while (getline(f, prog)) {
        // int steps = 0;
        // int prev = 0;
        // for (char c: prog) {
        //     int v = -1;
        //     switch (c) {
        //         case 'r': v = 0; break;
        //         case 'o': v = 1; break;
        //         case 'y': v = 2; break;
        //         case 'g': v = 3; break;
        //         case 'b': v = 4; break;
        //         case 'v': v = 5; break;
        //         default: {
        //             std::cerr << "invalid char " << c << std::endl;
        //             return 1;
        //         }
        //     }
        //     int diff = v - prev;
        //     if (diff <= 0) {
        //         diff += 6;
        //     }
        //     steps += diff;
        //     prev = v;
        // }
        // std::cout << steps << std::endl;

        // r, v, b, g, y, o
        // {2, 0, 2, 0, 2, 0}
        int counts[6] { 0 };
        int values[] {0, 5, 4, 3, 2, 1};
        for (char c: prog) {
            switch (c) {
                case 'r': ++counts[0]; break;
                case 'o': ++counts[5]; break;
                case 'y': ++counts[4]; break;
                case 'g': ++counts[3]; break;
                case 'b': ++counts[2]; break;
                case 'v': ++counts[1]; break;
                default: {
                    std::cerr << "invalid char " << c << std::endl;
                    return 1;
                }
            }
        }
        int steps = 0;
        int prev_v = values[0];
        for (int idx = 0; idx < 6; ++idx) {
            if (counts[idx] == 0) {
                continue;
            }
            if (values[idx] != prev_v) {
                --counts[idx];
                auto diff = (values[idx] - prev_v + 6) % 6;
                steps += diff;
            }
            steps += counts[idx] * 6;
            prev_v = values[idx];
        }
        std::cout << steps << std::endl;
    }

    return 0;
}