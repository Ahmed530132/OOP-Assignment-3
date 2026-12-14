#pragma once
#include "BoardGame_Framework.h"
#include <limits>
#include <type_traits>
#include <cstdlib>

// A reusable rule-aware tactical AI. It simulates legal moves on board copies,
// takes immediate wins, prevents immediate losses, then prefers central cells.
template<class T>
class TacticalAIPlayer : public bgf::Player<T> {
public:
    TacticalAIPlayer(std::string name, T symbol)
        : bgf::Player<T>(std::move(name), symbol, bgf::PlayerType::AI) {}

    std::optional<bgf::Move<T>> choose_move() override {
        const auto* original = this->get_board_ptr();
        if (!original) return std::nullopt;
        auto moves = original->get_valid_moves(this->symbol);
        if (moves.empty()) return std::nullopt;
        const T opponent = opponent_symbol();
        int bestScore = std::numeric_limits<int>::min();
        std::optional<bgf::Move<T>> best;
        for (const auto& move : moves) {
            auto after = original->clone();
            if (!after || !after->update_board(move)) continue;
            bgf::Player<T> self("AI", this->symbol, bgf::PlayerType::AI);
            bgf::Player<T> other("Opponent", opponent, bgf::PlayerType::AI);
            int score = 0;
            if (after->is_win(self)) score += 100000;
            if (after->is_lose(self)) score -= 100000;
            if (after->is_win(other)) score -= 100000;
            if (!after->is_win(self) && !after->is_lose(self) && !after->is_draw(self)) {
                auto replies = after->get_valid_moves(opponent);
                for (const auto& reply : replies) {
                    auto response = after->clone();
                    if (response && response->update_board(reply) && response->is_win(other)) {
                        score -= 5000;
                        break;
                    }
                }
            }
            const int rows = original->get_rows(), cols = original->get_columns();
            score -= std::abs(move.get_x() - rows / 2) + std::abs(move.get_y() - cols / 2);
            if (score > bestScore) { bestScore = score; best = move; }
        }
        return best ? best : std::optional<bgf::Move<T>>(moves.front());
    }
private:
    T opponent_symbol() const {
        if constexpr (std::is_same_v<T, char>) return this->symbol == 'X' ? 'O' : 'X';
        else return this->symbol == 1 ? 2 : 1;
    }
};
