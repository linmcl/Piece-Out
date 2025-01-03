#ifndef _PLATEAUFACTORY
#define _PLATEAUFACTORY
#include "Board.hpp"

class BoardFactory
{
private:
    /* data */
public:
    static Board *createBoard(const int);

private:
    static Board *createBoard1();
    static Board *createBoard2();
    static Board *createBoard3();
    static Board* createBoard4();
    static Board* createBoard5();
    static Board* createBoard6();
};

#endif
