#include <iostream>
#include <fstream>
#include <string>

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
        
    }

    return 0;
}