#ifndef _COORDINATE
#define _COORDINATE

#include <iostream>
#include <ostream>
#include <utility>
#include <vector>

class Coordinate
{
private:
  std::pair<int, int> coord;

public:
  // Differents constructeurs
  Coordinate(std::pair<int, int>);
  Coordinate(int, int);
  Coordinate(const Coordinate &);

  // getteur et setteur
  int getX() const;
  int getY() const;
  void setX(int);
  void setY(int);

  // surcharge des operateur
  friend std::ostream &operator<<(std::ostream &, const Coordinate &);
  friend Coordinate operator+(const Coordinate &, const Coordinate &);
  friend bool operator==(const Coordinate &, const Coordinate &);
  friend Coordinate operator-(const Coordinate &, const Coordinate &);
  friend void operator+=(Coordinate &, const Coordinate &);
  friend void operator-=(Coordinate &, const Coordinate &);
  friend Coordinate operator*(const Coordinate &, const Coordinate &);
  bool operator<(const Coordinate &) const;
  bool operator>(const Coordinate &) const;
  bool operator>=(const Coordinate &) const;
  bool operator<=(const Coordinate &) const;

  // Differentes fonction de manipulation de Coordinate
  void plus(int, int);
  void moins(int, int);

  std::string to_string() const;

  static void pp_coordinates(const std::vector<Coordinate> &);
};

#endif
