#pragma once

#include "Board.h"
#include "Lexicon.h"

#include <map>
#include <memory>
#include <string>
#include <vector>

struct FoundWord {
    std::string word;
    std::vector<Position> path;
    int score{};
};

struct SolverStats {
    std::size_t expandedNodes{};
    std::size_t prunedBranches{};
    std::size_t foundWords{};
    long long elapsedMicroseconds{};
};

class BoggleSolver {
public:
    explicit BoggleSolver(std::shared_ptr<Lexicon> lexicon);

    [[nodiscard]] std::vector<FoundWord> solve(const Board& board, int minWordLength = 3);
    [[nodiscard]] int scoreWord(const std::string& word) const;
    [[nodiscard]] SolverStats lastStats() const noexcept;

private:
    void ensureReady(const Board& board) const;

    void dfs(const Board& board,
             int row,
             int col,
             int minWordLength,
             std::vector<std::vector<bool>>& visited,
             std::string& current,
             std::vector<Position>& path,
             std::map<std::string, std::vector<Position>>& found,
             SolverStats& stats) const;

    std::shared_ptr<Lexicon> lexicon_;
    SolverStats lastStats_{};
};