#ifndef CHILDS_H_INCLUDED
#define CHILDS_H_INCLUDED
#include "app.h"

typedef string childInfo;
typedef struct child *adrChild;

struct child
{
    childInfo info;
    adrChild next;
    adrChild prev;
};

adrChild createElmChild(childInfo m);
void insertChildLast(adrChild &M, adrChild c);
bool isChildEmpty(adrChild M);

#endif // CHILDS_H_INCLUDED
