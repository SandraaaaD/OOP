#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class Image
{
protected:
    char *ime_sl;
    char ime_korisnik[50];
    int shirina;
    int visina;
public:
    Image(char *ime_sl="untitled", char *ime_korisnik="unknown", int shirina=800, int visina=800)
    {
        this->ime_sl=new char [strlen(ime_sl)+1];
        strcpy(this->ime_sl,ime_sl);
        strcpy(this->ime_korisnik,ime_korisnik);
        this->shirina=shirina;
        this->visina=visina;
    }

    virtual int fileSize()
    {
        return visina*shirina*3;
    }

    friend ostream & operator << (ostream & out,Image & i)
    {
        return out<<i.ime_sl<<" "<<i.ime_korisnik<<" "<<i.fileSize()<<endl;
    }

    bool operator > (Image & other)
    {
        return fileSize()>other.fileSize();
    }


};

class TransparentImage :public Image
{
protected:
    bool transparentnost;
public:
    TransparentImage(char *ime_sl="untitled", char *ime_korisnik="unknown", int shirina=800, int visina=800,bool transparentnost=1) : Image(ime_sl,ime_korisnik,shirina,visina)
    {
        this->transparentnost=transparentnost;
    }

    virtual int fileSize()
    {
        if(transparentnost)
            return visina*shirina*4;
        else
            return visina*shirina + (visina*shirina)/8;
    }

};


class Folder
{
protected:
    char ime_folder[100];
    char ime_korisnik_folder[100];
    Image *sliki[100];
    int br_sliki;
public:
    Folder(char *ime_folder="", char *ime_korisnik_folder="")
    {
        br_sliki=0;
        strcpy(this->ime_folder,ime_folder);
        strcpy(this->ime_korisnik_folder,ime_korisnik_folder);
    }

    int folderSize()
    {
        int suma=0;
        for(int i=0;i<br_sliki;i++)
            suma+=sliki[i]->fileSize();
        return suma;
    }

    Image *getMaxFile()  //ti vika da vrati pokazhuvach kon max file zato *
    {
        int max_i=0;
        for(int i=1;i<br_sliki;i++)
        {
            if(*sliki[i]>*sliki[max_i])
                max_i=i;
        }

        return sliki[max_i]; //ako ne beshe gore * ke beshe tuka
    }

    Folder & operator +=(Image &image)
    {
        //netreba temp oti ne e dinamichka

        sliki[br_sliki]=&image; //treba so adresa
        br_sliki++;

        return *this;
    }

    friend ostream & operator << (ostream & out,Folder & f)
    {
        out<<f.ime_folder<<" "<<f.ime_korisnik_folder<<endl;
        out<<"--"<<endl;
        for(int i=0;i<f.br_sliki;i++)
            out<<*f.sliki[i];                       //so * za da pristapish
        out<<"--"<<endl;
        out<<"Folder size: "<<f.folderSize()<<endl;
        return out;
    }

    Image* operator[](int index)           //vaka izgleda operator ko ke ti rechi vrati pokazhuvach
    {
        return sliki[index];
    }

};


Folder &max_folder_size(Folder * folders, int n) //zoshto so adresa
{
    int max_i=0;
    for(int i=1;i<n;i++)
    {
        if(folders[i].folderSize()>folders[max_i].folderSize())
            max_i=i;
    }
    return folders[max_i];
}






