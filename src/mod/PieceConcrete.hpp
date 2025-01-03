#ifndef _PIECECONCRETE
#define _PIECECONCRETE

#include <initializer_list>
#include <iostream>
#include <vector>
#include "Coordinate.hpp"
#include "OrientationSymetrie.hpp"
#include "Piece.hpp"
#include "Color.hpp"

class PieceConcrete : public Piece
{
private:
	std::vector<Coordinate> coordinates;
	Color col;

public:
	const static int BLOCK_SIZE = 3;

	~PieceConcrete();

	const std::vector<Coordinate> &getCoordinates() const;

	virtual bool is_equivalent(const Piece &p) const;
	std::string to_string_concrete() const;

	virtual Piece *clone() const;

private:
	PieceConcrete(std::initializer_list<Coordinate> liste);
	PieceConcrete();
	PieceConcrete(const PieceConcrete &);

	void addCoord(const Coordinate& coord);
	void addCoords(std::initializer_list<Coordinate> liste);
	void setColor(const Color& c);
	virtual Color getColor() const;

	bool trigger(const Coordinate &coord, Piece &origin);
	void accept(const PieceOperateur &v);

	PieceConcrete &operator=(const PieceConcrete &) = delete;

	/* friends */
	friend class PieceOperateur;
	friend class PieceBuilder;

	friend class testPieceOperateur;
	friend class testPieceConcrete;
	friend class testBoard;
};

#endif
