#include "Lexicon.h"

#include <cctype>
#include <fstream>
#include <stdexcept>

Lexicon::Lexicon() : root_(std::make_unique<TrieNode>()) {}

std::string Lexicon::normalizeWord(const std::string& word) {
    std::string normalized;
    normalized.reserve(word.size());
    for (unsigned char ch : word) {
        if (std::isalpha(ch)) {
            normalized.push_back(static_cast<char>(std::toupper(ch)));
        }
    }
    return normalized;
}

void Lexicon::insert(const std::string& word) {
    const std::string normalized = normalizeWord(word);
    if (normalized.empty()) {
        return;
    }

    TrieNode* current = root_.get();
    for (char ch : normalized) {
        const std::size_t index = static_cast<std::size_t>(ch - 'A');
        if (index >= 26) {
            throw std::invalid_argument("Lexicon only supports alphabetic English words.");
        }
        if (!current->children[index]) {
            current->children[index] = std::make_unique<TrieNode>();
        }
        current = current->children[index].get();
    }

    if (!current->isWord) {
        current->isWord = true;
        ++wordCount_;
    }
}

void Lexicon::loadFromFile(const std::string& filename) {
    std::ifstream input(filename);
    if (!input) {
        throw std::runtime_error("Failed to open dictionary file: " + filename);
    }

    std::string line;
    while (std::getline(input, line)) {
        insert(line);
    }

    if (wordCount_ == 0) {
        throw std::runtime_error("Dictionary loaded successfully but contains no usable words.");
    }
}

const Lexicon::TrieNode* Lexicon::traverse(const std::string& normalized) const {
    const TrieNode* current = root_.get();
    for (char ch : normalized) {
        const std::size_t index = static_cast<std::size_t>(ch - 'A');
        if (index >= 26 || !current->children[index]) {
            return nullptr;
        }
        current = current->children[index].get();
    }
    return current;
}

bool Lexicon::contains(const std::string& word) const {
    const std::string normalized = normalizeWord(word);
    if (normalized.empty()) {
        return false;
    }
    const TrieNode* node = traverse(normalized);
    return node != nullptr && node->isWord;
}

bool Lexicon::containsPrefix(const std::string& prefix) const {
    const std::string normalized = normalizeWord(prefix);
    if (normalized.empty()) {
        return false;
    }
    return traverse(normalized) != nullptr;
}

std::size_t Lexicon::wordCount() const noexcept {
    return wordCount_;
}