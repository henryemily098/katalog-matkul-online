#include "../includes/app.h"

// Dummy Data

void addDummyData(ParentList &L)
{
    int n = 7;
    adrParent p;
    parentInfo dummyParents[10];

    dummyParents[0].materials = nullptr;
    dummyParents[0].scu = 3;
    dummyParents[0].subjectCode = "CAK2AAB3";
    dummyParents[0].subjectName = "APPL";

    dummyParents[1].materials = nullptr;
    dummyParents[1].scu = 2;
    dummyParents[1].subjectCode = "CAK2BAB2";
    dummyParents[1].subjectName = "AKA";

    dummyParents[2].materials = nullptr;
    dummyParents[2].scu = 3;
    dummyParents[2].subjectCode = "CAK2CAB3";
    dummyParents[2].subjectName = "SBD";

    dummyParents[3].materials = nullptr;
    dummyParents[3].scu = 3;
    dummyParents[3].subjectCode = "CAK2DAB3";
    dummyParents[3].subjectName = "SISOP";

    dummyParents[4].materials = nullptr;
    dummyParents[4].scu = 4;
    dummyParents[4].subjectCode = "CAK2EAB3";
    dummyParents[4].subjectName = "STD";

    dummyParents[5].materials = nullptr;
    dummyParents[5].scu = 2;
    dummyParents[5].subjectCode = "CAK2FAB3";
    dummyParents[5].subjectName = "TBA";

    dummyParents[6].materials = nullptr;
    dummyParents[6].scu = 3;
    dummyParents[6].subjectCode = "CAK2GAB3";
    dummyParents[6].subjectName = "TEORI_PELUANG";

    for(int i = 0; i < 7; i++)
    {
        p = createElmParents(dummyParents[i]);
        insertParentsLast(L, p);
    }
}

// Display

void clearScreen()
{
    cout << "\033[2J\033[1;1H";
}

void displayTableSubjects(ParentList L)
{
    cout << "+------------+---------------------------+-------+--------------------------------+" << endl;

    cout << left;
    cout << "| ";
    cout << setw(10) << "Kode MK";
    cout << " | ";
    cout << setw(25) << "Nama";
    cout << " | ";
    cout << setw(5) << "SKS";
    cout << " | ";
    cout << setw(30) << "Materi";
    cout << " |" << endl;

    cout << "+------------+---------------------------+-------+--------------------------------+" << endl;

    if(isParentListEmpty(L))
    {
        cout << "| ";
        cout << setw(79) << "";
        cout << " |";
        cout << endl;

        cout << "| ";
        cout << setw(24) << "";
        cout << setw(31) << "Tidak ada Mata Kuliah terdaftar";
        cout << setw(24) << "";
        cout << " |";
        cout << endl;

        cout << "| ";
        cout << setw(79) << "";
        cout << " |";
        cout << endl;

        cout << "+---------------------------------------------------------------------------------+";
        cout << endl;
    }
    else
    {
        adrParent p = L.first;
        while(p != nullptr)
        {
            cout << "| ";
            cout << setw(10) << p->info.subjectCode;
            cout << " | ";
            cout << setw(25) << p->info.subjectName;
            cout << " | ";
            cout << setw(5) << p->info.scu;

            adrChild q = p->info.materials;
            if(q == nullptr)
            {
                cout << " | ";
                cout << setw(30) << "";
                cout << " |" << endl;
            }
            else
            {
                cout << " | ";
                cout << "- " << setw(28) << q->info;
                cout << " |" << endl;

                q = q->next;
                while(q != nullptr)
                {
                    cout << "| ";
                    cout << setw(10) << "";
                    cout << " | ";
                    cout << setw(25) << "";
                    cout << " | ";
                    cout << setw(5) << "";
                    cout << " | ";
                    cout << "- " << setw(28) << q->info;
                    cout << " |" << endl;
                    q = q->next;
                }
            }
            cout << "+------------+---------------------------+-------+--------------------------------+" << endl;
            p = p->next;
        }
    }
}

// Count

int countSubjects(adrParent p)
{
    if(p == nullptr) return 0;
    else return 1 + countSubjects(p->next);
}

int sumOfSubjectSCU(adrParent p)
{
    if(p == nullptr) return 0;
    else return p->info.scu + sumOfSubjectSCU(p->next);
}

int subjectMaterialsCount(adrChild material)
{
    if(material == nullptr) return 0;
    else return 1 + subjectMaterialsCount(material->next);
}

adrParent getLowestSCU(ParentList L)
{
    adrParent p, lowest;

    p = L.first;
    lowest = L.first;
    while(p != nullptr)
    {
        if(p->info.scu < lowest->info.scu) lowest = p;
        p = p->next;
    }
    return lowest;
}

