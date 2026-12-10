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
    for (auto& frequency : frequencies) {   //frequencies[0..255]
        input >> frequency; //按照字节数序写入频数
    }
    // 精确消费文件头末尾的空格和换行，压缩数据也可能以空白字节开头。
    if (input.get() != ' ' || input.get() != '\n') {
        throw std::runtime_error("编码文件头无效 " + encodedPath.string());
    }

    std::ofstream output(decodedPath, std::ios::binary);
    if (!output) {
        throw std::runtime_error("无法创建解码文件 " + decodedPath.string());
    }

    const HuffmanTree tree(frequencies);    //根据频数数组构造哈夫曼树
    auto remaining = std::accumulate(frequencies.begin(), frequencies.end(), std::uint64_t{0});
    auto index = tree.root();
    char byte;

    // 按文件头中的原始字节总数停止，避免把尾部补零解码成字符。
    while (remaining != 0 && input.get(byte)) { //按照byte进行读取
        const auto packed = static_cast<unsigned char>(byte);
        for (int shift = 7; shift >= 0 && remaining != 0; shift--) {    //偏移量,记录取到高位所需要的偏移量
            const auto& current = tree.node(index); //根据我们解码出来的下标,进行引用
            // 单字符文件的树只有根节点，每个编码位还原一个字符。
            if (!current.isLeaf()) {    //当前节点非叶子?根据编码内容决定更改下标访问左子树或右子树
                index = ((packed >> shift) & 1) == 0 ? current.left : current.right;    //编码顺序为从左至右,故从左至右进行判断.0为左支树,1为右支树,jin
            }
            const auto& next = tree.node(index);
            if (next.isLeaf()) {    //找到叶子?
                output.put(static_cast<char>(next.symbol));
                remaining--;
                index = tree.root();    //重置index至根节点下标
            }
        }
    }

    output.close();
    if (remaining != 0 || !output) {
        throw std::runtime_error("解码失败 " + decodedPath.string());
    }
}
