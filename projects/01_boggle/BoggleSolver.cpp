#include "BoggleSolver.h"

#include <algorithm>
#include <chrono>
#include <stdexcept>

BoggleSolver::BoggleSolver(std::shared_ptr<Lexicon> lexicon) : lexicon_(std::move(lexicon)) {
    if (!lexicon_) {
        throw std::invalid_argument("BoggleSolver requires a valid Lexicon instance.");
    }
}

void BoggleSolver::ensureReady(const Board& board) const {
    board.validateOrThrow();
    if (lexicon_->wordCount() == 0) {
        throw std::runtime_error("Lexicon is empty. Load words before solving.");
    }
}

int BoggleSolver::scoreWord(const std::string& word) const {
    const std::size_t length = Lexicon::normalizeWord(word).size();
    if (length < 3) return 0;
    if (length <= 4) return 1;
    if (length == 5) return 2;
    if (length == 6) return 3;
    if (length == 7) return 5;
    return 11;
}

std::vector<FoundWord> BoggleSolver::solve(const Board& board, int minWordLength) {
    if (minWordLength < 1) {
        throw std::invalid_argument("Minimum word length must be positive.");
    }

    ensureReady(board);

    const auto start = std::chrono::steady_clock::now();
    std::map<std::string, std::vector<Position>> found;
    SolverStats stats{};
    std::vector<std::vector<bool>> visited(
        static_cast<std::size_t>(board.rows()),
        std::vector<bool>(static_cast<std::size_t>(board.cols()), false));
    std::string current;
    std::vector<Position> path;

    for (int row = 0; row < board.rows(); ++row) {
        for (int col = 0; col < board.cols(); ++col) {
            dfs(board, row, col, minWordLength, visited, current, path, found, stats);
        }
    }

    std::vector<FoundWord> result;
    result.reserve(found.size());
    for (const auto& [word, storedPath] : found) {
        result.push_back({word, storedPath, scoreWord(word)});
    }

    stats.foundWords = result.size();
    const auto finish = std::chrono::steady_clock::now();
    stats.elapsedMicroseconds = std::chrono::duration_cast<std::chrono::microseconds>(finish - start).count();
    lastStats_ = stats;
    return result;
}

SolverStats BoggleSolver::lastStats() const noexcept {
    return lastStats_;
}

void BoggleSolver::dfs(const Board& board,
                       int row,
                       int col,
                       int minWordLength,
                       std::vector<std::vector<bool>>& visited,
                       std::string& current,
                       std::vector<Position>& path,
                       std::map<std::string, std::vector<Position>>& found,
                       SolverStats& stats) const {
    if (visited.at(static_cast<std::size_t>(row)).at(static_cast<std::size_t>(col))) {
        return;
    }

    visited.at(static_cast<std::size_t>(row)).at(static_cast<std::size_t>(col)) = true;
    current.push_back(board.at(row, col));
    path.push_back({row, col});
    ++stats.expandedNodes;

    if (!lexicon_->containsPrefix(current)) {
        ++stats.prunedBranches;
        path.pop_back();
        current.pop_back();
        visited.at(static_cast<std::size_t>(row)).at(static_cast<std::size_t>(col)) = false;
        return;
    }

    if (static_cast<int>(current.size()) >= minWordLength && lexicon_->contains(current)) {
        found.try_emplace(current, path);
    }

    for (const Position& next : board.neighbors(row, col)) {
        if (!visited.at(static_cast<std::size_t>(next.row)).at(static_cast<std::size_t>(next.col))) {
            dfs(board, next.row, next.col, minWordLength, visited, current, path, found, stats);
        }
    }

    path.pop_back();
    current.pop_back();
    visited.at(static_cast<std::size_t>(row)).at(static_cast<std::size_t>(col)) = false;
}