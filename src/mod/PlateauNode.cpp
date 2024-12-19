#include "PlateauNode.hpp"
#include <iostream>
#include <tuple>
#include <vector>

PlateauNode::PlateauNode(const Plateau &value, Node<Plateau> *parentNode) : Node<Plateau>(value, parentNode) {};

std::pair<bool, std::vector<Coordonnee>> PlateauNode::breadthFirstSearchSoluce(const Plateau &rootValue, const int maxDepth, bool withUndo)
{
    PlateauNode *root = new PlateauNode{rootValue}; // Crée la racine
    std::queue<std::tuple<PlateauNode *, int, std::vector<Coordonnee>>> queue;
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
    return std::make_pair(false, std::vector<Coordonnee>{});
}

std::pair<bool, std::vector<Coordonnee>> PlateauNode::randomSearchSoluce(const Plateau &rootValue, const bool withUndo)
{
    PlateauNode *root = new PlateauNode{rootValue}; // Crée la racine
    PlateauNode *currentNode{root};
    std::vector<Coordonnee> path{};
    int act_length = 0;
    while (act_length < 50)
    {
        //  std::cout << currentNode->data << std::endl;
        if (currentNode->data.is_win())
        {
            //     std::cout << "wow" << std::endl;
            delete root;
            return std::make_pair(true, path);
        };
        std::vector<std::pair<Plateau, Coordonnee>> children{}; //
        for (const Piece *p : currentNode->data.pieces)
        {
            std::vector<std::pair<Coordonnee, std::string>> vect_ope{};
            const PieceOperateur *ptr = dynamic_cast<const PieceOperateur *>(p);
            if (ptr != nullptr)
            {
                ptr->get_all_operator(vect_ope);
                for (std::pair<Coordonnee, std::string> &p : vect_ope)
                {
                    Plateau tmp{currentNode->data};
                    if (tmp.trigger(p.first))
                    {
                        //  std::cout << tmp << std::endl;
                        if (tmp.is_win())
                        {
                            path.push_back(p.first);
                            delete root;
                            return std::make_pair(true, path);
                        }
                        children.push_back({tmp, p.first});
                    }
                }
            }
        }

        // ajout du undo si il existe
        if (withUndo && currentNode->data.history.empty())
        {
            Plateau tmp(currentNode->data);
            tmp.undo();
            children.push_back({tmp, {-1, -1}});
        }
        if (children.empty())
        {
            break;
        }
        // chosiir le prochain chemin :
        int random = std::rand() % children.size();

        PlateauNode *childNode = new PlateauNode{children[random].first, currentNode};
        if (currentNode->addChildIfNoAncestorEqual(childNode))
        {

            path.push_back(children[random].second);
            //   std::cout << "?? " << path.back().to_string() << std::endl;

            currentNode = childNode;
        }
        else
        {
            delete childNode;
        }

        act_length++;
    }
    delete root;
    return std::make_pair(false, path);
}

std::pair<bool, std::vector<Coordonnee>> PlateauNode::probabilitySearchSoluce(const Plateau &rootValue, const bool withUndo, const int max_iteration)
{
    std::pair<bool, std::vector<Coordonnee>> bestSoluce{false, {}};
    for (int i = 0; i < max_iteration; i++)
    {
        //  std::cout << "iter : " << i << std::endl;
        std::pair<bool, std::vector<Coordonnee>> tmp{randomSearchSoluce(rootValue, false)};
        // std::cout << tmp.second.size()<<std::endl;
        if ((tmp.first && bestSoluce.first && tmp.second.size() < bestSoluce.second.size()) || ((bestSoluce.first == false) && (tmp.first == true)))
        {
            //    std::cout << "win" << std::endl;
            bestSoluce = tmp;
        }
    }
    return bestSoluce;
}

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
