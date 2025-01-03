#ifndef _PIECE
#define _PIECE

#include <utility>
#include <vector>
#include "Coordinate.hpp"
#include "OrientationDeplacement.hpp"
#include "OrientationRotation.hpp"
#include "OrientationSymetrie.hpp"
#include "Color.hpp"

class PieceOperateur;

class Piece
{
public:
	Piece() = default;
	virtual ~Piece();
	Piece(const Piece &) = delete;

	bool trigger(const Coordinate &coord);

	virtual const std::vector<Coordinate> &getCoordinates() const = 0;
	virtual Color getColor() const = 0;

	virtual bool is_equivalent(const Piece &p) const = 0;
	virtual std::string to_string_concrete() const = 0;

	virtual Piece *clone() const = 0;
	friend std::ostream &operator<<(std::ostream &out, const Piece &);

private:
	virtual bool trigger(const Coordinate &coord, Piece &origin) = 0;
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
