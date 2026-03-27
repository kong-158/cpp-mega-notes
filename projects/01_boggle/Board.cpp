#include "Board.h"

#include <algorithm>
#include <cctype>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <unordered_set>

namespace {
std::string positionKey(const Position& pos) {
    return std::to_string(pos.row) + ":" + std::to_string(pos.col);
}

constexpr const char* kReset = "\033[0m";
constexpr const char* kHighlight = "\033[1;32m";
constexpr const char* kHeader = "\033[1;36m";
}

Board::Board(const std::vector<std::string>& rows) {
    loadFromRows(rows);
}

void Board::loadFromRows(const std::vector<std::string>& rows) {
    grid_.clear();

    if (rows.empty()) {
        throw std::invalid_argument("Board rows cannot be empty.");
    }

    const std::size_t expectedWidth = rows.front().size();
    if (expectedWidth == 0) {
        throw std::invalid_argument("Board row width cannot be zero.");
    }

    grid_.reserve(rows.size());
    for (const std::string& rawRow : rows) {
        if (rawRow.size() != expectedWidth) {
            throw std::invalid_argument("Board must be rectangular: all rows need the same length.");
        }

        std::vector<char> row;
        row.reserve(rawRow.size());
        for (unsigned char ch : rawRow) {
            if (!std::isalpha(ch)) {
                throw std::invalid_argument("Board accepts alphabetic characters only.");
            }
            row.push_back(static_cast<char>(std::toupper(ch)));
        }
        grid_.push_back(std::move(row));
    }

    validateOrThrow();
}

void Board::validateOrThrow() const {
    if (grid_.empty()) {
        throw std::invalid_argument("Board is empty.");
    }
    const std::size_t width = grid_.front().size();
    if (width == 0) {
        throw std::invalid_argument("Board width cannot be zero.");
    }
    for (const auto& row : grid_) {
        if (row.size() != width) {
            throw std::invalid_argument("Board is not rectangular.");
        }
    }
}

bool Board::empty() const noexcept {
    return grid_.empty() || grid_.front().empty();
}

bool Board::inBounds(int row, int col) const noexcept {
    return row >= 0 && col >= 0 && row < rows() && col < cols();
}

char Board::at(int row, int col) const {
    if (!inBounds(row, col)) {
        throw std::out_of_range("Board::at received out-of-range coordinates.");
    }
    return grid_.at(static_cast<std::size_t>(row)).at(static_cast<std::size_t>(col));
}

int Board::rows() const noexcept {
    return static_cast<int>(grid_.size());
}

int Board::cols() const noexcept {
    return empty() ? 0 : static_cast<int>(grid_.front().size());
}

std::vector<Position> Board::neighbors(int row, int col) const {
    if (!inBounds(row, col)) {
        throw std::out_of_range("Board::neighbors received out-of-range coordinates.");
    }

    std::vector<Position> result;
    result.reserve(8);
    for (int dr = -1; dr <= 1; ++dr) {
        for (int dc = -1; dc <= 1; ++dc) {
            if (dr == 0 && dc == 0) {
                continue;
            }
            const int nextRow = row + dr;
            const int nextCol = col + dc;
            if (inBounds(nextRow, nextCol)) {
                result.push_back({nextRow, nextCol});
            }
        }
    }
    return result;
}

std::string Board::toString() const {
    std::ostringstream out;
    out << kHeader << "   ";
    for (int col = 0; col < cols(); ++col) {
        out << std::setw(3) << col;
    }
    out << kReset << '\n';

    for (int row = 0; row < rows(); ++row) {
        out << kHeader << std::setw(2) << row << kReset;
        for (int col = 0; col < cols(); ++col) {
            out << std::setw(3) << at(row, col);
        }
        out << '\n';
    }
    return out.str();
}

std::string Board::renderWithPath(const std::vector<Position>& path) const {
    std::unordered_set<std::string> highlighted;
    highlighted.reserve(path.size());
    for (const Position& pos : path) {
        highlighted.insert(positionKey(pos));
    }

    std::ostringstream out;
    out << kHeader << "   ";
    for (int col = 0; col < cols(); ++col) {
        out << std::setw(3) << col;
    }
    out << kReset << '\n';

    for (int row = 0; row < rows(); ++row) {
        out << kHeader << std::setw(2) << row << kReset;
        for (int col = 0; col < cols(); ++col) {
            Position current{row, col};
            if (highlighted.count(positionKey(current)) != 0U) {
                out << std::setw(3) << (std::string(kHighlight) + at(row, col) + kReset);
            } else {
                out << std::setw(3) << at(row, col);
            }
        }
        out << '\n';
    }
    return out.str();
}