#ifndef _MODEL
#define _MODEL

#include "Plateau.hpp"
#include "PlateauFactory.hpp"
#include "Coordonnee.hpp"

class Model{
private:
  Plateau* plateau;

public:
  Model(int i);
  Model();
  ~Model();
  Plateau* getPlateau();
  void useFactory(int i);
  bool triggerBoard(const Coordonnee& c);
  std::array<std::array<std::string, Plateau::ROW_SIZE>, Plateau::COL_SIZE> get_map_concrete();
  std::array<std::array<std::string, Plateau::ROW_SIZE>, Plateau::COL_SIZE> get_map_operateur();
  std::array<std::array<std::string, Plateau::ROW_SIZE>, Plateau::COL_SIZE> get_map_soluce();
  std::array<std::array<bool, Plateau::ROW_SIZE>, Plateau::COL_SIZE> get_unblocked();
  
  
};

#endif
