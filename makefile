CPP=g++ --std=c++11 -Wall
OUT_DIR = out
SRC = src
SRC_MOD = $(SRC)/mod
SRC_CONT = $(SRC)/cont
SRC_GUI = $(SRC)/gui
TEST_DIR = test


all: main 
	./main 

main : $(OUT_DIR) main.o piece.o operateurdeplacement.o operateurrotation.o operateursymetrie.o piececoncrete.o pieceoperateur.o coordinate.o orientationdeplacement.o orientationrotation.o orientationsymetrie.o builder.o board.o boardbuilder.o boardfactory.o view model controlleur ia.o boardnode.o node.o
	$(CPP) -o main $(OUT_DIR)/main.o $(OUT_DIR)/Piece.o $(OUT_DIR)/OperateurDeplacement.o $(OUT_DIR)/OperateurRotation.o $(OUT_DIR)/PieceConcrete.o $(OUT_DIR)/PieceOperateur.o $(OUT_DIR)/OperateurSymetrie.o $(OUT_DIR)/Coordinate.o $(OUT_DIR)/OrientationDeplacement.o $(OUT_DIR)/OrientationRotation.o $(OUT_DIR)/OrientationSymetrie.o $(OUT_DIR)/PieceBuilder.o $(OUT_DIR)/Board.o $(OUT_DIR)/BoardBuilder.o $(OUT_DIR)/BoardFactory.o $(OUT_DIR)/WindowManager.o $(OUT_DIR)/TextureFlyweight.o $(OUT_DIR)/Controller.o $(OUT_DIR)/Model.o $(OUT_DIR)/IA.o $(OUT_DIR)/BoardNode.o $(OUT_DIR)/FontFlyweight.o -lsfml-system -lsfml-graphics -lsfml-window 

$(OUT_DIR) :
	@mkdir -p $(OUT_DIR)

main.o : $(SRC)/main.cpp $(OUT_DIR)
	$(CPP) -c $(SRC)/main.cpp -o $(OUT_DIR)/main.o

piece.o : $(SRC_MOD)/Piece.hpp $(SRC_MOD)/Piece.cpp $(OUT_DIR) coordinate.o 
	$(CPP) -c $(SRC_MOD)/Piece.cpp -o $(OUT_DIR)/Piece.o

operateurdeplacement.o : $(SRC_MOD)/OperateurDeplacement.hpp $(SRC_MOD)/OperateurDeplacement.cpp $(OUT_DIR) pieceoperateur.o
	$(CPP) -c $(SRC_MOD)/OperateurDeplacement.cpp -o $(OUT_DIR)/OperateurDeplacement.o

operateurrotation.o : $(SRC_MOD)/OperateurRotation.hpp  $(SRC_MOD)/OperateurRotation.cpp $(OUT_DIR) pieceoperateur.o
	$(CPP) -c $(SRC_MOD)/OperateurRotation.cpp -o $(OUT_DIR)/OperateurRotation.o

operateursymetrie.o : $(SRC_MOD)/OperateurSymetrie.hpp  $(SRC_MOD)/OperateurSymetrie.cpp $(OUT_DIR) pieceoperateur.o
	$(CPP) -c $(SRC_MOD)/OperateurSymetrie.cpp -o $(OUT_DIR)/OperateurSymetrie.o

piececoncrete.o : $(SRC_MOD)/PieceConcrete.hpp $(SRC_MOD)/PieceConcrete.cpp $(OUT_DIR) coordinate.o
	$(CPP) -c $(SRC_MOD)/PieceConcrete.cpp -o $(OUT_DIR)/PieceConcrete.o

pieceoperateur.o : $(SRC_MOD)/PieceOperateur.hpp $(SRC_MOD)/PieceOperateur.cpp $(OUT_DIR) piececoncrete.o coordinate.o
	$(CPP) -c $(SRC_MOD)/PieceOperateur.cpp -o $(OUT_DIR)/PieceOperateur.o

coordinate.o : $(SRC_MOD)/Coordinate.hpp $(SRC_MOD)/Coordinate.cpp $(OUT_DIR)
	$(CPP) -c $(SRC_MOD)/Coordinate.cpp -o $(OUT_DIR)/Coordinate.o

