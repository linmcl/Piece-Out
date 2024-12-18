#ifndef _PLATEAUNODE
#define _PLATEAUNODE
#include "Node.hpp"
#include "Plateau.hpp"
#include <iostream>
#include <vector>
class PlateauNode : public Node<Plateau>
{
private:
public:
    PlateauNode(const Plateau &value, Node<Plateau> *parentNode = nullptr);
    static std::pair<bool, std::vector<Coordonnee>> breadthFirstSearchSoluce(const Plateau &, const int maxDepth = -1, const bool withUndo = false);
    static bool has_min_depth(const Plateau &, const int minDepth, const bool withUndo = false);
    static std::pair<bool, std::vector<Coordonnee>> randomSearchSoluce(const Plateau &rootValue, const bool withUndo);
    static std::pair<bool, std::vector<Coordonnee>> probabilitySearchSoluce(const Plateau &rootValue, const bool withUndo, const int max_iteration);
    static std::pair<bool, std::vector<Coordonnee>> DijkstraSoluce(const Plateau &, const int maxDepth = -1, const bool withUndo = false);
};

#endif