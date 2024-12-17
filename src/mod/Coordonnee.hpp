#ifndef _COORDONNEE
#define _COORDONNEE

#include <iostream>
#include <ostream>
#include <utility>
#include <vector>

class Coordonnee
{
private:
  std::pair<int, int> coord;

public:
  // Differents constructeurs
  Coordonnee(std::pair<int, int>);
  Coordonnee(int, int);
  Coordonnee(const Coordonnee &);

  // getteur et setteur
  int getX() const;
  int getY() const;
  void setX(int);
  void setY(int);

  // surcharge des operateur
  friend std::ostream &operator<<(std::ostream &, const Coordonnee &);
  friend Coordonnee operator+(const Coordonnee &, const Coordonnee &);
  friend bool operator==(const Coordonnee &, const Coordonnee &);
  friend Coordonnee operator-(const Coordonnee &, const Coordonnee &);
  friend void operator+=(Coordonnee &, const Coordonnee &);
  friend void operator-=(Coordonnee &, const Coordonnee &);
  friend Coordonnee operator*(const Coordonnee &, const Coordonnee &);
  bool operator<(const Coordonnee &) const;
  bool operator>(const Coordonnee &) const;
  bool operator>=(const Coordonnee &) const;
  bool operator<=(const Coordonnee &) const;

  // Differentes fonction de manipulation de coordonnee
  void plus(int, int);
  void moins(int, int);

  std::string to_string() const;

  static void pp_coordinates(const std::vector<Coordonnee> &);
};

#endif
