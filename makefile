CPP=g++ --std=c++11 -Wall
OUT_DIR = out
SRC = src
SRC_MOD = $(SRC)/mod
SRC_CONT = $(SRC)/cont
SRC_GUI = $(SRC)/gui
TEST_DIR = test


all: main 
	./main 

main : $(OUT_DIR) main.o piece.o operateurdeplacement.o operateurrotation.o operateursymetrie.o piececoncrete.o pieceoperateur.o coordonnee.o orientationdeplacement.o orientationrotation.o orientationsymetrie.o builder.o plateau.o plateaubuilder.o plateaufactory.o view model controlleur ia.o plateaunode.o node.o
	$(CPP) -lsfml-system -lsfml-graphics -lsfml-window -o main $(OUT_DIR)/main.o $(OUT_DIR)/Piece.o $(OUT_DIR)/OperateurDeplacement.o $(OUT_DIR)/OperateurRotation.o $(OUT_DIR)/PieceConcrete.o $(OUT_DIR)/PieceOperateur.o $(OUT_DIR)/OperateurSymetrie.o $(OUT_DIR)/Coordonnee.o $(OUT_DIR)/OrientationDeplacement.o $(OUT_DIR)/OrientationRotation.o $(OUT_DIR)/OrientationSymetrie.o $(OUT_DIR)/PieceBuilder.o $(OUT_DIR)/Plateau.o $(OUT_DIR)/PlateauBuilder.o $(OUT_DIR)/PlateauFactory.o $(OUT_DIR)/WindowManager.o $(OUT_DIR)/TextureFlyweight.o $(OUT_DIR)/Controller.o $(OUT_DIR)/Model.o $(OUT_DIR)/IA.o $(OUT_DIR)/PlateauNode.o $(OUT_DIR)/FontFlyweight.o

$(OUT_DIR) :
	@mkdir -p $(OUT_DIR)

main.o : $(SRC)/main.cpp $(OUT_DIR)
	$(CPP) -c $(SRC)/main.cpp -o $(OUT_DIR)/main.o

piece.o : $(SRC_MOD)/Piece.hpp $(SRC_MOD)/Piece.cpp $(OUT_DIR) coordonnee.o 
	$(CPP) -c $(SRC_MOD)/Piece.cpp -o $(OUT_DIR)/Piece.o

operateurdeplacement.o : $(SRC_MOD)/OperateurDeplacement.hpp $(SRC_MOD)/OperateurDeplacement.cpp $(OUT_DIR) pieceoperateur.o
	$(CPP) -c $(SRC_MOD)/OperateurDeplacement.cpp -o $(OUT_DIR)/OperateurDeplacement.o

operateurrotation.o : $(SRC_MOD)/OperateurRotation.hpp  $(SRC_MOD)/OperateurRotation.cpp $(OUT_DIR) pieceoperateur.o
	$(CPP) -c $(SRC_MOD)/OperateurRotation.cpp -o $(OUT_DIR)/OperateurRotation.o

operateursymetrie.o : $(SRC_MOD)/OperateurSymetrie.hpp  $(SRC_MOD)/OperateurSymetrie.cpp $(OUT_DIR) pieceoperateur.o
	$(CPP) -c $(SRC_MOD)/OperateurSymetrie.cpp -o $(OUT_DIR)/OperateurSymetrie.o

piececoncrete.o : $(SRC_MOD)/PieceConcrete.hpp $(SRC_MOD)/PieceConcrete.cpp $(OUT_DIR) coordonnee.o
	$(CPP) -c $(SRC_MOD)/PieceConcrete.cpp -o $(OUT_DIR)/PieceConcrete.o

pieceoperateur.o : $(SRC_MOD)/PieceOperateur.hpp $(SRC_MOD)/PieceOperateur.cpp $(OUT_DIR) piececoncrete.o coordonnee.o
	$(CPP) -c $(SRC_MOD)/PieceOperateur.cpp -o $(OUT_DIR)/PieceOperateur.o

coordonnee.o : $(SRC_MOD)/Coordonnee.hpp $(SRC_MOD)/Coordonnee.cpp $(OUT_DIR)
	$(CPP) -c $(SRC_MOD)/Coordonnee.cpp -o $(OUT_DIR)/Coordonnee.o

