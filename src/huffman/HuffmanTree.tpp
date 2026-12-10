#pragma once

#include <functional>
#include <queue>
#include <utility>
#include <vector>

inline auto HuffmanTree::Node::isLeaf() const -> bool {
    return left == -1;  //如果为非叶子结点,一定有左孩子.因此判断是否有左孩子即可
}

inline HuffmanTree::HuffmanTree(const Frequencies& frequencies) {
    // 频次相同时先取下标较小的节点，保证解码时能重建同一棵树。
    using Entry = std::pair<std::uint64_t, int>;    // <频数, (int) char>
    std::priority_queue<Entry, std::vector<Entry>, std::greater<>> pending; //使用pq数据结构并配合身std::greater,保证小频数的先被取出
    int next = 0;   //代表在 node_ 的下标

    for (std::size_t symbol = 0; symbol < frequencies.size(); ++symbol) {   //入叶子结点
        if (frequencies[symbol] != 0) {
            nodes_[next] = {frequencies[symbol], static_cast<unsigned char>(symbol)};
            pending.emplace(frequencies[symbol], next);
            next++;
        }
    }

    while (pending.size() > 1) {    //入非叶子结点; 反复进行构造,直至pending内的结点被消费的只有一个结点 -> 总频数的结点
        const auto [leftFrequency, left] = pending.top();   //选取两个频数最小的pair,组合成一个node,删除两个已用的小的后重新入列组合过的mode;
        pending.pop();
        const auto [rightFrequency, right] = pending.top();
        pending.pop();
        const auto frequency = leftFrequency + rightFrequency;
        nodes_[next] = {frequency, 0, left, right}; //将组合的node入node_数组.作为非叶子结点,不代表symbol,仅代表两个结点的频数之和
        pending.emplace(frequency, next);   //重新入列
        next++;
    }

    if (!pending.empty()) { //当消费到只有一个结点的时候,他的second即为根节点的下标
        root_ = pending.top().second;   //按照此规则,根节点会在node结点的最后一位有效位
    }
}

inline auto HuffmanTree::root() const -> int {
    return root_;
}

inline auto HuffmanTree::node(const int index) const -> const Node& {
    return nodes_[index];
}

inline auto HuffmanTree::codes() const -> Codes {
    Codes result{};
    if (root_ != -1) {
        std::string path;
        assignCodes(root_, path, result);
    }
    return result;
}

inline auto HuffmanTree::assignCodes(const int index, std::string& path, Codes& codes) const -> void {
    const auto& current = node(index);
    if (current.isLeaf()) { //是叶子?
        codes[current.symbol] = path.empty() ? "0" : path;  //对叶子进行编码
        return; //代表当前支树穷尽,返回至他的父节点
    }

    // 左边记 0，右边记 1。处理完两个分支后撤销本层路径。
    path.push_back('0');    //左支树编码尝试
    assignCodes(current.left, path, codes);
    path.back() = '1';  //左支树编码尝试到叶子结点,已穷尽,进行右支树编码尝试
    assignCodes(current.right, path, codes);
    path.pop_back();    //左右支树皆穷尽尝试,删去右编码,结束函数
}
