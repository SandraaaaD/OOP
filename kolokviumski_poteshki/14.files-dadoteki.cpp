#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

enum Extension{
    txt,
    pdf,
    exe
};
class File
{
    char *ime_dadoteka;
    Extension ekstenzija;
    char *ime_sopstvenik;
    int golemina_mb;

    void copy(const File & other)
    {
        ime_dadoteka=new char[strlen(other.ime_dadoteka)+1];
        strcpy(ime_dadoteka,other.ime_dadoteka);
        ekstenzija=other.ekstenzija;
        ime_sopstvenik=new char[strlen(other.ime_sopstvenik)+1];
        strcpy(ime_sopstvenik,other.ime_sopstvenik);
        golemina_mb=other.golemina_mb;
    }
public:
    File(char *ime_dadoteka=" ",  char *ime_sopstvenik=" ", int golemina_mb=0,Extension ekstenzija=txt)
    {
        this->ime_dadoteka=new char[strlen(ime_dadoteka)+1];
        strcpy(this->ime_dadoteka,ime_dadoteka);
        this->ekstenzija=ekstenzija;
        this->ime_sopstvenik=new char[strlen(ime_sopstvenik)+1];
        strcpy(this->ime_sopstvenik,ime_sopstvenik);
        this->golemina_mb=golemina_mb;
    }

    File(const File & other)
    {
        copy(other);
    }

    File & operator = (const File & other)
    {
        if(this!=&other)
        {
            delete [] ime_dadoteka;
            delete [] ime_sopstvenik;
            copy(other);
        }
        return *this;
    }

    ~File()
    {
        delete [] ime_dadoteka;
        delete [] ime_sopstvenik;
    }

    friend ostream & operator << (ostream & out,const File file)
    {
        out<<file.ime_dadoteka<<file.ekstenzija<<" "<<file.ime_sopstvenik<<" "<<file.golemina_mb<<endl;
        return out;
    }

    void print()
    {
        cout<<"File name: "<<ime_dadoteka<<".";
        if(ekstenzija==0)
            cout<<"txt";
        else if(ekstenzija==1)
            cout<<"pdf";
        else
            cout<<"exe";
        cout<<endl;
        cout<<"File owner: "<<ime_sopstvenik<<endl;
        cout<<"File size: "<<golemina_mb<<endl;
    }


    bool equals(const File & other)
    {
        if(strcmp(ime_dadoteka,other.ime_dadoteka)==0 && strcmp(ime_sopstvenik,other.ime_sopstvenik)==0 && ekstenzija==other.ekstenzija)
            return true;
        else
            return false;
    }

    bool equalsType(const File & that)
    {
        if(ekstenzija==that.ekstenzija)
            return true;
        else
            return false;
    }
};

class Folder
{
    char *ime_direktorium;
    int br_files;
    File *files;

    void copy(const Folder & other)
    {
        ime_direktorium=new char[strlen(other.ime_direktorium)+1];
        strcpy(ime_direktorium,other.ime_direktorium);
        br_files=other.br_files;
        files=new File[other.br_files];
        for(int i=0;i<other.br_files;i++) //
        {
            files[i]=other.files[i];
        }

    }
public:
    Folder(char *ime_direktorium=" ")
    {
        this->ime_direktorium=new char[strlen(ime_direktorium)+1];
        strcpy(this->ime_direktorium,ime_direktorium);
        this->br_files=0;
        files=new File[br_files];
    }

    Folder(const Folder & other)
    {
        copy(other);
    }

    Folder & operator = (const Folder & other)
    {
        if(this!=&other)
        {
            delete [] ime_direktorium;
            delete [] files;
            copy(other);
        }
        return *this;
    }

    void print()
    {
        cout<<ime_direktorium<<" "<<br_files<<endl;
        for(int i=0;i<br_files;i++)
        {
            cout<<files[i];
            files[i].print();
        }
    }

    //Folder & operator += (File & f) +*this
    void add(const File & file)
    {
        File *temp=new File[br_files+1];
        for(int i=0;i<br_files;i++)
            temp[i]=files[i];

        temp[br_files]=file;
        br_files++;

        delete [] files;
        files=temp;

    }

