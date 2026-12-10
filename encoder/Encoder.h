#pragma once

#include "huffman/HuffmanTree.h"

#include <filesystem>

// 编码并返回各字节的出现次数，供主程序打印统计结果。
auto encodeFile(const std::filesystem::path& inputPath,
                const std::filesystem::path& encodedPath) -> HuffmanTree::Frequencies;
