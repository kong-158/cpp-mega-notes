#pragma once

#include <string>
#include <vector>

struct Position {
    int row{};
    int col{};

    bool operator==(const Position& other) const noexcept {
        return row == other.row && col == other.col;
    }
};

class Board {
public:
    Board() = default;
    explicit Board(const std::vector<std::string>& rows);

    void loadFromRows(const std::vector<std::string>& rows);
    void validateOrThrow() const;

    [[nodiscard]] bool empty() const noexcept;
    [[nodiscard]] bool inBounds(int row, int col) const noexcept;
    [[nodiscard]] char at(int row, int col) const;
    [[nodiscard]] int rows() const noexcept;
    [[nodiscard]] int cols() const noexcept;
    [[nodiscard]] std::vector<Position> neighbors(int row, int col) const;

    [[nodiscard]] std::string toString() const;
    [[nodiscard]] std::string renderWithPath(const std::vector<Position>& path) const;

private:
    std::vector<std::vector<char>> grid_;
};