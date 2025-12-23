#include "../includes/app.h"

adrChild createElmChild(childInfo m)
{
    adrChild p = new child;
    p->info = m;
    p->next = nullptr;
    p->prev = nullptr;
    return p;
}

bool isChildEmpty(adrChild M)
{
    return M == nullptr;
}

void insertChildLast(adrChild &M, adrChild c)
{
    adrChild p;
    if(isChildEmpty(M)) M = c;
    else
    {
        p = M;
        while(p->next != nullptr)
        {
            p = p->next;
        }
        c->prev = p;
        p->next = c;
    }
}

