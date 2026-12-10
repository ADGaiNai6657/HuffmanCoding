#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <string>

class HuffmanTree {
public:
    static constexpr std::size_t alphabetSize = 256;
    using Frequencies = std::array<std::uint64_t, alphabetSize>;    //创建一个长度为alphaSize的,类型为uint64_t的数组,用来统计频率; 下标代表对应的char
    using Codes = std::array<std::string, alphabetSize>;    //创建一个长度为alphaSize的,类型为String的数组,用来存储每一个char所对应的code编码

    struct Node {
        std::uint64_t frequency = 0;
        unsigned char symbol = 0;   //存储的什么char
        int left = -1;      //当前树的存储使用静态数组孩子的存储方法,left代表左孩子在数组中的下标
        int right = -1;     //右孩子的数组下标

        [[nodiscard]] auto isLeaf() const -> bool;
    };

    explicit HuffmanTree(const Frequencies& frequencies);   //构造函数,传入频率数组

    [[nodiscard]] auto root() const -> int; //返回根节点数组下标
    [[nodiscard]] auto node(int index) const -> const Node&;    //传入下标,返回node的引用
    [[nodiscard]] auto codes() const -> Codes;  //encode后返回codes这个数组.值传递

private:
    auto assignCodes(int index, std::string& path, Codes& codes) const -> void;

    // 最多有 256 个叶子和 255 个内部节点，子节点用数组下标表示。
    std::array<Node, 2 * alphabetSize - 1> nodes_{};    //内部按照 叶子 - 非叶子 - 根节点 排列
    int root_ = -1; //根节点数组下标
};

#include "HuffmanTree.tpp"
