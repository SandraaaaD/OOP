#include <iostream>
#include <cstring>
using namespace std;

class Agol
{
private:
    int stepeni;
    int minuti;
    int sekundi;
public:
    //Agol();

    /*void set(int _stepeni,int _minuti,int _sekudni)
    {
        if(_stepeni>0 && _minuti>0 && _sekudni>0)
        {
            stepeni=_stepeni;
            minuti=_minuti;
            sekundi=_sekudni;
        }
        else
        {
            cout<<"Greshen parametar"<<endl;
        }
    }*/
    void set(int _stepeni,int _minuti,int _sekudni)
    {
        stepeni=_stepeni;
        minuti=_minuti;
        sekundi=_sekudni;
    }

    int vo_sekundi()
    {
        return sekundi+minuti*60+stepeni*3600;
    }

    bool proverka(int _stepeni,int _minuti,int _sekudni)
    {
        if(_stepeni>0 && _minuti>0 && _sekudni>0)
            return true;
        else
            return false;
    }
};

int main()
{
    Agol a;
    int stepeni;
    int minuti;
    int sekundi;
    cin>>stepeni>>minuti>>sekundi;
    if(a.proverka(stepeni,minuti,sekundi))
    {
        a.set(stepeni,minuti,sekundi); //pretezhno seteri posbeno prajmen da ne ni pritrebat posle ne vaka
    }
    else
    {
        cout<<"Greshen parametar";
        return 0;
    }

    cout<<a.vo_sekundi();
    return 0;
}