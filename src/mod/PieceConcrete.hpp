#ifndef _PIECECONCRETE
#define _PIECECONCRETE

#include <initializer_list>
#include <iostream>
#include <vector>
#include "Coordonnee.hpp"
#include "OrientationSymetrie.hpp"
#include "Piece.hpp"
#include "Couleurs.hpp"

class PieceConcrete : public Piece {
private:
  std::vector<Coordonnee> coordinates;
  Couleur col;
public:
  const static int size_block = 3;
	/* fonctions Initialisation Destructeur */

	PieceConcrete(std::initializer_list<Coordonnee> liste);
    PieceConcrete();
    ~PieceConcrete();
	PieceConcrete(const PieceConcrete&);

	/* fonctions */

    const std::vector<Coordonnee>& getCoordinates() const;
    void addCoord(Coordonnee coord);
    void addCoords(std::initializer_list<Coordonnee> liste);

    void setCouleur(Couleur c);
    virtual Couleur getCouleur()const;

	bool trigger(const Coordonnee& coord, Piece &origin);
	void accept(const PieceOperateur & v);
	virtual bool is_equivalent(const Piece& p)const;


	std::string to_string_concrete()const; 

	virtual Piece* clone() const;

	/* friends */
	friend class PieceOperateur; 
	PieceConcrete& operator=(const PieceConcrete&) = delete ; 
};

#endif
