#include "Plateau.hpp"
#include <iostream>
#include <utility>
#include <vector>
#include <array>

/* fonction d'initialisation */

Plateau::Plateau(std::array<std::array<bool,ROW_SIZE>,COL_SIZE> unblocked):map{},mapOperateur{},unblocked{unblocked}{
};

Plateau::Plateau(const Plateau& other):pieces{},map{},mapOperateur{other.mapOperateur},unblocked{other.unblocked}{
    pieces.reserve(other.pieces.size());
    //copie profonde de pieces
    for(Piece* p : other.pieces) {
        Piece * tmp = p->clone();
        //copie profonde de map
        addPiece(tmp);
    }
 //   history.reserve(other.history.size());
    //copie profonde de history
   // for(std::vector<Piece*> vp : other.history){
     //   std::vector<Piece*> ptmp;
       //     for(Piece *p : vp){
        //        ptmp.emplace_back(p->clone());
        //    }
       // history.emplace_back(ptmp);
   // }
}


Plateau::~Plateau(){
    std::cout << pieces.size() << std::endl; 
    for(unsigned i = 0;i<pieces.size();i++){
        delete pieces[i] ; 
    }
    pieces.clear();
  //  for(unsigned i = 0; i<history.size(); i++){
   //     for(unsigned j =0 ; j<history[i].size();j++){
     //       delete history[i][j];
     //   }
    //}
   // history.clear();
    std::cout<<"Destructeur Plateau"<<std::endl;
}


/* fonctions */

bool Plateau::addPiece(Piece*p){ 
    if(p==nullptr) return false;
    if(containPiece(p)) return false; 
    const std::vector<Coordonnee> coords = p->getCoordinates();
    if(!featInBoard(coords)) return false;
    pieces.emplace_back(p);

    for(const Coordonnee& c : coords){
        map[c.getX()][c.getY()]=p;
        std::vector<std::pair<Coordonnee,std::string>> vect_ope{} ;
        PieceOperateur* ptr =  dynamic_cast<PieceOperateur*>(map[c.getX()][c.getY()]);
        if(ptr!=nullptr){
            ptr->get_all_operator(vect_ope);
            for(std::pair<Coordonnee,std::string>& p : vect_ope ){
                mapOperateur[p.first.getX()][p.first.getY()] = p.second;
            }
        }
    }


    return true; 
}

bool Plateau::featInBoard(const std::vector<Coordonnee> coords)const {
    for(const Coordonnee& c : coords){
        if(c.getX()<0 || c.getX()>ROW_SIZE || c.getY()<0 || c.getY()>COL_SIZE) return false; 
        if (map[c.getX()][c.getY()]) return false; 
        if(unblocked[c.getX()][c.getY()]==false) return false ; 
    }
    return true; 
}

bool Plateau::containPiece(const Piece* const p)const {
    for(const Piece* const pcs : pieces){
        if(p!=nullptr && pcs!=nullptr){
            if ((*p)==(*pcs))return true;
        }
    }
    return false ; 
}


bool Plateau::is_valid_set_of_pieces(const std::vector<Piece*>& pieces)const {
    std::array<std::array<bool,ROW_SIZE>,COL_SIZE> newmap{};
    for(unsigned i =0 ; i<pieces.size();i++){
        if(pieces[i]==nullptr)return false ;
        std::vector<Coordonnee> coords{pieces[i]->getCoordinates()};
        for(const Coordonnee& c : coords){
         //   std::cout<<c<<std::endl;
            if(unblocked[c.getX()][c.getY()]==false) return false; 
            if(newmap[c.getX()][c.getY()]==true) return false; 
            newmap[c.getX()][c.getY()] = true ; 
        }
    }
    return true ; 
}

