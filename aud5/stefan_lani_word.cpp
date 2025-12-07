#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

void mali_bukvi(char *zbor)
{
    for(int i=0;i< strlen(zbor);i++)
        zbor[i]= tolower(zbor[i]);
}

class Word
{
    char *content;
    int frequency;

    void copy(const Word &other)
    {
        content=new char[strlen(other.content)+1]; //jas bez this site
        strcpy(content,other.content);
        frequency=other.frequency;
    }

public:
    Word(char *content=" ",int frequency=1)
    {
        this->content=new char[strlen(content)+1];
        strcpy(this->content,content);
        this->frequency=frequency;
    }

    Word(const Word &other)
    {
        copy(other);
    }

    Word & operator = (const Word &other)
    {
        if(this!=&other)
        {
            delete [] content;
            copy(other);
        }
        return *this;
    }

    ~Word()
    {
        delete []content;
    }

    void print()
    {
        cout<<"Word: "<<content<<"("<<frequency<<")"<<endl;
    }

    void increaseFrequency()
    {
        frequency++;
    }

    bool equals(const Word & w)
    {
        mali_bukvi(w.content);
        mali_bukvi(content);
        return strcmp(content,w.content);
    }

    friend class Text;

};

class Text
{
    Word * words;
    int n;

    void copy(const Text & other)
    {
        n=other.n;
        words=new Word[other.n];
        for(int i=0;i<n;i++)
            words[i]=other.words[i];
    }

public:
    Text()
    {
        n=0;
        words=new Word[n];
    }

    Text(const Text & other)
    {
        copy(other);
    }

    Text & operator =(const Text & other)
    {
        if(this!=&other)
        {
            delete [] words;
            copy(other);
        }
        return *this;
    }

    ~Text()
    {
        delete [] words;
    }

    void addWord(const Word & w)
    {
        for(int i=0;i<n;i++)
        {
            if(words[i].equals(w)!=0) //zapishi
            {
                words[i].increaseFrequency();
                break;
            }
            else
            {
                Word *temp=new Word[n+1];
                for(int j=0;j<n;j++)
                {
                    temp[j]=words[j];
                }

                delete [] words;
                words=temp;

                words[n]=w;
                n++;
            }
        }
    }

    int getFrequencyFor(char * word)
    {
        for(int i=0;i<n;i++)
        {
            if(words[i].equals(word)==0)
                words[i].frequency;
        }
    }




};

int main()
{
    Word z("jas",0);
    Word g("Jas",0);
    cout<<z.equals(g);
    return 0;
}