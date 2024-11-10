#include <exception>
#include <iostream>
#include "testCoord.cpp"

using namespace std;
int main(){
  int testTot=0;
  int testReussi= 0;
  
  //Pour chaque fichier test on lance les test et print les result
  cout << "Test for Coordonnee.cpp "<< endl;
  int a = testAllCoord();
  cout << "\n\n" << TEST_COORD << " test runned : " << a << " passed, " << a - TEST_COORD << " failed"<<endl;
  testTot +=TEST_COORD;
  testReussi +=a;

    
  //A la fin on dit combien on passer de test et les stats
  int testRate = testReussi - testTot;
  cout <<"\n\n\n";
  cout << "Total : " << testTot << " test runned : " << testReussi << " passed, " << testRate << " failed"<<endl;  
}
