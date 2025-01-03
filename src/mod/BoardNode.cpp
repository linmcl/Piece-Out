#include "BoardNode.hpp"
#include <iostream>
#include <tuple>
#include <vector>

BoardNode::BoardNode(const Board &value, Node<Board> *parentNode) : Node<Board>(value, parentNode) {};

std::pair<bool, std::vector<Coordinate>> BoardNode::DijkstraSoluce(const Board &rootValue, const int maxDepth, const bool withUndo)
{
    if (rootValue.is_win())
    {
        return std::make_pair(true, std::vector<Coordinate>{});
    }

    BoardNode *root = new BoardNode{rootValue}; // Crée la racine
    std::queue<std::tuple<BoardNode *, int, std::vector<Coordinate>>> queue{};
    std::set<Board> visited{};
    queue.push({root, 0, {}});

    while (!queue.empty())
    {
        std::tuple<BoardNode *, int, std::vector<Coordinate>> currentNode = queue.front();
        if (std::get<1>(currentNode) >= maxDepth && maxDepth != -1)
        {
            delete root;
            return std::make_pair(false, std::vector<Coordinate>{});
        }
        queue.pop();
        if (visited.find(std::get<0>(currentNode)->data) == visited.end() )
        {
            visited.insert(std::get<0>(currentNode)->data);
        }
        else
        {
            continue;
        }
        // Obtenir les enfants pour la donnée actuelle

        std::vector<std::pair<Board, Coordinate>> children{}; //
        for (const Piece *p : std::get<0>(currentNode)->data.pieces)
        {
            std::vector<std::pair<Coordinate, std::string>> vect_ope{};
            const PieceOperateur *ptr = dynamic_cast<const PieceOperateur *>(p);
            if (ptr != nullptr)
            {
                ptr->get_all_operator(vect_ope);
                for (std::pair<Coordinate, std::string> &p : vect_ope)
                {
                    Board tmp{std::get<0>(currentNode)->data};
                    if (tmp.trigger(p.first))
                    {
                        if (tmp.is_win())
                        {

                            std::get<2>(currentNode).push_back(p.first);
                            delete root;
                            return std::make_pair(true, std::get<2>(currentNode));
                        }
                        children.push_back({tmp, p.first});
                    }
                }
            }
        }
        // ajout du undo si il existe
        if (withUndo && !std::get<0>(currentNode)->data.history.empty())
        {
            Board tmp(std::get<0>(currentNode)->data);
            tmp.undo();
            children.push_back({tmp, {-1, -1}});
        }
        // Créer et attacher les enfants
        for (std::pair<Board, Coordinate> &childValue : children)
        {
            BoardNode *childNode = new BoardNode{childValue.first, std::get<0>(currentNode)};
            if (std::get<0>(currentNode)->addChild(childNode))
            {
                std::vector<Coordinate> cp{std::get<2>(currentNode)};
                cp.push_back(childValue.second);
                queue.push({childNode, std::get<1>(currentNode) + 1, cp});
            }
            else
            {
                delete childNode;
            }
        }
    }
    delete root;
    return std::make_pair(false, std::vector<Coordinate>{});
}

bool BoardNode::has_min_depth(const Board &rootValue, const int minDepth, bool withUndo)
{
    BoardNode *root = new BoardNode{rootValue}; // Crée la racine
    std::queue<std::tuple<BoardNode *, int, std::vector<Coordinate>>> queue;
    queue.push({root, 0, {}});

    while (!queue.empty())
    {
        std::tuple<BoardNode *, int, std::vector<Coordinate>> currentNode = queue.front();
        if (std::get<1>(currentNode) >= minDepth)
        {
            delete root;
            return true;
        }
        queue.pop();
        // Obtenir les enfants pour la donnée actuelle
        std::vector<std::pair<Board, Coordinate>> children{}; //
        for (const Piece *p : std::get<0>(currentNode)->data.pieces)
        {
            std::vector<std::pair<Coordinate, std::string>> vect_ope{};
            const PieceOperateur *ptr = dynamic_cast<const PieceOperateur *>(p);
            if (ptr != nullptr)
            {
                ptr->get_all_operator(vect_ope);
                for (std::pair<Coordinate, std::string> &p : vect_ope)
                {
                    Board tmp{std::get<0>(currentNode)->data};
                    if (tmp.trigger(p.first))
                    {
                        children.push_back({tmp, p.first});
                    }
                }
            }
        }
        // ajout du undo si il existe
        if (withUndo && !std::get<0>(currentNode)->data.history.empty())
        {
            Board tmp(std::get<0>(currentNode)->data);
            tmp.undo();
            children.push_back({tmp, {-1, -1}});
        }

        // Créer et attacher les enfants
        for (std::pair<Board, Coordinate> &childValue : children)
        {
            BoardNode *childNode = new BoardNode{childValue.first, std::get<0>(currentNode)};
            if (std::get<0>(currentNode)->addChildIfNoAncestorEqual(childNode))
            {
                std::vector<Coordinate> cp{std::get<2>(currentNode)};
                cp.push_back(childValue.second);
                queue.push({childNode, std::get<1>(currentNode) + 1, cp});
            }
            else
            {
                delete childNode;
            }
        }
    }
    delete root;
    return false;
}