int main() {

    int tc; // Test Case

    char name[255];
    char user_name[51];
    int w, h;
    bool tl;

    cin >> tc;

    if (tc == 1) {
        // Testing constructor(s) & operator << for class File

        cin >> name;
        cin >> user_name;
        cin >> w;
        cin >> h;


        Image f1;

        cout << f1;

        Image f2(name);
        cout << f2;

        Image f3(name, user_name);
        cout << f3;

        Image f4(name, user_name, w, h);
        cout << f4;
    } else if (tc == 2) {
        // Testing constructor(s) & operator << for class TextFile
        cin >> name;
        cin >> user_name;
        cin >> w >> h;
        cin >> tl;

        TransparentImage tf1;
        cout << tf1;

        TransparentImage tf4(name, user_name, w, h, tl);
        cout << tf4;
    }

    else if (tc==3){
        // Testing constructor(s) & operator << for class Folder
        cin >> name;
        cin >> user_name;

        Folder f3(name, user_name);
        cout<< f3;
    }

    else if (tc==4){
        // Adding files to folder
        cin >> name;
        cin >> user_name;

        Folder dir(name, user_name);

        Image * f;
        TransparentImage *tf;

        int sub, fileType;

        while (1){
            cin >> sub; // Should we add subfiles to this folder
            if (!sub) break;

            cin >>fileType;
            if (fileType == 1){ // Reading File
                cin >> name;
                cin >> user_name;
                cin >> w >> h;
                f = new Image(name,user_name, w, h);
                dir += *f;
            }
            else if (fileType == 2){
                cin >> name;
                cin >> user_name;
                cin >> w >> h;
                cin >> tl;
                tf = new TransparentImage(name,user_name, w, h, tl);
                dir += *tf;
            }
        }
        cout<<dir;
    }
    else if(tc==5){
        // Testing getMaxFile for folder

        cin >> name;
        cin >> user_name;

        Folder dir(name, user_name);

        Image* f;
        TransparentImage* tf;

        int sub, fileType;

        while (1){
            cin >> sub; // Should we add subfiles to this folder
            if (!sub) break;

            cin >>fileType;
            if (fileType == 1){ // Reading File
                cin >> name;
                cin >> user_name;
                cin >> w >> h;
                f = new Image(name,user_name, w, h);
                dir += *f;
            }
            else if (fileType == 2){
                cin >> name;
                cin >> user_name;
                cin >> w >> h;
                cin >> tl;
                tf = new TransparentImage(name,user_name, w, h, tl);
                dir += *tf;
            }
        }
        cout<< *(dir.getMaxFile());
    }

    else if(tc==6){
        // Testing operator [] for folder

        cin >> name;
        cin >> user_name;

        Folder dir(name, user_name);

        Image* f;
        TransparentImage* tf;

        int sub, fileType;

        while (1){
            cin >> sub; // Should we add subfiles to this folder
            if (!sub) break;

            cin >>fileType;
            if (fileType == 1){ // Reading File
                cin >> name;
                cin >> user_name;
                cin >> w >> h;
                f = new Image(name,user_name, w, h);
                dir += *f;
            }
            else if (fileType == 2){
                cin >> name;
                cin >> user_name;
                cin >> w >> h;
                cin >> tl;
                tf = new TransparentImage(name,user_name, w, h, tl);
                dir += *tf;
            }
        }

        cin >> sub; // Reading index of specific file
        cout<< *dir[sub];
    }

    else if(tc==7){
        // Testing function max_folder_size
        int folders_num;

        Folder dir_list[10];

        Folder dir;
        cin >> folders_num;

        for (int i=0; i<folders_num; ++i){
            cin >> name;
            cin >> user_name;
            dir = Folder(name, user_name);


            Image* f;
            TransparentImage *tf;

            int sub, fileType;

            while (1){
                cin >> sub; // Should we add subfiles to this folder
                if (!sub) break;

                cin >>fileType;
                if (fileType == 1){ // Reading File
                    cin >> name;
                    cin >> user_name;
                    cin >> w >> h;
                    f = new Image(name,user_name, w, h);
                    dir += *f;
                }
                else if (fileType == 2){
                    cin >> name;
                    cin >> user_name;
                    cin >> w >> h;
                    cin >> tl;
                    tf = new TransparentImage(name,user_name, w, h, tl);
                    dir += *tf;
                }
            }
            dir_list[i] = dir;
        }

        cout<<max_folder_size(dir_list, folders_num);
    }
    return 0;
}