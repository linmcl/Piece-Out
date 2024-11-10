CPP=g++ --std=c++11 -Wall
OUT_DIR = out
SRC = src
SRC_MOD = $(SRC)/mod
SRC_CONT = $(SRC)/cont
SRC_GUI = $(SRC)/gui
TEST_DIR = test

main :$(OUT_DIR) main.o piece.o operateurdeplacement.o piececoncrete.o pieceoperateur.o coordonnee.o
	$(CPP) -o main $(OUT_DIR)/main.o $(OUT_DIR)/Piece.o  $(OUT_DIR)/OperateurDeplacement.o $(OUT_DIR)/PieceConcrete.o $(OUT_DIR)/PieceOperateur.o $(OUT_DIR)/Coordonnee.o

$(OUT_DIR) :
	@mkdir -p $(OUT_DIR)

main.o : $(SRC)/main.cpp $(OUT_DIR)
	$(CPP) -c $(SRC)/main.cpp -o $(OUT_DIR)/main.o


piece.o : $(SRC_MOD)/Piece.hpp $(SRC_MOD)/Piece.cpp $(OUT_DIR)
	$(CPP) -c $(SRC_MOD)/Piece.cpp -o $(OUT_DIR)/Piece.o

operateurdeplacement.o : $(SRC_MOD)/OperateurDeplacement.hpp $(SRC_MOD)/OperateurDeplacement.cpp $(OUT_DIR)
	$(CPP) -c $(SRC_MOD)/OperateurDeplacement.cpp -o $(OUT_DIR)/OperateurDeplacement.o

piececoncrete.o : $(SRC_MOD)/PieceConcrete.hpp $(SRC_MOD)/PieceConcrete.cpp $(OUT_DIR)
	$(CPP) -c $(SRC_MOD)/PieceConcrete.cpp -o $(OUT_DIR)/PieceConcrete.o

pieceoperateur.o : $(SRC_MOD)/PieceOperateur.hpp $(SRC_MOD)/PieceOperateur.cpp $(OUT_DIR)
	$(CPP) -c $(SRC_MOD)/PieceOperateur.cpp -o $(OUT_DIR)/PieceOperateur.o

coordonnee.o : $(SRC_MOD)/Coordonnee.hpp $(SRC_MOD)/Coordonnee.cpp $(OUT_DIR)
	$(CPP) -c $(SRC_MOD)/Coordonnee.cpp -o $(OUT_DIR)/Coordonnee.o

clean : 
	rm out -rd
	rm main

#Pour nouveau test on ajoute le nom de regle apres la dernier puis on ajoute le chemin relatif du .o en question
testAll : testMain.o 
	$(CPP) -o testFiles $(OUT_DIR)/testMain.o $(OUT_DIR)/Coordonnee.o	


testMain.o : $(TEST_DIR)/testMain.cpp $(OUT_DIR)
	$(CPP) -c $(TEST_DIR)/testMain.cpp -o $(OUT_DIR)/testMain.o	

## Pour ajouter des test on creer une nouvelle regle qui doit ce faire que si le fichier .cpp du test et le Out_dir existe puis on ajoute la compilation

testCoordonnee : $(TEST_DIR)/testCoord.cpp $(OUT_DIR) coordonnee.o
	$(CPP) -c $(TEST_DIR)/testCoord.cpp -o $(OUT_DIR)/testCoord.o



