#include "search.hpp"

#include <iostream>

#include "move_generator.hpp"
#include "evaluation.hpp"
#include "../game/game_result.hpp"

const int INF = 1000000;

// TODO: maybe EvaluateBoard will return an eval type with centipawns and distance to mate
namespace
{
    float Negamax(Board &board, Move &move, int depth)
    {
        int turnMult = (board.current_turn() == PieceColor::White ? 1 : -1);

        // negamax requires an evaluation relative to the side to move
        // since black is negative we just multiply by negative number
        if (depth == 0)
            return Engine::EvalulateBoard(board);

        board.ApplyMove(move);

        auto moves = MoveGenerator::GenerateLegalMoves(board);
        if (moves.size() == 0)
        { // the game is now over, return edge case evaluations
            board.UnapplyMove();
            switch (GameResultEvaluator::EvaluateBoard(board))
            {
            case GameResult::WinWhite:
                return INF;
            case GameResult::WinBlack:
                return -INF;
            case GameResult::Draw:
                return 0.0f;
            default:
                return 0.0f; // TODO: raise error here instead
            }
        }

        float best = -INF;
        for (auto move : moves)
        {
            auto eval = Negamax(board, move, depth - 1) * -turnMult;
            best = std::max(best, eval);
        }

        board.UnapplyMove();
        return best;
    }

    Move NegamaxRoot(Board &board, int depth)
    {
        int turnMult = (board.current_turn() == PieceColor::White ? 1 : -1);

        auto moves = MoveGenerator::GenerateLegalMoves(board);

        // we expect this function wont be called on a finished game board
        assert(moves.size() != 0);

        float best = -INF;
        Move selected = moves[0];
        for (auto move : moves)
        {
            board.ApplyMove(move);

            auto eval = Negamax(board, move, depth - 1) * -turnMult;
            if (eval > best)
            {
                best = eval;
                selected = move;
            }

            board.UnapplyMove();
        }
        std::cout << "bot eval: " << best * turnMult << std::endl;
        return selected;
    }
}

Move Engine::SearchForBestMove(Board &board, int depth)
{
    return NegamaxRoot(board, depth);
}