adrParent getHighestSCU(ParentList L)
{
    adrParent p, highest;

    p = L.first;
    highest = L.first;
    while(p != nullptr)
    {
        if(p->info.scu > highest->info.scu) highest = p;
        p = p->next;
    }
    return highest;
}

// Option 6

void removeSubject(ParentList &L)
{
    string query;
    adrParent p, q;
    displayTableSubjects(L);
    cout << "Masukkan kode MK yang hendak anda hapus (ketik 'exit' jika hendak kembali ke halaman utama): ";
    cin >> query;

    if(query == "exit")
    {
        clearScreen();
        return;
    }

    p = searchParentsBySubjectCode(L, query);
    clearScreen();

    if(p == nullptr) cout << "Anda mencari '" << query << "' yang tidak ada di dalam list katalog!" << endl;
    else
    {
        q = L.first;
        if(q == p) L.first = nullptr;
        else
        {
            while(q != nullptr && q->next != p)
            {
                q = q->next;
            }
            q->next = p->next;
            p->next = nullptr;
        }
        cout << "Berhasil menghapus Mata Kuliah '" << p->info.subjectName << "' dengan kode '" << p->info.subjectCode << "'" << endl;
    }
    removeSubject(L);
}

// Option 5

void createMaterial(adrParent p)
{
    adrChild c = new child;
    c->next = nullptr;
    c->prev = nullptr;

    cout << "Materi yang mau ditambahkan ke dalam " << p->info.subjectName << ": ";
    cin >> c->info;

    insertChildLast(p->info.materials, c);
}

void removeMaterial(adrParent p)
{
    childInfo material;
    ParentList L;
    adrChild q, r;

    L.first = createElmParents(p->info);
    displayTableSubjects(L);

    cout << "Materi yang akan dihapus: ";
    cin >> material;

    q = p->info.materials;
    r = p->info.materials;
    while(r != nullptr && r->info != material)
    {
        q = r;
        r = r->next;
    }

    clearScreen();
    if(r == nullptr) cout << "Tidak ada materi bernama: " << material << endl;
    else if(r->next == nullptr && r->prev == nullptr) p->info.materials = nullptr;
    else if(r->next == nullptr)
    {
        q->next = nullptr;
        r->prev = nullptr;
    }
    else if(r->prev == nullptr)
    {
        p->info.materials = r->next;
        p->info.materials->prev = nullptr;
        r->next = nullptr;
    }
    else
    {
        q->next = r->next;
        r->next->prev = q;
        r->next = nullptr;
        r->prev = nullptr;
    }
}

void changeSubjectName(adrParent p)
{
    cout << "Silakan ubah nama mata kuliah berikut:" << endl;
    cout << p->info.subjectName << " --> ";
    cin >> p->info.subjectName;
}

void changeSubjectSCU(adrParent p)
{
    int newSCU;
    cout << "Silakan ubah SKS mata kuliah " << p->info.subjectName << ":" << endl;
    cout << p->info.scu << " --> ";
    cin >> newSCU;

    if(newSCU > 0) p->info.scu = newSCU;
    else
    {
        clearScreen();
        cout << "Anda tidak bisa mengubah SKS menjadi 0 ke bawah!" << endl;
        changeSubjectSCU(p);
    }
}

void manageSubject(adrParent p)
{
    string select;
    ParentList L;
    L.first = createElmParents(p->info);
    displayTableSubjects(L);

    cout << "Apa yang mau anda lakukan:" << endl;
    cout << "1). Perbarui Nama" << endl;
    cout << "2). Perbarui SKS" << endl;
    cout << "3). Tambah Materi" << endl;
    cout << "4). Hapus Materi" << endl;
    cout << "5). Hapus Nama" << endl;
    cout << "6). Keluar" << endl;
    cout << "Pilihan anda: ";
    cin >> select;

    clearScreen();
    if(select == "6") return;
    else if(select == "1") changeSubjectName(p);
    else if(select == "2") changeSubjectSCU(p);
    else if(select == "3") createMaterial(p);
    else if(select == "4") removeMaterial(p);
    else if(select == "5") p->info.subjectName = "";

    clearScreen();
    manageSubject(p);
}