bool Plateau::addUnblock(std::array<std::array<bool,ROW_SIZE>,COL_SIZE>& blocked,const Coordonnee& c){
    Coordonnee newc{c.getX()/3*3+1,c.getY()/3*3+1};
    for(int i = -1;i<2;i++){
        for(int j =-1;j<2;j++ ){
            if(newc.getX()+i < 0 || newc.getX() + i > ROW_SIZE){return false;}
            if(newc.getY()+j <0 || newc.getY()+j > COL_SIZE ){return false;}
            if(blocked[newc.getX()+i][newc.getY()+j]==true){return false;}
        }
    }
    for(int i = -1;i<2;i++){
        for(int j =-1;j<2;j++ ){
          blocked[newc.getX()+i][newc.getY()+j]=true ;
        }
    }
    return true; 
}



bool Plateau::trigger(const Coordonnee & c,std::vector<std::vector<Piece*>>&history){

    Piece* p_ptr = map[c.getX()][c.getY()];
    if(p_ptr == nullptr) return false;

    //copie profonde de pieces a mettre dans history 
    std::vector<Piece*> ptmp;
    for(Piece *p : pieces){
        ptmp.emplace_back(p->clone());
    }

    std::vector<Coordonnee> previous_coords{p_ptr->getCoordinates()};
    //trigger de la piece à la position c 
    if(p_ptr->trigger(c)){
        if(is_valid_set_of_pieces(pieces)){
            majMapFromPiece(*p_ptr,previous_coords);
            majAllMapOperator();
            history.push_back(ptmp);
            return true; 
        }
    }
    // suppression de ptmp car n'est pas ajouté dans history
    for(unsigned i = 0 ;i<ptmp.size();i++){
        delete ptmp[i];
    }
    std::cout << "trigger failed"<< std::endl;
    return false;
}

bool Plateau::majAllMap(){
    for(std::array<Piece*,COL_SIZE>&row : map){
        row.fill(nullptr);
    }
    for(Piece *p : pieces){
        const std::vector<Coordonnee> coords = p->getCoordinates();
        for(const Coordonnee& c : coords){
            map[c.getX()][c.getY()]=p;
        }
    }
    return true ;
}

bool Plateau::majMapFromPiece(Piece&p,std::vector<Coordonnee>&deleteCoords){
    for(Coordonnee& c : deleteCoords){
        map[c.getX()][c.getY()]= nullptr;
    }
    for(const Coordonnee& c : p.getCoordinates()){
        map[c.getX()][c.getY()] = &p;
    }
    return true ;
}

bool Plateau::majAllMapOperator(){
    for(std::array<std::string,COL_SIZE>&row : mapOperateur){
        row.fill("\0");
    } 
    for(Piece *p :pieces){
        PieceOperateur* ptr = dynamic_cast<PieceOperateur*>(p);
        std::vector<std::pair<Coordonnee,std::string>> vect_ope{} ;
        if(ptr!=nullptr){
            ptr->get_all_operator(vect_ope);
            for(std::pair<Coordonnee,std::string>& p : vect_ope ){
                mapOperateur[p.first.getX()][p.first.getY()] = p.second;
            }
        }
    }

    return true;  
}

std::string Plateau::to_string_mapOperator_value(std::string m ){
    if(m == "verticale"){
        return "v";
    }
    if(m == "horizontale"){
        return "h";
    }
    if(m == "horaire"){
        return "d";
    }
    if(m == "antihoraire"){
        return "a";
    }
    if(m == "nord"){
        return "n";
    }
    if(m == "sud"){
        return "s";
    }
    if(m == "est"){
        return "e";
    }
    else return "o";
}


std::ostream& operator<<(std::ostream& out , const Plateau& b ){
    std::string res{}; 
    for(int j =0;j<b.COL_SIZE; j++){
        for(int i = 0;i<b.ROW_SIZE;i++){
            if(b.unblocked[i][j]==false){
                res+="*";
            }
            else if(b.mapOperateur[i][j]!="\0"){
                res+= Plateau::to_string_mapOperator_value(b.mapOperateur[i][j]);
            }
            else if(b.map[i][j]){
                
                res+= "O";
            }else{
                res+="-";
            }
        }
        res+='\n';
    }
    out<< res; 
    return out ; 
}

