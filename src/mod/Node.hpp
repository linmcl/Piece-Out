#ifndef _NODE
#define _NODE

#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <functional>

// Définition d'un nœud générique
template <typename T>
struct Node
{
public :
    T data;                          // Donnée contenue dans le nœud
    std::vector<Node<T> *> children; // Liste des enfants
    Node<T> *parent = nullptr;       // Pointeur vers le parent

    // Constructeur
    Node(const T &value, Node<T> *parentNode = nullptr);
    Node(const Node<T> &) = delete;
    virtual ~Node();

    // Ajout d'un enfant
    bool addChild(const T &value);

    bool addChild(Node<T> *value);

    // Parcours préfixe (Pre-order)
    void preOrderTraversal() const;

    // Parcours suffixe (Post-order)
    void postOrderTraversal() const;

    // Parcours en largeur (Breadth-First)
    void breadthFirstTraversal() const;

    // Recherche d'une valeur dans l'arbre
    bool find(const T &value) const;

    // Ajout d'un enfant avec vérification
    bool addChildIfNoAncestorEqual(const T &value);

    bool addChildIfNoAncestorEqual(Node<T> *value);

    // Vérifie si un ancêtre a une donnée égale
    bool hasAncestorEqual(const T &value) const;

    // recherche BFS
    const Node<T> *breadthFirstSearch(std::function<bool(const T &)> predicate) const;

    // Affichage pour débogage
    void print() const;
};

#include "Node.tpp" // Fichier contenant les implémentations des templates

#endif
