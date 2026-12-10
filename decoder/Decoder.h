#pragma once

#include <filesystem>

// 从编码文件读取频次并重建哈夫曼树，逐字节还原原文。
auto decodeFile(const std::filesystem::path& encodedPath,
                const std::filesystem::path& decodedPath) -> void;
