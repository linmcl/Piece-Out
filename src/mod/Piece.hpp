#ifndef _PIECE
#define _PIECE

#include <utility>
#include <vector>
#include "Coordonnee.hpp"
#include "OrientationDeplacement.hpp"
#include "OrientationRotation.hpp"
#include "OrientationSymetrie.hpp"
#include "Couleurs.hpp"

class PieceOperateur;

class Piece
{
public:
	Piece() = default;
	virtual ~Piece();
	Piece(const Piece &) = delete;

	bool trigger(const Coordonnee &coord);

	virtual const std::vector<Coordonnee> &getCoordinates() const = 0;
	virtual Couleur getCouleur() const = 0;

	virtual bool is_equivalent(const Piece &p) const = 0;
	virtual std::string to_string_concrete() const = 0;

	virtual Piece *clone() const = 0;
	friend std::ostream &operator<<(std::ostream &out, const Piece &);

private:
	virtual bool trigger(const Coordonnee &coord, Piece &origin) = 0;
	virtual void accept(const PieceOperateur &v) = 0;

	/* two Piece are equals if theire concrete coordinate are the same*/
	friend bool operator==(const Piece &, const Piece &);
	friend bool operator!=(const Piece &, const Piece &);

	friend class PieceOperateur;
	friend class OperateurSymetrie;
	friend class OperateurDeplacement;
	friend class OperateurRotation;
};

#endif
