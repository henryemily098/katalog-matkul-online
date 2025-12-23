#include "../includes/app.h"

void createParentList(ParentList &L)
{
    L.first = nullptr;
}

adrParent createElmParents(parentInfo x)
{
    adrParent p = new parent;
    p->info = x;
    p->next = nullptr;
    return p;
}

void insertParentsLast(ParentList &L, adrParent s)
{
    adrParent p;
    if(isParentListEmpty(L)) L.first = s;
    else
    {
        p = L.first;
        while(p->next != nullptr)
        {
            p = p->next;
        }
        p->next = s;
    }
}

adrParent searchParentsBySubjectCode(ParentList L, string subjectCode)
{
    adrParent p = L.first;
    while(p != nullptr && p->info.subjectCode != subjectCode)
    {
        p = p->next;
    }
    return p;
}

ParentList searchParentsBySubjectName(ParentList L, string subjectName)
{
    adrParent p = L.first;
    ParentList resultList;
    createParentList(resultList);
    while(p != nullptr)
    {
        if(p->info.subjectName == subjectName) insertParentsLast(resultList, createElmParents(p->info));
        p = p->next;
    }
    return resultList;
}

ParentList searchParentsBySubjectMaterials(ParentList L, childInfo material)
{
    adrParent p = L.first;
    ParentList resultList;
    createParentList(resultList);

    while(p != nullptr)
    {
        adrChild q = p->info.materials;
        while(q != nullptr)
        {
            if(q->info == material && searchParentsBySubjectCode(resultList, p->info.subjectCode) == nullptr)
            {
                insertParentsLast(resultList, createElmParents(p->info));
            }
            q = q->next;
        }
        p = p->next;
    }
    return resultList;
}

bool isParentListEmpty(ParentList L)
{
    return L.first == nullptr;
}
