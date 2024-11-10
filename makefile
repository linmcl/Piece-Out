CPP=g++ --std=c++11 -Wall


main : main.o piece.o operateurdeplacement.o piececoncrete.o pieceoperateur.o coordonnee.o
	$(CPP) -o main main.o Piece.o  OperateurDeplacement.o PieceConcrete.o PieceOperateur.o Coordonnee.o 

main.o : main.cpp 
	$(CPP) -c main.cpp 


piece.o : Piece.hpp Piece.cpp 
	$(CPP) -c Piece.cpp 

operateurdeplacement.o : OperateurDeplacement.hpp OperateurDeplacement.cpp 
	$(CPP) -c OperateurDeplacement.cpp 

piececoncrete.o : PieceConcrete.hpp PieceConcrete.cpp 
	$(CPP) -c PieceConcrete.cpp 

pieceoperateur.o : PieceOperateur.hpp PieceOperateur.cpp 
	$(CPP) -c PieceOperateur.cpp

coordonnee.o : Coordonnee.hpp Coordonnee.cpp
	$(CPP) -c Coordonnee.cpp


clean : 
	rm *.o main






