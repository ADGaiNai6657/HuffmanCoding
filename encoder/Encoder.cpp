#include "encoder/Encoder.h"

#include <fstream>
#include <stdexcept>

auto encodeFile(const std::filesystem::path& inputPath,
                const std::filesystem::path& encodedPath) -> HuffmanTree::Frequencies {
    std::ifstream input(inputPath, std::ios::binary);
    if (!input) {
        throw std::runtime_error("无法打开原文件 " + inputPath.string());
    }

    HuffmanTree::Frequencies frequencies{};
    char byte;
    while (input.get(byte)) {
        ++frequencies[static_cast<unsigned char>(byte)];
    }
    if (!input.eof() || input.bad()) {
        throw std::runtime_error("无法读取原文件 " + inputPath.string());
    }
    input.clear();
    input.seekg(0);

    std::ofstream output(encodedPath, std::ios::binary);
    if (!output) {
        throw std::runtime_error("无法创建编码文件 " + encodedPath.string());
    }

    // 文件头按字节值顺序保存 256 个频次，换行后紧接压缩数据。
    for (const auto frequency : frequencies) {
        output << frequency << ' ';
    }
    output.put('\n');

    const HuffmanTree tree(frequencies);
    const auto codes = tree.codes();
    unsigned char packed = 0;
    int used = 0;

    // 每 8 位写出一个字节，末尾不足 8 位时在低位补零。
    while (input.get(byte)) {
        for (const auto bit : codes[static_cast<unsigned char>(byte)]) {
            packed = static_cast<unsigned char>((packed << 1) | (bit == '1'));
            if (++used == 8) {
                output.put(static_cast<char>(packed));
                packed = 0;
                used = 0;
            }
        }
    }
    if (used != 0) {
        output.put(static_cast<char>(packed << (8 - used)));
    }
    output.close();

    if (!input.eof() || input.bad() || !output) {
        throw std::runtime_error("编码失败 " + encodedPath.string());
    }
    return frequencies;
}