void selectSubject(ParentList &L)
{
    string query;
    adrParent p;
    ParentList results;

    displayTableSubjects(L);
    cout << "Masukkan kode, nama, atau materi MK yang hendak anda atur (ketik 'exit' jika hendak kembali ke halaman utama): ";
    cin >> query;

    if(query == "exit")
    {
        clearScreen();
        return;
    }

    p = searchParentsBySubjectCode(L, query);
    results = searchParentsBySubjectName(L, query);

    if(p == nullptr && !isParentListEmpty(results))
    {
        clearScreen();
        if(results.first->next != nullptr)
        {
            displayTableSubjects(results);
            cout << "Masukkan kode salah-satu dari " << countSubjects(results.first) << " MK berikut: ";
            cin >> query;
            p = searchParentsBySubjectCode(L, query);
        }
        else p = searchParentsBySubjectCode(L, results.first->info.subjectCode);
    }

    results = searchParentsBySubjectMaterials(L, query);
    if(p == nullptr && !isParentListEmpty(results))
    {
        clearScreen();
        if(results.first->next != nullptr)
        {
            displayTableSubjects(results);
            cout << "Masukkan kode salah-satu dari " << countSubjects(results.first) << " MK berikut: ";
            cin >> query;
            p = searchParentsBySubjectCode(L, query);
        }
        else p = searchParentsBySubjectCode(L, results.first->info.subjectCode);
    }

    clearScreen();
    if(p == nullptr) cout << "Anda mencari '" << query << "' yang tidak ada di dalam list katalog!" << endl;
    else manageSubject(p);
    selectSubject(L);
}

// Option 4

void registerNewSubject(ParentList &L)
{
    int select;
    adrParent p;
    parentInfo info;

    cout << "=== DAFTAR MATA KULIAH ===" << endl;
    cout << "Kode Mata Kuliah (dilarang menggunakan 'exit' sebagai kode): ";
    cin >> info.subjectCode;

    if(info.subjectCode == "exit")
    {
        clearScreen();
        registerNewSubject(L);
        return;
    }

    info.materials = nullptr;
    p = searchParentsBySubjectCode(L, info.subjectCode);
    select = 1;

    if(p != nullptr)
    {
        cout << "Mata Kuliah dengan kode '" << info.subjectCode << "' sudah terdaftar!" << endl;
        cout << "Apakah anda mau:" << endl;
        cout << "1). Meneruskan dan mengganti nama dan jumlah SKS mata kuliah tersebut." << endl;
        cout << "2). Memperbarui data materi pada mata kuliah tersebut." << endl;
        cout << "3). Membatalkan proses saat ini." << endl;
        cout << "Pilihan anda: ";
        cin >> select;
    }

    if(select == 1)
    {
        if(p != nullptr)
        {
            clearScreen();
            cout << "=== DAFTAR MATA KULIAH ===" << endl;
            cout << "Kode Mata Kuliah: " << info.subjectCode << endl;
        }
        cout << "Nama Mata Kuliah: ";
        cin >> info.subjectName;
        cout << "Banyak SKS: ";
        cin >> info.scu;

        if(p != nullptr)
        {
            p->info.subjectCode = info.subjectCode;
            p->info.subjectName = info.subjectName;
            p->info.scu = info.scu;
        }
        else insertParentsLast(L, createElmParents(info));
        clearScreen();
    }
    else if(select == 2)
    {
        clearScreen();
        manageSubject(p);
    }
    else if(select == 3) clearScreen();
}

// Option 3

void viewSubjectsBasedOnMaterialsCount(ParentList L)
{
    int x;
    string confirmation;
    adrParent p = L.first;
    ParentList tempList;

    createParentList(tempList);
    cout << "Jumlah Materi dari mata kuliah yang hendak anda lihat: ";
    cin >> x;

    while(p != nullptr)
    {
        if(subjectMaterialsCount(p->info.materials) == x) insertParentsLast(tempList, createElmParents(p->info));
        p = p->next;
    }

    clearScreen();
    viewCatalog(tempList, 0, 5);
}

// Option 2

void viewSubjectsBasedOnSCUCount(ParentList L)
{
    int x;
    string confirmation;
    adrParent highest, lowest, p;
    ParentList tempList;

    p = L.first;
    createParentList(tempList);
    cout << "Jumlah SKS dari mata kuliah yang hendak anda lihat: ";
    cin >> x;

    while(p != nullptr)
    {
        if(p->info.scu == x) insertParentsLast(tempList, createElmParents(p->info));
        p = p->next;
    }
    clearScreen();
    viewCatalog(tempList, 0, 5);
}

// Option 1

