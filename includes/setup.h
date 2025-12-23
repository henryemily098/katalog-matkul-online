#ifndef SETUP_H_INCLUDED
#define SETUP_H_INCLUDED
#include "app.h"

void addDummyData(ParentList &L);
void clearScreen();
void displayTableSubjects(ParentList L);
int countSubjects(adrParent p);
int sumOfSubjectSCU(adrParent p);
int subjectMaterialsCount(adrChild material);
adrParent getLowestSCU(ParentList L);
adrParent getHighestSCU(ParentList L);
void removeSubject(ParentList &L);
void createMaterial(adrParent p);
void removeMaterial(adrParent p);
void changeSubjectName(adrParent p);
void changeSubjectSCU(adrParent p);
void manageSubject(adrParent p);
void selectSubject(ParentList &L);
void registerNewSubject(ParentList &L);
void viewSubjectsBasedOnMaterialsCount(ParentList L);
void viewSubjectsBasedOnSCUCount(ParentList L);
void viewCatalog(ParentList L, int start, int countElm);
void mainMenu(string &select);

#endif // SETUP_H_INCLUDED
