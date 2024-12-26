#ifndef _PIECECONCRETE
#define _PIECECONCRETE

#include <initializer_list>
#include <iostream>
#include <vector>
#include "Coordonnee.hpp"
#include "OrientationSymetrie.hpp"
#include "Piece.hpp"
#include "Couleurs.hpp"

class PieceConcrete : public Piece
{
private:
	std::vector<Coordonnee> coordinates;
	Couleur col;

public:
	const static int BLOCK_SIZE = 3;

	~PieceConcrete();

	const std::vector<Coordonnee> &getCoordinates() const;

	virtual bool is_equivalent(const Piece &p) const;
	std::string to_string_concrete() const;

	virtual Piece *clone() const;

private:
	PieceConcrete(std::initializer_list<Coordonnee> liste);
	PieceConcrete();
	PieceConcrete(const PieceConcrete &);

	void addCoord(const Coordonnee& coord);
	void addCoords(std::initializer_list<Coordonnee> liste);
	void setCouleur(const Couleur& c);
	virtual Couleur getCouleur() const;

	bool trigger(const Coordonnee &coord, Piece &origin);
	void accept(const PieceOperateur &v);

	PieceConcrete &operator=(const PieceConcrete &) = delete;

	/* friends */
	friend class PieceOperateur;
	friend class PieceBuilder;

	friend class testPieceOperateur;
	friend class testPieceConcrete;
	friend class testPlateau;
};

#endif
