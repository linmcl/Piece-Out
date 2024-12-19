#ifndef _NODE_TPP
#define _NODE_TPP

#include "Node.hpp"

template <typename T>
Node<T>::Node(const T &value, Node<T> *parentNode)
    : data(value), parent(parentNode) {}

template <typename T>
Node<T>::~Node()
{
    for (size_t i = 0; i < children.size(); i++)
    {
        delete children[i];
    }
    children.clear();
}

// Ajout d'un enfant au nœud
template <typename T>
void Node<T>::addChild(const T &value)
{
    children.emplace_back(new Node<T>{value, this});
}

template <typename T>
bool Node<T>::addChild( Node<T> *value)
{
    children.emplace_back(value);
    return true; 
}



// Parcours préfixe (Pre-order)
template <typename T>
void Node<T>::preOrderTraversal() const
{
    std::cout << data << " ";
    for (const auto child : children)
    {
        child->preOrderTraversal();
    }
}

// Parcours suffixe (Post-order)
template <typename T>
void Node<T>::postOrderTraversal() const
{
    for (const auto &child : children)
    {
        child->postOrderTraversal();
    }
    std::cout << data << " ";
}

// Parcours en largeur (Breadth-First)
template <typename T>
void Node<T>::breadthFirstTraversal() const
{
    std::queue<const Node<T> *> q;
    q.push(this);

    while (!q.empty())
    {
        const Node<T> *current = q.front();
        q.pop();

        std::cout << current->data << " ";
        for (const auto child : current->children)
        {
            q.push(child);
        }
    }
}

// Recherche d'une valeur dans l'arbre
template <typename T>
bool Node<T>::find(const T &value) const
{
    if (data == value)
    {
        return true;
    }

    for (const auto child : children)
    {
        if (child->find(value))
        {
            return true;
        }
    }

    return false;
}

template <typename T>
const Node<T> *Node<T>::breadthFirstSearch(std::function<bool(const T &)> predicate) const
{
    std::queue<const Node<T> *> queue;
    queue.push(this); // Ajouter la racine à la file

    while (!queue.empty())
    {
        const Node<T> *current = queue.front();
        queue.pop();

        // Vérifier si la condition est remplie pour le nœud courant
        if (predicate(current->data))
        {
            return current; // Retourner le nœud correspondant
        }

        // Ajouter les enfants à la file
        for (const auto &child : current->children)
        {
            queue.push(child);
        }
    }

    // Aucun nœud ne correspond
    return nullptr;
}

template <typename T>
bool Node<T>::hasAncestorEqual(const T &value) const
{
    const Node<T> *current = this;
    while (current)
    {
  //      std::cout << current->data << " "<< value<< " "<< (current->data==value) << std::endl;
        if (current->data == value)
        {   
            return true; // Un ancêtre égal a été trouvé
        }
        current = current->parent; // Remonter à l'ancêtre
    }
    return false; // Aucun ancêtre égal trouvé
}

template <typename T>
bool Node<T>::addChildIfNoAncestorEqual(const  T &value)
{
    if (!hasAncestorEqual(value))
    {
        addChild(value); // Ajouter l'enfant si aucun ancêtre égal
        return true;
    }
    return false; // L'enfant n'est pas ajouté car un ancêtre égal existe
}


template <typename T>
bool Node<T>::addChildIfNoAncestorEqual(  Node<T>*value)
{
    if (!hasAncestorEqual(value->data))
    {
        addChild(value); // Ajouter l'enfant si aucun ancêtre égal
        return true;
    }
    return false; // L'enfant n'est pas ajouté car un ancêtre égal existe
}

// Affichage pour débogage
template <typename T>
void Node<T>::print() const
{
    std::cout << "Node(" << data << "): [";
    for (size_t i = 0; i < children.size(); ++i)
    {
        std::cout << children[i]->data;
        if (i < children.size() - 1)
        {
            std::cout << ", ";
        }
    }
    std::cout << "]\n";
    for (const auto &child : children)
    {
        child->print();
    }
}

template <typename T>
Node<T>* createTree(
    const T &rootValue,
    const std::function<std::vector<T>(const T &)> &etChildrenFunc,const int maxDepth)
{
    Node<T>* root =new  Node<T>{rootValue}; // Crée la racine
    std::queue<std::pair<Node<T>*,int>> queue;
    queue.push({root,1});

    while (!queue.empty())
    {
        std::pair<Node<T>*,int> currentNode = queue.front();
        if(currentNode.second >= maxDepth){
            return root ; 
        }
        queue.pop();
        // Obtenir les enfants pour la donnée actuelle
        std::vector<T> children = getChildrenFunc(currentNode.first->data);
        // Créer et attacher les enfants
        for ( T& childValue : children)
        {
            Node<T>* childNode = new Node<T>{childValue,currentNode.first};            
            if(currentNode.first->addChildIfNoAncestorEqual(childNode) ){
                queue.push({childNode,currentNode.second+1});
            }
            else{
                delete childNode; 
            //    std::cout << "wow delete ??? "<<std::endl; 
            }
        }
    }

    return root;
}
#endif
