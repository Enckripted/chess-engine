#include "piece_list.hpp"

#include <cassert>
#include <iostream>

void PieceList::AddPiece(Space space)
{
    // std::cout << _map[space.ind()] << " " << space.ToString() << std::endl;
    assert(_map[space.ind()] == 0);

    _spaces.push_back(space);
    _map[space.ind()] = _spaces.size();
}

bool PieceList::RemovePieceAt(Space space)
{
    assert(_spaces.size() > 0);

    auto ind = _map[space.ind()] - 1;
    if (ind == -1)
        return false;

    // std::cout << _map[space.ind()] << " " << _spaces[ind].ToString() << " " << _spaces.size() << std::endl;
    _map[_spaces[_spaces.size() - 1].ind()] = _map[space.ind()];
    _map[space.ind()] = 0;
    // std::cout << _map[space.ind()] << " " << _map[_spaces[_spaces.size() - 1].ind()] << " " << _spaces.size() << std::endl;
    std::swap(_spaces[ind], _spaces[_spaces.size() - 1]);
    // std::cout << _map[space.ind()] << " " << _spaces[ind].ToString() << " " << _spaces.size() << std::endl;

    _spaces.pop_back();
    return true;
}

void PieceList::MovePiece(Space start, Space end)
{
    assert(_map[start.ind()] > 0 && _map[end.ind()] == 0);

    _spaces[_map[start.ind()] - 1] = end;
    std::swap(_map[start.ind()], _map[end.ind()]); // but _map[end.ind()] should equal 0
}