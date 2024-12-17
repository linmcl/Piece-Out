
#include "Coordonnee.hpp"

using namespace std;

Coordonnee::Coordonnee(pair<int, int> p) : coord(p) {}

Coordonnee::Coordonnee(int x, int y) : coord(x, y) {}

Coordonnee::Coordonnee(const Coordonnee &c) : coord(c.coord.first, c.coord.second) {}

int Coordonnee::getX() const { return coord.first; }

int Coordonnee::getY() const { return coord.second; }

void Coordonnee::setX(int x) { coord.first = x; }

void Coordonnee::setY(int y) { coord.second = y; }

ostream &operator<<(ostream &os, const Coordonnee &coordonne)
{
  os << "Coordonne : { x = " << coordonne.getX() << "; y = "
     << coordonne.getY() << " }";
  return os;
}

bool operator==(const Coordonnee &a, const Coordonnee &b)
{
  return a.getX() == b.getX() && a.getY() == b.getY();
}

Coordonnee operator+(const Coordonnee &a, const Coordonnee &b)
{
  return Coordonnee{a.getX() + b.getX(), a.getY() + b.getY()};
}

Coordonnee operator-(const Coordonnee &a, const Coordonnee &b)
{
  return Coordonnee{a.getX() - b.getX(), a.getY() - b.getY()};
}

Coordonnee operator*(const Coordonnee &a, const Coordonnee &b)
{
  return Coordonnee{a.getX() * b.getX(), a.getY() * b.getY()};
}

void operator+=(Coordonnee &a, const Coordonnee &b)
{
  a.setX(a.getX() + b.getX());
  a.setY(a.getY() + b.getY());
}

void operator-=(Coordonnee &a, const Coordonnee &b)
{
  a.setX(a.getX() - b.getX());
  a.setY(a.getY() - b.getY());
}
bool Coordonnee::operator<(const Coordonnee &c) const
{
  if (getX() < c.getX() || (getX() == c.getX() && getY() < c.getY()))
    return true;
  return false;
}
bool Coordonnee::operator>(const Coordonnee &c) const
{
  if (getX() > c.getX() || (getX() == c.getX() && getY() > c.getY()))
    return true;
  return false;
}
bool Coordonnee::operator>=(const Coordonnee &c) const
{
  return *this == c || *this > c;
}
bool Coordonnee::operator<=(const Coordonnee &c) const
{
  return *this == c || *this < c;
}

void Coordonnee::plus(int x, int y)
{
  setX(getX() + x);
  setY(getY() + y);
}

void Coordonnee::moins(int x, int y)
{
  setX(getX() - x);
  setY(getY() - y);
}

std::string Coordonnee::to_string() const
{
  return "(" + std::to_string(coord.first) + "," + std::to_string(coord.second) + ")";
}

void Coordonnee::pp_coordinates(const std::vector<Coordonnee> &coordinates)
{
  for (const Coordonnee &c : coordinates)
  {
    std::cout << c << std::endl;
  }
}
