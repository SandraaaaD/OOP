#include <iostream>
#include <cstring>
using namespace std;

class Email
{
private:
    char sender[50];
    char reciever[50];
    char subject[100];
    char body[300];
public:
    Email(char _sender[]="sandradamceva@gmail.com",char _reciever[]="janajanevska@outlook.com",char _subject[]="Disciplinska merka",char _body[]="Te kaznija deka prepishavshe")
    {
        strcpy(sender,_sender);
        strcpy(reciever,_reciever);
        strcpy(subject,_subject);
        strcpy(body,_body);
    }

    void print_email()
    {
        cout<<"Sender: "<<sender<<endl;
        cout<<"Reciever: "<<reciever<<endl;
        cout<<"------------------"<<endl;
        cout<<"Subject: "<<subject<<endl;
        cout<<"----------------------------------"<<endl;
        cout<<"Body: "<<body<<endl;
    }

    friend bool validen_email(Email email);
};

/*bool validen_email(char rechenica[300]) //potochno
{
    bool validnost= false;
    for(int i=0;i< strlen(rechenica);i++)
    {
        if(rechenica[i]=='@')
        {
            for(int j=i;j< strlen(rechenica);j++)
            {
                if(rechenica[j]=='.')
                {
                    validnost= true;

                }

            }

        }
    }
    return validnost;
}*/

bool validen_email(Email email)
{
    bool validnost= false;
    for(int i=0;i< strlen(email.sender);i++)
    {
        if(email.sender[i]=='@')
        {
            for(int j=i;j< strlen(email.sender);j++)
            {
                if(email.sender[j]=='.')
                {
                    validnost= true;

                }

            }

        }
    }
    return validnost;
}

int main()
{
    char sender[50];
    char reciever[50];
    char subject[100];
    char body[300];
    cin.getline(sender,50);


    if(validen_email(sender)== true)
    {
        cin.getline(reciever,50);
        cin.getline(subject,100);
        cin.getline(body,300);
        Email email(sender,reciever,subject,body);
        email.print_email();
    }
    else
        cout<<"Nevaliden isprakjach!"<<endl;
    return 0;
}

