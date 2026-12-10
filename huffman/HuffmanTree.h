#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <string>

class HuffmanTree {
public:
    static constexpr std::size_t alphabetSize = 256;
    using Frequencies = std::array<std::uint64_t, alphabetSize>;
    using Codes = std::array<std::string, alphabetSize>;

    struct Node {
        std::uint64_t frequency = 0;
        unsigned char symbol = 0;
        int left = -1;
        int right = -1;

        [[nodiscard]] auto isLeaf() const -> bool;
    };

    explicit HuffmanTree(const Frequencies& frequencies);

    [[nodiscard]] auto root() const -> int;
    [[nodiscard]] auto node(int index) const -> const Node&;
    [[nodiscard]] auto codes() const -> Codes;

private:
    auto assignCodes(int index, std::string& path, Codes& codes) const -> void;

    // 最多有 256 个叶子和 255 个内部节点，子节点用数组下标表示。
    std::array<Node, 2 * alphabetSize - 1> nodes_{};
    int root_ = -1;
};

#include "HuffmanTree.tpp"
