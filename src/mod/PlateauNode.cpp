#include "PlateauNode.hpp"
#include <iostream>
#include <tuple>
#include <vector>

PlateauNode::PlateauNode(const Plateau &value, Node<Plateau> *parentNode) : Node<Plateau>(value, parentNode) {};

std::pair<bool, std::vector<Coordonnee>> PlateauNode::DijkstraSoluce(const Plateau &rootValue, const int maxDepth, const bool withUndo)
{
    if (rootValue.is_win())
    {
        return std::make_pair(true, std::vector<Coordonnee>{});
    }

    PlateauNode *root = new PlateauNode{rootValue}; // Crée la racine
    std::queue<std::tuple<PlateauNode *, int, std::vector<Coordonnee>>> queue{};
    std::set<Plateau> visited{};
    queue.push({root, 0, {}});

    while (!queue.empty())
    {
        std::tuple<PlateauNode *, int, std::vector<Coordonnee>> currentNode = queue.front();
        if (std::get<1>(currentNode) >= maxDepth && maxDepth != -1)
        {
            delete root;
            return std::make_pair(false, std::vector<Coordonnee>{});
        }
        queue.pop();
        if (visited.find(std::get<0>(currentNode)->data) == visited.end() || ((std::get<2>(currentNode).size() > 0 && std::get<2>(currentNode).back() == Coordonnee{-1, -1})))
        {
            if (std::get<2>(currentNode).size() > 0 && std::get<2>(currentNode)[std::get<2>(currentNode).size() - 1] == Coordonnee{-1, -1})
            {
            }
            visited.insert(std::get<0>(currentNode)->data);
        }
        else
        {
            continue;
        }
        // Obtenir les enfants pour la donnée actuelle

        std::vector<std::pair<Plateau, Coordonnee>> children{}; //
        for (const Piece *p : std::get<0>(currentNode)->data.pieces)
        {
            std::vector<std::pair<Coordonnee, std::string>> vect_ope{};
            const PieceOperateur *ptr = dynamic_cast<const PieceOperateur *>(p);
            if (ptr != nullptr)
            {
                ptr->get_all_operator(vect_ope);
                for (std::pair<Coordonnee, std::string> &p : vect_ope)
                {
                    Plateau tmp{std::get<0>(currentNode)->data};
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
            Plateau tmp(std::get<0>(currentNode)->data);
            tmp.undo();
            children.push_back({tmp, {-1, -1}});
        }
        // Créer et attacher les enfants
        for (std::pair<Plateau, Coordonnee> &childValue : children)
        {
            PlateauNode *childNode = new PlateauNode{childValue.first, std::get<0>(currentNode)};
            if (std::get<0>(currentNode)->addChild(childNode))
            {
                std::vector<Coordonnee> cp{std::get<2>(currentNode)};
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
    return std::make_pair(false, std::vector<Coordonnee>{});
}

bool PlateauNode::has_min_depth(const Plateau &rootValue, const int minDepth, bool withUndo)
{
    PlateauNode *root = new PlateauNode{rootValue}; // Crée la racine
    std::queue<std::tuple<PlateauNode *, int, std::vector<Coordonnee>>> queue;
    queue.push({root, 0, {}});

    while (!queue.empty())
    {
        std::tuple<PlateauNode *, int, std::vector<Coordonnee>> currentNode = queue.front();
        if (std::get<1>(currentNode) >= minDepth)
        {
            delete root;
            return true;
        }
        queue.pop();
        // Obtenir les enfants pour la donnée actuelle
        std::vector<std::pair<Plateau, Coordonnee>> children{}; //
        for (const Piece *p : std::get<0>(currentNode)->data.pieces)
        {
            std::vector<std::pair<Coordonnee, std::string>> vect_ope{};
            const PieceOperateur *ptr = dynamic_cast<const PieceOperateur *>(p);
            if (ptr != nullptr)
            {
                ptr->get_all_operator(vect_ope);
                for (std::pair<Coordonnee, std::string> &p : vect_ope)
                {
                    Plateau tmp{std::get<0>(currentNode)->data};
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
            Plateau tmp(std::get<0>(currentNode)->data);
            tmp.undo();
            children.push_back({tmp, {-1, -1}});
        }

        // Créer et attacher les enfants
        for (std::pair<Plateau, Coordonnee> &childValue : children)
        {
            PlateauNode *childNode = new PlateauNode{childValue.first, std::get<0>(currentNode)};
            if (std::get<0>(currentNode)->addChildIfNoAncestorEqual(childNode))
            {
                std::vector<Coordonnee> cp{std::get<2>(currentNode)};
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
