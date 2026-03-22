#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>

int main(int argc, char* argv[]) {

    const char* filename = "";
    long long limit = -1;
    long long offset = 0;

    for (int i = 1; i < argc; i = i + 1) {
        if (argv[i][0] == '-' && argv[i][1] == 'n' && i + 1 < argc) {
        limit = std::atoll(argv[i + 1]);
        i = i + 1;
        }
        else if (argv[i][0] == '-' && argv[i][1] == 's' && i + 1 < argc) {
        offset = std::atoll(argv[i + 1]);
        i = i + 1;
        }
        else {
        filename = argv[i];
        }
    }

    std::ifstream file(filename, std::ios::binary);

    file.seekg(0, std::ios::end);
    long long fileSize =file.tellg();

    if (offset >= fileSize) return 0;
    file.seekg(offset, std::ios::beg);

    if (limit == -1 || offset + limit > fileSize) {
        limit = fileSize - offset;
    }

    long long processed = 0;
    while (processed < limit) {
        std::cout << std::setw(10) << std::setfill('0') << std::hex << (offset + processed) << ": ";

        unsigned char buffer[16];
        int bytesInLine = 16;

        if (limit - processed < 16) {
            bytesInLine = (int)(limit - processed);
        }

        file.read((char*)buffer, bytesInLine);

        for (int i = 0; i < 16; i = i + 1) {
            if (i < bytesInLine) {
            if ((int)buffer[i] < 16) std::cout << "0";
            std::cout << std::hex << (int)buffer[i] << " ";
            } else {
                std::cout << "   ";
            }

        if (i == 7) std::cout << "| ";
        }

        std::cout << " ";

        for (int i = 0; i < bytesInLine; i = i + 1) {
            if (buffer[i] >= 32 && buffer[i] <= 126) {
                std::cout << (char)buffer[i];
            } else {
            std::cout << ".";
            }
        }

        std::cout << std::dec << std::endl;
        processed = processed + bytesInLine;
    }

    file.close();
    return 0;
}