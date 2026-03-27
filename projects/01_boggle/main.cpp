#include "Board.h"
#include "BoggleSolver.h"
#include "Lexicon.h"

#include <filesystem>
#include <iomanip>
#include <iostream>
#include <limits>
#include <memory>
#include <numeric>
#include <sstream>
#include <stdexcept>

namespace {
constexpr const char* kTitle = "\033[1;35m";
constexpr const char* kInfo = "\033[1;34m";
constexpr const char* kSuccess = "\033[1;32m";
constexpr const char* kWarn = "\033[1;33m";
constexpr const char* kReset = "\033[0m";

std::vector<std::string> splitWords(const std::string& line) {
    std::istringstream input(line);
    std::vector<std::string> words;
    std::string token;
    while (input >> token) {
        words.push_back(token);
    }
    return words;
}

Board readBoardFromUser() {
    std::cout << kInfo << "请输入网格尺寸 rows cols，例如 4 4: " << kReset;
    int rows = 0;
    int cols = 0;
    if (!(std::cin >> rows >> cols)) {
        throw std::runtime_error("Failed to read board dimensions.");
    }
    if (rows <= 0 || cols <= 0) {
        throw std::invalid_argument("Board dimensions must be positive.");
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::vector<std::string> data;
    data.reserve(static_cast<std::size_t>(rows));

    std::cout << kInfo << "逐行输入字母；可写成连续字符串（abcd）或空格分隔（a b c d）。" << kReset << '\n';
    for (int r = 0; r < rows; ++r) {
        std::cout << "row " << r << ": ";
        std::string line;
        std::getline(std::cin, line);
        if (line.empty()) {
            throw std::invalid_argument("Empty row input is not allowed.");
        }

        std::vector<std::string> tokens = splitWords(line);
        if (tokens.size() == 1 && static_cast<int>(tokens.front().size()) == cols) {
            data.push_back(tokens.front());
        } else if (static_cast<int>(tokens.size()) == cols) {
            std::string row;
            for (const std::string& token : tokens) {
                if (token.size() != 1) {
                    throw std::invalid_argument("Each token must be a single letter.");
                }
                row += token;
            }
            data.push_back(row);
        } else {
            throw std::invalid_argument("Row width does not match the declared column count.");
        }
    }

    return Board(data);
}

void printPath(const std::vector<Position>& path) {
    for (std::size_t i = 0; i < path.size(); ++i) {
        std::cout << '(' << path[i].row << ',' << path[i].col << ')';
        if (i + 1 < path.size()) {
            std::cout << " -> ";
        }
    }
    std::cout << '\n';
}

void showFoundWords(const Board& board, const std::vector<FoundWord>& words) {
    if (words.empty()) {
        std::cout << kWarn << "未找到合法单词。" << kReset << '\n';
        return;
    }

    const int totalScore = std::accumulate(words.begin(), words.end(), 0, [](int acc, const FoundWord& item) {
        return acc + item.score;
    });

    std::cout << kSuccess << "\n共找到 " << words.size() << " 个单词，总分 = " << totalScore << kReset << "\n\n";

    for (std::size_t i = 0; i < words.size(); ++i) {
        const FoundWord& item = words[i];
        std::cout << std::setw(2) << (i + 1) << ". "
                  << std::left << std::setw(16) << item.word
                  << " score=" << item.score << '\n';
        std::cout << "    path: ";
        printPath(item.path);
        std::cout << board.renderWithPath(item.path) << '\n';
    }
}

std::filesystem::path defaultDictionaryPath() {
    return std::filesystem::current_path() / "sample_dictionary.txt";
}

void interactiveLoop() {
    std::cout << kTitle << "=== Boggle Solver Demo ===" << kReset << '\n';
    std::cout << "默认词典: " << defaultDictionaryPath().string() << '\n';

    auto lexicon = std::make_shared<Lexicon>();

    std::cout << kInfo << "是否使用默认词典？(y/n): " << kReset;
    char useDefault = 'y';
    std::cin >> useDefault;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::string dictionaryPath;
    if (useDefault == 'y' || useDefault == 'Y') {
        dictionaryPath = defaultDictionaryPath().string();
    } else {
        std::cout << kInfo << "请输入词典文件路径: " << kReset;
        std::getline(std::cin, dictionaryPath);
    }

    lexicon->loadFromFile(dictionaryPath);
    std::cout << kSuccess << "词典加载完成，单词数 = " << lexicon->wordCount() << kReset << '\n';

    BoggleSolver solver(lexicon);

    bool keepRunning = true;
    while (keepRunning) {
        Board board = readBoardFromUser();
        std::cout << "\n当前网格:\n" << board.toString() << '\n';

        std::cout << kInfo << "请输入最短单词长度（默认 3）: " << kReset;
        std::string line;
        std::getline(std::cin, line);
        int minLength = 3;
        if (!line.empty()) {
            minLength = std::stoi(line);
        }

        const std::vector<FoundWord> result = solver.solve(board, minLength);
        const SolverStats stats = solver.lastStats();

        std::cout << kInfo << "搜索统计: expandedNodes=" << stats.expandedNodes
                  << ", prunedBranches=" << stats.prunedBranches
                  << ", elapsed=" << stats.elapsedMicroseconds << "us"
                  << kReset << "\n";

        showFoundWords(board, result);

        std::cout << kInfo << "继续下一轮？(y/n): " << kReset;
        char answer = 'n';
        std::cin >> answer;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        keepRunning = (answer == 'y' || answer == 'Y');
    }

    std::cout << kTitle << "感谢使用 Boggle Solver!" << kReset << '\n';
}
}  // namespace

int main() {
    try {
        interactiveLoop();
        return 0;
    } catch (const std::exception& ex) {
        std::cerr << "\033[1;31mError: " << ex.what() << "\033[0m\n";
        return 1;
    }
}