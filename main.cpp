#include "includes/app.h"

int main()
{
    string select;
    ParentList List;
    createParentList(List);
    addDummyData(List);

    select = "";
    while(select != "7")
    {
        mainMenu(select);
        if(select == "1") viewCatalog(List, 0, 5);
        else if(select == "2") viewSubjectsBasedOnSCUCount(List);
        else if(select == "3") viewSubjectsBasedOnMaterialsCount(List);
        else if(select == "4") registerNewSubject(List);
        else if(select == "5") selectSubject(List);
        else if(select == "6") removeSubject(List);
    }
    cout << "Terima kasih telah menggunakan aplikasi Katalog Kuliah Online!" << endl;
    return 0;
}
