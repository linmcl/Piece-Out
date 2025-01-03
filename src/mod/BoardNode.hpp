#ifndef _PLATEAUNODE
#define _PLATEAUNODE
#include "Node.hpp"
#include "Board.hpp"
#include <iostream>
#include <vector>
class BoardNode : public Node<Board>
{
private:
public:
    BoardNode(const Board &value, Node<Board> *parentNode = nullptr);
    static bool has_min_depth(const Board &, const int minDepth, const bool withUndo = false);
    static std::pair<bool, std::vector<Coordinate>> DijkstraSoluce(const Board &, const int maxDepth = -1, const bool withUndo = false);
};

#endif