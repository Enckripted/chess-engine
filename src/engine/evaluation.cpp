#include "evaluation.hpp"

#include "../game/piece.hpp"
#include <iostream>

namespace
{
    int GetMaterialValueOfPiece(Piece piece)
    {
        int val = 0;
        switch (piece.type())
        {
        case PieceType::Pawn:
            val = 1;
            break;
        case PieceType::Bishop:
            val = 3;
            break;
        case PieceType::Knight:
            val = 3;
            break;
        case PieceType::Rook:
            val = 5;
            break;
        case PieceType::Queen:
            val = 8;
            break;
        }

        return val * (piece.color() == PieceColor::White ? 1 : -1);
    }
}

float Engine::EvalulateBoard(Board &board)
{
    int material = 0;
    for (int i = 0; i < 64; i++)
    {
        if (board.IsSpaceEmpty(Space(i)))
            continue;
        material += GetMaterialValueOfPiece(board.PieceOnSpace(Space(i)));
    }

    float eval = material;
    return eval;
}