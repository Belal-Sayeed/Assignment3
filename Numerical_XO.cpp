#include "Numerical_XO.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== NumericalXOBoard ====================

NumericalXOBoard::NumericalXOBoard()
    : bgf::Board<int>(3, 3, BLANK) {
    used_numbers.fill(false);
}

bool NumericalXOBoard::update_board(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    if (sym < 1 || sym > 9 || used_numbers[sym]) {
        return false;
    }

    // Even move count (0, 2, 4, ...) = Player 1 (odd numbers)
    // Odd move count (1, 3, 5, ...)  = Player 2 (even numbers)
    bool is_odd_turn = (n_moves % 2 == 0);
    if ((sym % 2 == 1) != is_odd_turn) {
        return false;
    }

    board[x][y] = sym;
    used_numbers[sym] = true;
    ++n_moves;
    return true;
}

bool NumericalXOBoard::undo_move(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    int placed = board[x][y];
    board[x][y] = BLANK;
    used_numbers[placed] = false;
    --n_moves;
    return true;
}

bool NumericalXOBoard::is_win(const bgf::Player<int>&) const {
    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] != BLANK && board[i][1] != BLANK && board[i][2] != BLANK &&
             board[i][0] + board[i][1] + board[i][2] == 15) ||
            (board[0][i] != BLANK && board[1][i] != BLANK && board[2][i] != BLANK &&
             board[0][i] + board[1][i] + board[2][i] == 15)) {
            return true;
        }
    }

    return (board[0][0] != BLANK && board[1][1] != BLANK && board[2][2] != BLANK &&
            board[0][0] + board[1][1] + board[2][2] == 15) ||
           (board[0][2] != BLANK && board[1][1] != BLANK && board[2][0] != BLANK &&
            board[0][2] + board[1][1] + board[2][0] == 15);
}

bool NumericalXOBoard::is_draw(const bgf::Player<int>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::unique_ptr<bgf::Board<int>> NumericalXOBoard::clone() const {
    return std::make_unique<NumericalXOBoard>(*this);
}

std::vector<bgf::Move<int>> NumericalXOBoard::get_valid_moves(int symbol) const {
    std::vector<bgf::Move<int>> moves;
    bool want_odd = (symbol % 2 == 1);

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == BLANK) {
                for (int num = 1; num <= 9; ++num) {
                    if (!used_numbers[num] && ((num % 2 == 1) == want_odd)) {
                        moves.emplace_back(r, c, num);
                    }
                }
            }
        }
    }
    return moves;
}

// ==================== NumericalXOMinimaxPlayer ====================

NumericalXOMinimaxPlayer::NumericalXOMinimaxPlayer(std::string name, int symbol)
    : bgf::Player<int>(std::move(name), symbol, bgf::PlayerType::AI) {
}

int NumericalXOMinimaxPlayer::opponent_symbol() const {
    return (this->symbol % 2 == 1) ? 2 : 1;
}

int NumericalXOMinimaxPlayer::minimax(bgf::Board<int>& sim_board, int depth, int alpha, int beta, bool is_maximizing) const {
    bgf::Player<int> self_probe(this->name, this->symbol, bgf::PlayerType::AI);

    if (sim_board.is_win(self_probe)) {
        return is_maximizing ? (depth - 100) : (100 - depth);
    }
    if (sim_board.is_draw(self_probe) || depth >= 5) {
        return 0;
    }

    int turn_symbol = is_maximizing ? this->symbol : opponent_symbol();
    int best_score = is_maximizing
        ? std::numeric_limits<int>::min()
        : std::numeric_limits<int>::max();

    for (const auto& move : sim_board.get_valid_moves(turn_symbol)) {
        sim_board.update_board(move);
        int score = minimax(sim_board, depth + 1, alpha, beta, !is_maximizing);
        sim_board.undo_move(move);

        if (is_maximizing) {
            best_score = std::max(best_score, score);
            alpha = std::max(alpha, best_score);
        }
        else {
            best_score = std::min(best_score, score);
            beta = std::min(beta, best_score);
        }

        if (beta <= alpha) {
            break;
        }
    }

    return best_score;
}

std::optional<bgf::Move<int>> NumericalXOMinimaxPlayer::choose_move() {
    const bgf::Board<int>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<int>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<int>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<int>> best_move = std::nullopt;

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, std::numeric_limits<int>::min(), std::numeric_limits<int>::max(), false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

// ==================== NumericalXOConsoleUI ====================

NumericalXOConsoleUI::NumericalXOConsoleUI()
    : bgf::ConsoleUI<int>(3) {
}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalXOConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, int parity_symbol) -> std::shared_ptr<bgf::Player<int>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<int>>(name, parity_symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<NumericalXOMinimaxPlayer>(name, parity_symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<int>>(name, parity_symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player 1 (Odd: 1,3,5,7,9)", 1),
        create_player("Player 2 (Even: 2,4,6,8)", 2)
    };
}

std::optional<bgf::Move<int>> NumericalXOConsoleUI::get_human_move(const bgf::Player<int>& player) {
    int x, y, num;
    std::string parity_hint = (player.get_symbol() % 2 == 1) ? "odd: 1,3,5,7,9" : "even: 2,4,6,8";

    std::cout << "\n" << player.get_name() << " (" << parity_hint
              << "), enter row (0-2), col (0-2), and number: ";

    while (!(std::cin >> x >> y >> num)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter row, col, and number: ";
    }

    return bgf::Move<int>(x, y, num);
}