    //Folder & operator -= (File & f) +*this
    void remove(const File & file)
    {
        int brojac_za_brisenje=0;
        for(int i=0;i<br_files;i++)
        {
            if(files[i].equals(file))
                brojac_za_brisenje++;
        }

        File *temp=new File[br_files-brojac_za_brisenje];
        int j=0;
        for(int i=0;i<br_files;i++)
        {
            if(!files[i].equals(file))
            {
               temp[j]=files[i];
               j++;
            }
        }
        br_files-=brojac_za_brisenje;

        delete [] files;
        files=temp;
    }
};

int main()
{
    /*File file1("kkk",Extension(1),"jas",2);
    File file2("jjj",Extension(2),"ti",10);
   // cout<<file1.equals(file2);
    Folder folder;
    folder+=file1;
    folder+=file2;
    folder.print();
    cout<<endl;
    folder-=file1;
    folder.print();
    return 0;*/

    char fileName[20];
    char fileOwner[20];
    int ext;
    int fileSize;

    int testCase;
    cin >> testCase;
    if (testCase == 1) {
        cout << "======= FILE CONSTRUCTORS AND = OPERATOR =======" << endl;
        cin >> fileName;
        cin >> fileOwner;
        cin >> fileSize;
        cin >> ext;

        File created = File(fileName, fileOwner, fileSize, (Extension) ext);
        File copied = File(created);
        File assigned = created;

        cout << "======= CREATED =======" << endl;
        created.print();
        cout << endl;
        cout << "======= COPIED =======" << endl;
        copied.print();
        cout << endl;
        cout << "======= ASSIGNED =======" << endl;
        assigned.print();
    }
    else if (testCase == 2) {
        cout << "======= FILE EQUALS & EQUALS TYPE =======" << endl;
        cin >> fileName;
        cin >> fileOwner;
        cin >> fileSize;
        cin >> ext;

        File first(fileName, fileOwner, fileSize, (Extension) ext);
        first.print();

        cin >> fileName;
        cin >> fileOwner;
        cin >> fileSize;
        cin >> ext;

        File second(fileName, fileOwner, fileSize, (Extension) ext);
        second.print();

        cin >> fileName;
        cin >> fileOwner;
        cin >> fileSize;
        cin >> ext;

        File third(fileName, fileOwner, fileSize, (Extension) ext);
        third.print();

        bool equals = first.equals(second);
        cout << "FIRST EQUALS SECOND: ";
        if (equals)
            cout << "TRUE" << endl;
        else
            cout << "FALSE" << endl;

        equals = first.equals(third);
        cout << "FIRST EQUALS THIRD: ";
        if (equals)
            cout << "TRUE" << endl;
        else
            cout << "FALSE" << endl;

        bool equalsType = first.equalsType(second);
        cout << "FIRST EQUALS TYPE SECOND: ";
        if (equalsType)
            cout << "TRUE" << endl;
        else
            cout << "FALSE" << endl;

        equalsType = second.equals(third);
        cout << "SECOND EQUALS TYPE THIRD: ";
        if (equalsType)
            cout << "TRUE" << endl;
        else
            cout << "FALSE" << endl;

    }
    else if (testCase == 3) {
        cout << "======= FOLDER CONSTRUCTOR =======" << endl;
        cin >> fileName;
        Folder folder(fileName);
        folder.print();

    }
    else if (testCase == 4) {
        cout << "======= ADD FILE IN FOLDER =======" << endl;
        char name[20];
        cin >> name;
        Folder folder(name);

        int iter;
        cin >> iter;

        while (iter > 0) {
            cin >> fileName;
            cin >> fileOwner;
            cin >> fileSize;
            cin >> ext;

            File file(fileName, fileOwner, fileSize, (Extension) ext);
            folder.add(file);
            iter--;
        }
        folder.print();
    }
    else {
        cout << "======= REMOVE FILE FROM FOLDER =======" << endl;
        char name[20];
        cin >> name;
        Folder folder(name);

        int iter;
        cin >> iter;

        while (iter > 0) {
            cin >> fileName;
            cin >> fileOwner;
            cin >> fileSize;
            cin >> ext;

            File file(fileName, fileOwner, fileSize, (Extension) ext);
            folder.add(file);
            iter--;
        }
        cin >> fileName;
        cin >> fileOwner;
        cin >> fileSize;
        cin >> ext;

        File file(fileName, fileOwner, fileSize, (Extension) ext);
        folder.remove(file);
        folder.print();
    }
    return 0;
}