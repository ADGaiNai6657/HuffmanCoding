#include "decoder/Decoder.h"
#include "encoder/Encoder.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <iterator>

namespace fs = std::filesystem;

namespace {

// 二进制比较保留原文的 BOM、换行和所有其他字节。
auto filesMatch(const fs::path& first, const fs::path& second) -> bool {
    std::ifstream original(first, std::ios::binary);
    std::ifstream decoded(second, std::ios::binary);
    return original && decoded && fs::file_size(first) == fs::file_size(second)
        && std::equal(std::istreambuf_iterator<char>(original), {},
                      std::istreambuf_iterator<char>(decoded), {});
}

} // namespace

int main() {
    try {
        const fs::path inputPath = HUFFMAN_DATASET;
        const fs::path encodedPath = "Pride and Prejudice.huf";
        const fs::path decodedPath = "Pride and Prejudice.decoded.txt";

        const auto frequencies = encodeFile(inputPath, encodedPath);
        const auto originalSize = fs::file_size(inputPath);
        const auto encodedSize = fs::file_size(encodedPath);

        std::cout << "字节值\t出现次数\t频率\n";
        for (std::size_t symbol = 0; symbol < frequencies.size(); ++symbol) {
            if (frequencies[symbol] != 0) {
                const auto percentage = 100.0 * frequencies[symbol] / originalSize;
                std::cout << symbol << '\t' << frequencies[symbol] << '\t'
                          << std::fixed << std::setprecision(4) << percentage << "%\n";
            }
        }

        std::cout << "原文件大小 " << originalSize << " 字节\n"
                  << "编码文件 " << fs::absolute(encodedPath) << '\n'
                  << "编码文件大小 " << encodedSize << " 字节\n";
        if (originalSize != 0) {
            std::cout << "压缩比（编码大小 / 原大小）"
                      << std::fixed << std::setprecision(2)
                      << 100.0 * encodedSize / originalSize << "%\n";
        }

        decodeFile(encodedPath, decodedPath);
        const auto matches = filesMatch(inputPath, decodedPath);
        std::cout << "解码文件 " << fs::absolute(decodedPath) << '\n'
                  << "原文比对 " << (matches ? "完全一致" : "不一致") << '\n';
        return matches ? 0 : 1;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
