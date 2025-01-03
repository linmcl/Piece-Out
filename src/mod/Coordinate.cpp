
#include "Coordinate.hpp"

using namespace std;

Coordinate::Coordinate(pair<int, int> p) : coord(p) {}

Coordinate::Coordinate(int x, int y) : coord(x, y) {}

Coordinate::Coordinate(const Coordinate &c) : coord(c.coord.first, c.coord.second) {}

int Coordinate::getX() const { return coord.first; }

int Coordinate::getY() const { return coord.second; }

void Coordinate::setX(int x) { coord.first = x; }

void Coordinate::setY(int y) { coord.second = y; }

ostream &operator<<(ostream &os, const Coordinate &coordinate)
{
  os << "Coordinate : { x = " << coordinate.getX() << "; y = "
     << coordinate.getY() << " }";
  return os;
}

bool operator==(const Coordinate &a, const Coordinate &b)
{
  return a.getX() == b.getX() && a.getY() == b.getY();
}

Coordinate operator+(const Coordinate &a, const Coordinate &b)
{
  return Coordinate{a.getX() + b.getX(), a.getY() + b.getY()};
}

Coordinate operator-(const Coordinate &a, const Coordinate &b)
{
  return Coordinate{a.getX() - b.getX(), a.getY() - b.getY()};
}

Coordinate operator*(const Coordinate &a, const Coordinate &b)
{
  return Coordinate{a.getX() * b.getX(), a.getY() * b.getY()};
}

void operator+=(Coordinate &a, const Coordinate &b)
{
  a.setX(a.getX() + b.getX());
  a.setY(a.getY() + b.getY());
}

void operator-=(Coordinate &a, const Coordinate &b)
{
  a.setX(a.getX() - b.getX());
  a.setY(a.getY() - b.getY());
}
bool Coordinate::operator<(const Coordinate &c) const
{
  if (getX() < c.getX() || (getX() == c.getX() && getY() < c.getY()))
    return true;
  return false;
}
bool Coordinate::operator>(const Coordinate &c) const
{
  if (getX() > c.getX() || (getX() == c.getX() && getY() > c.getY()))
    return true;
  return false;
}
bool Coordinate::operator>=(const Coordinate &c) const
{
  return *this == c || *this > c;
}
bool Coordinate::operator<=(const Coordinate &c) const
{
  return *this == c || *this < c;
}

void Coordinate::plus(int x, int y)
{
  setX(getX() + x);
  setY(getY() + y);
}

void Coordinate::moins(int x, int y)
{
  setX(getX() - x);
  setY(getY() - y);
}

std::string Coordinate::to_string() const
{
  return "(" + std::to_string(coord.first) + "," + std::to_string(coord.second) + ")";
}

void Coordinate::pp_coordinates(const std::vector<Coordinate> &coordinates)
{
  for (const Coordinate &c : coordinates)
  {
    std::cout << c << std::endl;
  }
}