builder.o : $(SRC_MOD)/PieceBuilder.hpp $(SRC_MOD)/PieceBuilder.cpp $(OUT_DIR)
	$(CPP) -c $(SRC_MOD)/PieceBuilder.cpp -o $(OUT_DIR)/PieceBuilder.o

orientationdeplacement.o : $(SRC_MOD)/OrientationDeplacement.hpp $(SRC_MOD)/OrientationDeplacement.cpp $(OUT_DIR)
	$(CPP) -c $(SRC_MOD)/OrientationDeplacement.cpp -o $(OUT_DIR)/OrientationDeplacement.o

orientationrotation.o : $(SRC_MOD)/OrientationRotation.hpp $(SRC_MOD)/OrientationRotation.cpp $(OUT_DIR)
	$(CPP) -c $(SRC_MOD)/OrientationRotation.cpp -o $(OUT_DIR)/OrientationRotation.o

orientationsymetrie.o : $(SRC_MOD)/OrientationSymetrie.hpp $(SRC_MOD)/OrientationSymetrie.cpp $(OUT_DIR)
	$(CPP) -c $(SRC_MOD)/OrientationSymetrie.cpp -o $(OUT_DIR)/OrientationSymetrie.o

plateau.o : $(SRC_MOD)/Plateau.hpp $(SRC_MOD)/Plateau.cpp $(OUT_DIR) pieceoperateur.o
	$(CPP) -c $(SRC_MOD)/Plateau.cpp -o $(OUT_DIR)/Plateau.o

plateaubuilder.o : $(SRC_MOD)/PlateauBuilder.hpp $(SRC_MOD)/PlateauBuilder.cpp $(OUT_DIR) plateau.o
	$(CPP) -c $(SRC_MOD)/PlateauBuilder.cpp -o $(OUT_DIR)/PlateauBuilder.o

plateaufactory.o : $(SRC_MOD)/PlateauFactory.hpp $(SRC_MOD)/PlateauFactory.cpp $(OUT_DIR) plateau.o builder.o
	$(CPP) -c $(SRC_MOD)/PlateauFactory.cpp -o $(OUT_DIR)/PlateauFactory.o


model : $(SRC_MOD)/Model.hpp $(SRC_MOD)/Model.cpp $(OUT_DIR) plateau.o coordonnee.o ia.o
	$(CPP) -c $(SRC_MOD)/Model.cpp -o $(OUT_DIR)/Model.o 

view : $(SRC_GUI)/WindowManager.cpp  $(SRC_GUI)/WindowManager.hpp $(SRC_GUI)/TextureFlyweight.hpp $(SRC_GUI)/TextureFlyweight.cpp $(SRC_GUI)/FontFlyweight.hpp $(SRC_GUI)/FontFlyweight.cpp 
	$(CPP) -c $(SRC_GUI)/TextureFlyweight.cpp -o $(OUT_DIR)/TextureFlyweight.o
	$(CPP) -c $(SRC_GUI)/WindowManager.cpp -o $(OUT_DIR)/WindowManager.o
	$(CPP) -c $(SRC_GUI)/FontFlyweight.cpp -o $(OUT_DIR)/FontFlyweight.o


controlleur : $(SRC_CONT)/Controller.hpp $(SRC_CONT)/Controller.cpp view plateaufactory.o model
	$(CPP) -c $(SRC_CONT)/Controller.cpp -o $(OUT_DIR)/Controller.o 

ia.o : $(SRC_MOD)/IA.hpp $(SRC_MOD)/IA.cpp 
	$(CPP) -c $(SRC_MOD)/IA.cpp -o $(OUT_DIR)/IA.o

node.o : $(SRC_MOD)/Node.hpp $(OUT_DIR)

plateaunode.o : $(SRC_MOD)/PlateauNode.hpp $(SRC_MOD)/PlateauNode.cpp $(OUT_DIR)
	$(CPP) -c $(SRC_MOD)/PlateauNode.cpp -o $(OUT_DIR)/PlateauNode.o


macos : main
	install_name_tool -add_rpath /usr/local/lib main
	./main

clean : 
	rm -rd out
	rm main testFiles

