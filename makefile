CPP=g++ --std=c++11 -Wall


main : main.o piece.o operateurdeplacement.o piececoncrete.o pieceoperateur.o
	$(CPP) -o main main.o piece.o operateurdeplacement.o piececoncrete.o pieceoperateur.o 

main.o : main.cpp 
	$(CPP) -c main.cpp 


piece.o : piece.hpp piece.cpp 
	$(CPP) -c piece.cpp 

operateurdeplacement.o : operateurdeplacement.hpp operateurdeplacement.cpp 
	$(CPP) -c operateurdeplacement.cpp 

piececoncrete.o : piececoncrete.hpp piececoncrete.cpp 
	$(CPP) -c piececoncrete.cpp 

pieceoperateur.o : pieceoperateur.hpp pieceoperateur.cpp 
	$(CPP) -c pieceoperateur.cpp 

clean : 
	rm *.o main






