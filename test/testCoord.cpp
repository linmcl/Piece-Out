#include <iostream>
#include "../src/mod/Coordonnee.hpp"

#define TEST_COORD 9


using namespace std;


int testGetX() {
  //With
  Coordonnee a{42, 0};
  
  //When
  int b = a.getX();

  //Assert
  return b == 42;
}

int testGetY() {
  //With
  Coordonnee a{0, 42};

  //When
  int b = a.getY();

  //Assert
  return b == 42;
}

int testOpPlus() {
  //With
  Coordonnee a{2, 3};
  Coordonnee b{3, 2};

  //When
  Coordonnee c = a + b;
  
  //Assert
  return c.getX() == 5 && c.getY() == 5;
}

int testOpEq() {
  //With
  Coordonnee a{2, 3};
  Coordonnee b{3, 2};
  Coordonnee c{3, 2};

  //When
  bool d = a == b;
  bool e = b == c;
  
  //Assert
  return d == 0 && e == 1;
}

int testOpMoins() {
  //With
  Coordonnee a{2, 3};
  Coordonnee b{3, 2};

  //When
  Coordonnee c = a - b;
  
  //Assert
  return c.getX() == -1 && c.getY() == 1;
}

int testOpPlusEq() {
  //With
  Coordonnee a{2, 3};
  Coordonnee b{3, 2};
  
  //When
  a+=b;

  //
  return a.getX() == 5 && a.getY() == 5;
}

int testOPMoinsEq() {
  //With
  Coordonnee a{2, 3};
  Coordonnee b{3, 2};
  
  //When
  a-=b;

  //
  return a.getX() == -1 && a.getY()==1;
}

int testFoncPlus() {
  //With
  Coordonnee a{2, 3};
  
  //When
  a.plus(3, 2);

  //
  return a.getX() == 5 && a.getY()==5;
}

int testFoncMoins() {
  //With
  Coordonnee a{2, 3};
  
  //When
  a.moins(3, 2);

  //
  return a.getX() == -1 && a.getY()==1;
}

int testAllCoord(){
  int res = 0;
  cout << "testing : testGetX";
  if (testGetX()) {
    cout << " Passed"<<endl;
    res+=1;
  }else {
    cout << " Failed"<<endl;
  }
  cout << "testing : testGetY";
  if (testGetY()) {
    cout << " Passed"<<endl;
    res+=1;
  }else {
    cout << " Failed"<<endl;
  }
  cout << "testing : testOpPlus";
  if (testOpPlus()) {
    cout << " Passed"<<endl;
    res+=1;
  }else {
    cout << " Failed"<<endl;
  }
  cout << "testing : testOpEq";
  if (testOpEq()) {
    cout << " Passed"<<endl;
    res+=1;
  }else {
    cout << " Failed"<<endl;
  }
  cout << "testing : testOpMoins";
  if (testOpMoins()) {
    cout << " Passed"<<endl;
    res+=1;
  }else {
    cout << " Failed"<<endl;
  }
  cout << "testing : testOpPlusEq";
  if (testOpPlusEq()) {
    cout << " Passed"<<endl;
    res+=1;
  }else {
    cout << " Failed"<<endl;
  }
  cout << "testing : testOPMoinsEq";
  if (testOPMoinsEq()) {
    cout << " Passed"<<endl;
    res+=1;
  }else {
    cout << " Failed"<<endl;
  }
  cout << "testing : testFoncPlus";
  if (testFoncPlus()) {
    cout << " Passed"<<endl;
    res+=1;
  }else {
    cout << " Failed"<<endl;
  }
  cout << "testing : testFoncMoins";
  if (testFoncMoins()) {
    cout << " Passed"<<endl;
    res+=1;
  }else {
    cout << " Failed"<<endl;
  }
  return res;
}