builder.o : $(SRC_MOD)/PieceBuilder.hpp $(SRC_MOD)/PieceBuilder.cpp $(OUT_DIR)
	$(CPP) -c $(SRC_MOD)/PieceBuilder.cpp -o $(OUT_DIR)/PieceBuilder.o

orientationdeplacement.o : $(SRC_MOD)/OrientationDeplacement.hpp $(SRC_MOD)/OrientationDeplacement.cpp $(OUT_DIR)
	$(CPP) -c $(SRC_MOD)/OrientationDeplacement.cpp -o $(OUT_DIR)/OrientationDeplacement.o

orientationrotation.o : $(SRC_MOD)/OrientationRotation.hpp $(SRC_MOD)/OrientationRotation.cpp $(OUT_DIR)
	$(CPP) -c $(SRC_MOD)/OrientationRotation.cpp -o $(OUT_DIR)/OrientationRotation.o

orientationsymetrie.o : $(SRC_MOD)/OrientationSymetrie.hpp $(SRC_MOD)/OrientationSymetrie.cpp $(OUT_DIR)
	$(CPP) -c $(SRC_MOD)/OrientationSymetrie.cpp -o $(OUT_DIR)/OrientationSymetrie.o

board.o : $(SRC_MOD)/Board.hpp $(SRC_MOD)/Board.cpp $(OUT_DIR) pieceoperateur.o
	$(CPP) -c $(SRC_MOD)/Board.cpp -o $(OUT_DIR)/Board.o

boardbuilder.o : $(SRC_MOD)/BoardBuilder.hpp $(SRC_MOD)/BoardBuilder.cpp $(OUT_DIR) board.o
	$(CPP) -c $(SRC_MOD)/BoardBuilder.cpp -o $(OUT_DIR)/BoardBuilder.o

boardfactory.o : $(SRC_MOD)/BoardFactory.hpp $(SRC_MOD)/BoardFactory.cpp $(OUT_DIR) board.o builder.o
	$(CPP) -c $(SRC_MOD)/BoardFactory.cpp -o $(OUT_DIR)/BoardFactory.o


model : $(SRC_MOD)/Model.hpp $(SRC_MOD)/Model.cpp $(OUT_DIR) board.o coordinate.o ia.o
	$(CPP) -c $(SRC_MOD)/Model.cpp -o $(OUT_DIR)/Model.o 

view : $(SRC_GUI)/WindowManager.cpp  $(SRC_GUI)/WindowManager.hpp $(SRC_GUI)/TextureFlyweight.hpp $(SRC_GUI)/TextureFlyweight.cpp $(SRC_GUI)/FontFlyweight.hpp $(SRC_GUI)/FontFlyweight.cpp 
	$(CPP) -c $(SRC_GUI)/TextureFlyweight.cpp -o $(OUT_DIR)/TextureFlyweight.o
	$(CPP) -c $(SRC_GUI)/WindowManager.cpp -o $(OUT_DIR)/WindowManager.o
	$(CPP) -c $(SRC_GUI)/FontFlyweight.cpp -o $(OUT_DIR)/FontFlyweight.o


controlleur : $(SRC_CONT)/Controller.hpp $(SRC_CONT)/Controller.cpp view boardfactory.o model
	$(CPP) -c $(SRC_CONT)/Controller.cpp -o $(OUT_DIR)/Controller.o 

ia.o : $(SRC_MOD)/IA.hpp $(SRC_MOD)/IA.cpp 
	$(CPP) -c $(SRC_MOD)/IA.cpp -o $(OUT_DIR)/IA.o

node.o : $(SRC_MOD)/Node.hpp $(OUT_DIR)

boardnode.o : $(SRC_MOD)/BoardNode.hpp $(SRC_MOD)/BoardNode.cpp $(OUT_DIR)
	$(CPP) -c $(SRC_MOD)/BoardNode.cpp -o $(OUT_DIR)/BoardNode.o


macos : main
	install_name_tool -add_rpath /usr/local/lib main
	./main

clean : 
	rm -rd out
	rm main testFiles

