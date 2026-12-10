#pragma once

#include <functional>
#include <queue>
#include <utility>
#include <vector>

inline auto HuffmanTree::Node::isLeaf() const -> bool {
    return left == -1;
}

inline HuffmanTree::HuffmanTree(const Frequencies& frequencies) {
    // 频次相同时先取下标较小的节点，保证解码时能重建同一棵树。
    using Entry = std::pair<std::uint64_t, int>;
    std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> pending;
    int next = 0;

    for (std::size_t symbol = 0; symbol < frequencies.size(); ++symbol) {
        if (frequencies[symbol] != 0) {
            nodes_[next] = {frequencies[symbol], static_cast<unsigned char>(symbol)};
            pending.emplace(frequencies[symbol], next++);
        }
    }

    while (pending.size() > 1) {
        const auto [leftFrequency, left] = pending.top();
        pending.pop();
        const auto [rightFrequency, right] = pending.top();
        pending.pop();
        const auto frequency = leftFrequency + rightFrequency;
        nodes_[next] = {frequency, 0, left, right};
        pending.emplace(frequency, next++);
    }

    if (!pending.empty()) {
        root_ = pending.top().second;
    }
}

inline auto HuffmanTree::root() const -> int {
    return root_;
}

inline auto HuffmanTree::node(int index) const -> const Node& {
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

inline auto HuffmanTree::assignCodes(int index, std::string& path, Codes& codes) const -> void {
    const auto& current = node(index);
    if (current.isLeaf()) {
        codes[current.symbol] = path.empty() ? "0" : path;
        return;
    }

    // 左边记 0，右边记 1。处理完两个分支后撤销本层路径。
    path.push_back('0');
    assignCodes(current.left, path, codes);
    path.back() = '1';
    assignCodes(current.right, path, codes);
    path.pop_back();
}