void viewCatalog(ParentList L, int start, int countElm)
{
    int i, n;
    string confirmation;
    adrParent p;
    ParentList tempList, highest,lowest;
    createParentList(tempList);

    n = 0;
    p = L.first;
    while(p != nullptr)
    {
        p = p->next;
        n++;
    }

    i = 0;
    p = L.first;
    while(p != nullptr && i < start)
    {
        p = p->next;
        i++;
    }

    i = 0;
    while(p != nullptr && i < 5)
    {
        insertParentsLast(tempList, createElmParents(p->info));
        p = p->next;
        i++;
    }

    cout << "Halaman: " << ceil(start / 5) + 1 << "/" << ceil(n / 5) + 1 << endl;
    displayTableSubjects(tempList);

    cout << "\n" << "+------------+------------+" << endl;

    cout << "| ";
    cout << setw(10) << "Total MK";
    cout << " | ";
    cout << setw(10) << countSubjects(L.first);
    cout << " |" << endl;

    cout << "+------------+------------+" << endl;

    cout << "| ";
    cout << setw(10) << "Jumlah SKS";
    cout << " | ";
    cout << setw(10) << sumOfSubjectSCU(L.first);
    cout << " |" << endl;

    cout << "+------------+------------+" << endl;
    cout << endl;

    createParentList(lowest);
    if(isParentListEmpty(L)) p = nullptr;
    else {
        insertParentsLast(lowest, createElmParents(L.first->info));
        p = L.first->next;
    }
    while(p != nullptr)
    {
        if(p->info.scu == lowest.first->info.scu) insertParentsLast(lowest, createElmParents(p->info));
        else if(p->info.scu < lowest.first->info.scu)
        {
            createParentList(lowest);
            insertParentsLast(lowest, createElmParents(p->info));
        }
        p = p->next;
    }

    createParentList(highest);
    if(isParentListEmpty(L)) p = nullptr;
    else {
        insertParentsLast(highest, createElmParents(L.first->info));
        p = L.first->next;
    }
    while(p != nullptr)
    {
        if(p->info.scu == highest.first->info.scu) insertParentsLast(highest, createElmParents(p->info));
        else if(p->info.scu > highest.first->info.scu)
        {
            createParentList(highest);
            insertParentsLast(highest, createElmParents(p->info));
        }
        p = p->next;
    }

    cout << "+---------------------------+---------------------+--------------------+" << endl;

    cout << "| ";
    cout << setw(25) << "SKS Tertinggi";
    cout << " | ";
    if(isParentListEmpty(highest)) cout << setw(19) << "<Nama MK>" << " | " << setw(18) << "<Jumlah SKS>";
    else
    {
        cout << setw(19) << highest.first->info.subjectName + " (" + highest.first->info.subjectCode + ")" << " | " << setw(18) << highest.first->info.scu;
        cout << " |" << endl;

        p = highest.first->next;
        while(p != nullptr)
        {
            cout << "| ";
            cout << setw(25) << "";
            cout << " | ";
            cout << setw(19) << p->info.subjectName + " (" + p->info.subjectCode + ")" << " | " << setw(18) << "";
            cout << " |" << endl;
            p = p->next;
        }
    }

    cout << "+---------------------------+---------------------+--------------------+" << endl;

    cout << "| ";
    cout << setw(25) << "SKS Terendah";
    cout << " | ";
    if(isParentListEmpty(lowest)) cout << setw(19) << "<Nama MK>" << " | " << setw(18) << "<Jumlah SKS>";
    else
    {
        cout << setw(19) << lowest.first->info.subjectName + " (" + lowest.first->info.subjectCode + ")" << " | " << setw(18) << lowest.first->info.scu;
        cout << " |" << endl;

        p = lowest.first->next;
        while(p != nullptr)
        {
            cout << "| ";
            cout << setw(25) << "";
            cout << " | ";
            cout << setw(19) << p->info.subjectName + " (" + p->info.subjectCode + ")" << " | " << setw(18) << "";
            cout << " |" << endl;
            p = p->next;
        }
    }
    cout << "+---------------------------+---------------------+--------------------+" << endl;

    cout << "Ketik 'next'/'prev' untuk melihat halaman sebelum atau setelah atau selain itu untuk kembali ke halaman utama: ";
    cin >> confirmation;

    clearScreen();
    if(confirmation == "next")
    {
        if(countElm >= n) viewCatalog(L, start, countElm);
        else viewCatalog(L, start + 5, countElm + 5);
    }
    else if(confirmation == "prev")
    {
        if(start <= 0) viewCatalog(L, 0, 5);
        else viewCatalog(L, start - 5, countElm - 5);
    }
}

// Main Menu

void mainMenu(string &select)
{
    cout << "=== HALAMAN UTAMA ===" << endl;
    cout << "Selamat datang di platform Katalog Kuliah Online! Apa yang mau anda lakukan:" << endl;
    cout << "1). Lihat Daftar Mata Kuliah Online" << endl;
    cout << "2). Lihat Daftar Mata Kuliah Online berdasarkan jumlah SKS" << endl;
    cout << "3). Lihat Daftar Mata Kuliah Online berdasarkan jumlah Materi" << endl;
    cout << "4). Daftarkan Mata Kuliah Online" << endl;
    cout << "5). Cari untuk melihat/perbarui Mata Kuliah Online" << endl;
    cout << "6). Hapus Mata Kuliah Online" << endl;
    cout << "7). Exit" << endl;
    cout << "Silakan pilih: ";
    cin >> select;
    clearScreen();
}