#Pour nouveau test on ajoute le nom de regle apres la dernier puis on ajoute le chemin relatif du .o en question
tests : testMain.o testCoordinate testCoordinate testPieceConcrete testOperateurDeplacement testOperateurRotation testOperateurSymetrie testPieceBuilder testBoard testBoardBuilder
	$(CPP) -o testFiles $(OUT_DIR)/testMain.o $(OUT_DIR)/Coordinate.o $(OUT_DIR)/PieceConcrete.o $(OUT_DIR)/Piece.o $(OUT_DIR)/OperateurRotation.o $(OUT_DIR)/OperateurDeplacement.o $(OUT_DIR)/OperateurSymetrie.o  $(OUT_DIR)/OrientationDeplacement.o $(OUT_DIR)/OrientationRotation.o $(OUT_DIR)/OrientationSymetrie.o  $(OUT_DIR)/PieceOperateur.o $(OUT_DIR)/PieceBuilder.o $(OUT_DIR)/Board.o $(OUT_DIR)/BoardBuilder.o
	./testFiles

testMain.o : $(TEST_DIR)/testMain.cpp $(OUT_DIR)
	$(CPP) -c $(TEST_DIR)/testMain.cpp -o $(OUT_DIR)/testMain.o	

## Pour ajouter des test on creer une nouvelle regle qui doit ce faire que si le fichier .cpp du test et le Out_dir existe puis on ajoute la compilation

testCoordinate : $(TEST_DIR)/testCoord.cpp $(OUT_DIR) coordinate.o
	$(CPP) -c $(TEST_DIR)/testCoord.cpp -o $(OUT_DIR)/testCoord.o

testPieceConcrete : $(TEST_DIR)/testPieceConcrete.cpp $(OUT_DIR) piece.o pieceoperateur.o piececoncrete.o operateurrotation.o operateurdeplacement.o coordinate.o
	$(CPP) -c $(TEST_DIR)/testPieceConcrete.cpp -o $(OUT_DIR)/testPieceConcrete.o  


testOperateurDeplacement : $(TEST_DIR)/testOperateurDeplacement.cpp $(OUT_DIR) piece.o pieceoperateur.o piececoncrete.o operateurrotation.o operateurdeplacement.o coordinate.o orientationdeplacement.o
	$(CPP) -c $(TEST_DIR)/testOperateurDeplacement.cpp -o $(OUT_DIR)/testOperateurDeplacement.o  


testOperateurRotation : $(TEST_DIR)/testOperateurRotation.cpp $(OUT_DIR) piece.o pieceoperateur.o piececoncrete.o operateurrotation.o operateurdeplacement.o coordinate.o orientationrotation.o
	$(CPP) -c $(TEST_DIR)/testOperateurRotation.cpp -o $(OUT_DIR)/testOperateurRotation.o  

testOperateurSymetrie : $(TEST_DIR)/testOperateurSymetrie.cpp $(OUT_DIR) piece.o pieceoperateur.o piececoncrete.o operateurrotation.o operateurdeplacement.o coordinate.o operateursymetrie.o orientationsymetrie.o
	$(CPP) -c $(TEST_DIR)/testOperateurSymetrie.cpp -o $(OUT_DIR)/testOperateurSymetrie.o  

testPieceBuilder : $(TEST_DIR)/testBuilderPiece.cpp $(OUT_DIR) builder.o piece.o pieceoperateur.o piececoncrete.o operateurrotation.o operateurdeplacement.o coordinate.o operateursymetrie.o orientationsymetrie.o orientationrotation.o orientationdeplacement.o
	$(CPP) -c $(TEST_DIR)/testBuilderPiece.cpp -o $(OUT_DIR)/testBuilderPiece.o  

testBoard :  $(TEST_DIR)/testBoard.cpp $(OUT_DIR) board.o piece.o pieceoperateur.o piececoncrete.o operateurrotation.o operateurdeplacement.o coordinate.o operateursymetrie.o orientationsymetrie.o orientationrotation.o orientationdeplacement.o
	$(CPP) -c $(TEST_DIR)/testBoard.cpp -o $(OUT_DIR)/testBoard.o  

testBoardBuilder : $(TEST_DIR)/testBoardBuilder.cpp $(OUT_DIR) boardbuilder.o
	$(CPP) -c $(TEST_DIR)/testBoardBuilder.cpp -o $(OUT_DIR)/testBoardBuilder.o 
