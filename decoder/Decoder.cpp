#include "decoder/Decoder.h"
#include "huffman/HuffmanTree.h"

#include <fstream>
#include <numeric>
#include <stdexcept>

auto decodeFile(const std::filesystem::path& encodedPath,
                const std::filesystem::path& decodedPath) -> void {
    std::ifstream input(encodedPath, std::ios::binary);
    if (!input) {
        throw std::runtime_error("无法打开编码文件 " + encodedPath.string());
    }

    HuffmanTree::Frequencies frequencies{};
    for (auto& frequency : frequencies) {
        input >> frequency;
    }
    // 精确消费文件头末尾的空格和换行，压缩数据也可能以空白字节开头。
    if (input.get() != ' ' || input.get() != '\n') {
        throw std::runtime_error("编码文件头无效 " + encodedPath.string());
    }

    std::ofstream output(decodedPath, std::ios::binary);
    if (!output) {
        throw std::runtime_error("无法创建解码文件 " + decodedPath.string());
    }

    const HuffmanTree tree(frequencies);
    auto remaining = std::accumulate(frequencies.begin(), frequencies.end(), std::uint64_t{0});
    auto index = tree.root();
    char byte;

    // 按文件头中的原始字节总数停止，避免把尾部补零解码成字符。
    while (remaining != 0 && input.get(byte)) {
        const auto packed = static_cast<unsigned char>(byte);
        for (int shift = 7; shift >= 0 && remaining != 0; --shift) {
            const auto& current = tree.node(index);
            // 单字符文件的树只有根节点，每个编码位还原一个字符。
            if (!current.isLeaf()) {
                index = ((packed >> shift) & 1) == 0 ? current.left : current.right;
            }
            const auto& next = tree.node(index);
            if (next.isLeaf()) {
                output.put(static_cast<char>(next.symbol));
                --remaining;
                index = tree.root();
            }
        }
    }

    output.close();
    if (remaining != 0 || !output) {
        throw std::runtime_error("解码失败 " + decodedPath.string());
    }
}