#Pour nouveau test on ajoute le nom de regle apres la dernier puis on ajoute le chemin relatif du .o en question
tests : testMain.o testCoordonnee testCoordonnee testPieceConcrete testOperateurDeplacement testOperateurRotation testOperateurSymetrie testPieceBuilder testPlateau testPlateauBuilder
	$(CPP) -o testFiles $(OUT_DIR)/testMain.o $(OUT_DIR)/Coordonnee.o $(OUT_DIR)/PieceConcrete.o $(OUT_DIR)/Piece.o $(OUT_DIR)/OperateurRotation.o $(OUT_DIR)/OperateurDeplacement.o $(OUT_DIR)/OperateurSymetrie.o  $(OUT_DIR)/OrientationDeplacement.o $(OUT_DIR)/OrientationRotation.o $(OUT_DIR)/OrientationSymetrie.o  $(OUT_DIR)/PieceOperateur.o $(OUT_DIR)/PieceBuilder.o $(OUT_DIR)/Plateau.o $(OUT_DIR)/PlateauBuilder.o
	./testFiles

testMain.o : $(TEST_DIR)/testMain.cpp $(OUT_DIR)
	$(CPP) -c $(TEST_DIR)/testMain.cpp -o $(OUT_DIR)/testMain.o	

## Pour ajouter des test on creer une nouvelle regle qui doit ce faire que si le fichier .cpp du test et le Out_dir existe puis on ajoute la compilation

testCoordonnee : $(TEST_DIR)/testCoord.cpp $(OUT_DIR) coordonnee.o
	$(CPP) -c $(TEST_DIR)/testCoord.cpp -o $(OUT_DIR)/testCoord.o

testPieceConcrete : $(TEST_DIR)/testPieceConcrete.cpp $(OUT_DIR) piece.o pieceoperateur.o piececoncrete.o operateurrotation.o operateurdeplacement.o coordonnee.o
	$(CPP) -c $(TEST_DIR)/testPieceConcrete.cpp -o $(OUT_DIR)/testPieceConcrete.o  


testOperateurDeplacement : $(TEST_DIR)/testOperateurDeplacement.cpp $(OUT_DIR) piece.o pieceoperateur.o piececoncrete.o operateurrotation.o operateurdeplacement.o coordonnee.o orientationdeplacement.o
	$(CPP) -c $(TEST_DIR)/testOperateurDeplacement.cpp -o $(OUT_DIR)/testOperateurDeplacement.o  


testOperateurRotation : $(TEST_DIR)/testOperateurRotation.cpp $(OUT_DIR) piece.o pieceoperateur.o piececoncrete.o operateurrotation.o operateurdeplacement.o coordonnee.o orientationrotation.o
	$(CPP) -c $(TEST_DIR)/testOperateurRotation.cpp -o $(OUT_DIR)/testOperateurRotation.o  

testOperateurSymetrie : $(TEST_DIR)/testOperateurSymetrie.cpp $(OUT_DIR) piece.o pieceoperateur.o piececoncrete.o operateurrotation.o operateurdeplacement.o coordonnee.o operateursymetrie.o orientationsymetrie.o
	$(CPP) -c $(TEST_DIR)/testOperateurSymetrie.cpp -o $(OUT_DIR)/testOperateurSymetrie.o  

testPieceBuilder : $(TEST_DIR)/testBuilderPiece.cpp $(OUT_DIR) builder.o piece.o pieceoperateur.o piececoncrete.o operateurrotation.o operateurdeplacement.o coordonnee.o operateursymetrie.o orientationsymetrie.o orientationrotation.o orientationdeplacement.o
	$(CPP) -c $(TEST_DIR)/testBuilderPiece.cpp -o $(OUT_DIR)/testBuilderPiece.o  

testPlateau :  $(TEST_DIR)/testPlateau.cpp $(OUT_DIR) plateau.o piece.o pieceoperateur.o piececoncrete.o operateurrotation.o operateurdeplacement.o coordonnee.o operateursymetrie.o orientationsymetrie.o orientationrotation.o orientationdeplacement.o
	$(CPP) -c $(TEST_DIR)/testPlateau.cpp -o $(OUT_DIR)/testPlateau.o  

testPlateauBuilder : $(TEST_DIR)/testPlateauBuilder.cpp $(OUT_DIR) plateaubuilder.o
	$(CPP) -c $(TEST_DIR)/testPlateauBuilder.cpp -o $(OUT_DIR)/testPlateauBuilder.o 
