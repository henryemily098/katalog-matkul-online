#ifndef PARENTS_H_INCLUDED
#define PARENTS_H_INCLUDED
#include "app.h"

typedef struct parentInfo
{
    string subjectCode; // Kode Mata Kuliah
    string subjectName; // Nama Mata Kuliah
    int scu; // Satuan Kredit Semester
    adrChild materials; // Materi-materi
};
typedef struct parent *adrParent;
struct parent
{
    parentInfo info;
    adrParent next;
};

struct ParentList
{
    adrParent first;
};

void createParentList(ParentList &L);
adrParent createElmParents(parentInfo x);
void insertParentsLast(ParentList &L, adrParent s);
adrParent searchParentsBySubjectCode(ParentList L, string subjectCode);
ParentList searchParentsBySubjectName(ParentList L, string subjectName);
ParentList searchParentsBySubjectMaterials(ParentList L, childInfo material);
bool isParentListEmpty(ParentList L);

#endif // PARENTS_H_INCLUDED
