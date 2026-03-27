#pragma once

#include <array>
#include <memory>
#include <string>

class Lexicon {
public:
    Lexicon();

    void insert(const std::string& word);
    void loadFromFile(const std::string& filename);

    [[nodiscard]] bool contains(const std::string& word) const;
    [[nodiscard]] bool containsPrefix(const std::string& prefix) const;
    [[nodiscard]] std::size_t wordCount() const noexcept;

    static std::string normalizeWord(const std::string& word);

private:
    struct TrieNode {
        std::array<std::unique_ptr<TrieNode>, 26> children{};
        bool isWord{false};
    };

    [[nodiscard]] const TrieNode* traverse(const std::string& normalized) const;

    std::unique_ptr<TrieNode> root_;
    std::size_t wordCount_{0};
};