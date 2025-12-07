#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
#include <string>
using namespace std;

class ExistingGame
{
public:
    void message()
    {
        cout<<"The game is already in the collection"<<endl;
    }
};

class Game
{
protected:
    string ime;
    float cena;
    bool rasprodazhba;
public:
    Game(string ime="", float cena=0, bool rasprodazhba=0)
    {
        this->ime=ime;
        this->cena=cena;
        this->rasprodazhba=rasprodazhba;
    }

    bool operator == (Game & other)
    {
        return ime==other.ime;
    }

    friend istream & operator >> (istream & in,Game & g) //zapishi vtet
    {
        in.get();
        getline(cin,g.ime);
        in>>g.cena>>g.rasprodazhba;
        return in;
    }

    friend ostream & operator << (ostream & out,Game g)
    {
        out<<"Game: "<<g.ime<<", regular price: $"<<g.cena;
        if(g.rasprodazhba)
            out<<", bought on sale";
        out<<endl;
        return out;
    }

    bool isRasprodazhba()
    {
        return rasprodazhba;
    }

    virtual float get_price(){
        if (rasprodazhba){
            return cena * 0.7;
        }

        return cena;
    }

    float getCena(){
        return cena;
    }

    string &getIme(){
        return ime;
    }


};

class SubscriptionGame :public Game
{
    float mesechen_nadomestok;
    int mesec;
    int godina;
public:
    SubscriptionGame(string ime="", float cena=0, bool rasprodazhba=0, float mesechen_nadomestok=0, int mesec=0, int godina=0) : Game(ime, cena, rasprodazhba)
    {
        this->mesechen_nadomestok=mesechen_nadomestok;
        this->mesec=mesec;
        this->godina=godina;
    }


    friend istream & operator >> (istream & in,SubscriptionGame & g)
    {
        in.get();
        getline(cin,g.ime);
        in>>g.cena>>g.rasprodazhba>>g.mesechen_nadomestok>>g.mesec>>g.godina;
        return in;
    }


    friend ostream & operator << (ostream & out,SubscriptionGame g) //zapishi reiskoristvanje
    {
        /*Game * tmp = dynamic_cast<Game*>(&sg);
          out << *tmp;
          out<<", monthly fee: $"<< sg.monthly_fee
          <<", purchased: "<< sg.month << "-" << sg.year<<endl;*/ //so reiskoristvanje operator <<

        out<<"Game: "<<g.ime<<", regular price: $"<<g.cena;
        if(g.rasprodazhba)
            out<<", bought on sale";
        out<<", monthly fee: $"<<g.mesechen_nadomestok<<", purchased: "<<g.mesec<<"-"<<g.godina<<endl;
        return out;
    }


    virtual float get_price()
    {
        /*float c = Game::get_price();

        int months=0;
        if (godina<2018){
            months = (12 - this->godina) + (2017 - godina)*12 + 5;
        }
        else {
            months = 5 - this->mesec;
        }

        c += months * mesechen_nadomestok;

        return c;*/

        float cena = Game::getCena();   //im a genious vidi ko ke povtorvash
        if(godina==2018)
            cena+=(5-mesec)*mesechen_nadomestok;
        else
            cena+=((12-mesec+1)*mesechen_nadomestok)+((2018-godina-1)*mesechen_nadomestok)+(5-mesec)*mesechen_nadomestok;
        return cena;
    }
};

class User
{
    string kor_ime;
    Game ** igri;
    int br_igri;
public:
    User(string kor_ime)
    {
        this->kor_ime=kor_ime;
        br_igri=0;
        this->igri=new Game * [this->br_igri];
    }

    User & operator += (Game & g)
    {
        for(int i=0;i<br_igri;i++)
        {
            if(*igri[i]==g)//vidi pak
                throw ExistingGame();
        }

        Game ** temp=new Game * [br_igri+1];
        for(int i=0;i<br_igri;i++)
        {
            temp[i]=igri[i];
        }

        temp[br_igri]=&g;
        br_igri++;

        delete [] igri;
        igri=temp;

        return *this;
    }

    /*User &operator+=(Game &ob) {
        for (int i = 0; i < br_igri; ++i) {
            if (igri[i]->getIme()==ob.getIme()) throw ExistingGame();
        }


        Game **temp = new Game*[br_igri + 1];
        for (int i = 0; i < br_igri; ++i) {
            temp[i] = igri[i];
        }
        SubscriptionGame *ptr = dynamic_cast<SubscriptionGame*>(&ob);
        if (ptr){
            temp[br_igri++] = new SubscriptionGame(*ptr);
        }
        else {
            temp[br_igri++] = new Game(ob);
        }
        //temp[n++] = ob;
        igri = temp;
        return *this;
    }*/


    double total_spent() //ako beshe bez funkc gore trebashe obichno nesh virtuelno za da e i posle so casted metodite
    {
        double suma=0.0;
        for(int i=0;i<br_igri;i++)
        {
            suma+=igri[i]->get_price();
        }
        return suma;
    }

    /*friend ostream & operator << (ostream & out,User u)
    {
        out<<endl;
        out<<"User: "<<u.kor_ime<<endl;
        for(int i=0;i<u.br_igri;i++)
            out<<"- "<<*u.igri[i];
        return out;
    }*/

    friend ostream &operator<<(ostream &out, User &ob)
    {
        out<<endl;
        out << "User: " << ob.kor_ime <<endl;
        for (int i = 0; i < ob.br_igri; ++i)
        {
            SubscriptionGame *casted_i = dynamic_cast<SubscriptionGame *>(ob.igri[i]);
            if (casted_i)
            {
                out << "- " << *casted_i;
            }
            else
                out << "- " << *ob.igri[i];
        }
        out<<endl;
        return out;
    }



};

int main()
{
    int test_case_num;

    cin>>test_case_num;

    // for Game
    char game_name[100];
    float game_price;
    bool game_on_sale;

    // for SubscritionGame
    float sub_game_monthly_fee;
    int sub_game_month, sub_game_year;

    // for User
    char username[100];
    int num_user_games;

    if (test_case_num == 1){
        cout<<"Testing class Game and operator<< for Game"<<std::endl;
        cin.get();
        cin.getline(game_name,100);
        //cin.get();
        cin>>game_price>>game_on_sale;

        Game g(game_name, game_price, game_on_sale);

        cout<<g;
    }
    else if (test_case_num == 2){
        cout<<"Testing class SubscriptionGame and operator<< for SubscritionGame"<<std::endl;
        cin.get();
        cin.getline(game_name, 100);

        cin>>game_price>>game_on_sale;

        cin>>sub_game_monthly_fee;
        cin>>sub_game_month>>sub_game_year;

        SubscriptionGame sg(game_name, game_price, game_on_sale, sub_game_monthly_fee, sub_game_month, sub_game_year);
        cout<<sg;
    }
    else if (test_case_num == 3){
        cout<<"Testing operator>> for Game"<<std::endl;
        Game g;

        cin>>g;

        cout<<g;
    }
    else if (test_case_num == 4){
        cout<<"Testing operator>> for SubscriptionGame"<<std::endl;
        SubscriptionGame sg;

        cin>>sg;

        cout<<sg;
    }



    else if (test_case_num == 5){
        cout<<"Testing class User and operator+= for User"<<std::endl;
        cin.get();
        cin.getline(username,100);
        User u(username);

        int num_user_games;
        int game_type;
        cin >>num_user_games;

        try {

            for (int i=0; i<num_user_games; ++i){

                cin >> game_type;

                Game *g;
                // 1 - Game, 2 - SubscriptionGame
                if (game_type == 1){
                    cin.get();
                    cin.getline(game_name, 100);

                    cin>>game_price>>game_on_sale;
                    g = new Game(game_name, game_price, game_on_sale);
                }
                else if (game_type == 2){
                    cin.get();
                    cin.getline(game_name, 100);

                    cin>>game_price>>game_on_sale;

                    cin>>sub_game_monthly_fee;
                    cin>>sub_game_month>>sub_game_year;
                    g = new SubscriptionGame(game_name, game_price, game_on_sale, sub_game_monthly_fee, sub_game_month, sub_game_year);
                }

                //cout<<(*g);


                u+=(*g);
            }
        }catch(ExistingGame &ex){
            ex.message();
        }

        cout<<u;

//    cout<<"\nUser: "<<u.get_username()<<"\n";

//    for (int i=0; i < u.get_games_number(); ++i){
//        Game * g;
//        SubscriptionGame * sg;
//        g = &(u.get_game(i));

//        sg = dynamic_cast<SubscriptionGame *> (g);

//        if (sg){
//          cout<<"- "<<(*sg);
//        }
//        else {
//          cout<<"- "<<(*g);
//        }
//        cout<<"\n";
//    }

    }
    else if (test_case_num == 6){
        cout<<"Testing exception ExistingGame for User"<<std::endl;
        cin.get();
        cin.getline(username,100);
        User u(username);

        int num_user_games;
        int game_type;
        cin >>num_user_games;

        for (int i=0; i<num_user_games; ++i){

            cin >> game_type;

            Game *g;
            // 1 - Game, 2 - SubscriptionGame
            if (game_type == 1){
                cin.get();
                cin.getline(game_name, 100);

                cin>>game_price>>game_on_sale;
                g = new Game(game_name, game_price, game_on_sale);
            }
            else if (game_type == 2){
                cin.get();
                cin.getline(game_name, 100);

                cin>>game_price>>game_on_sale;

                cin>>sub_game_monthly_fee;
                cin>>sub_game_month>>sub_game_year;
                g = new SubscriptionGame(game_name, game_price, game_on_sale, sub_game_monthly_fee, sub_game_month, sub_game_year);
            }

            //cout<<(*g);

            try {
                u+=(*g);
            }
            catch(ExistingGame &ex){
                ex.message();
            }
        }

        cout<<u;

//      for (int i=0; i < u.get_games_number(); ++i){
//          Game * g;
//          SubscriptionGame * sg;
//          g = &(u.get_game(i));

//          sg = dynamic_cast<SubscriptionGame *> (g);

//          if (sg){
//            cout<<"- "<<(*sg);
//          }
//          else {
//            cout<<"- "<<(*g);
//          }
//          cout<<"\n";
//      }
    }
    else if (test_case_num == 7){
        cout<<"Testing total_spent method() for User"<<std::endl;
        cin.get();
        cin.getline(username,100);
        User u(username);

        int num_user_games;
        int game_type;
        cin >>num_user_games;

        for (int i=0; i<num_user_games; ++i){

            cin >> game_type;

            Game *g;
            // 1 - Game, 2 - SubscriptionGame
            if (game_type == 1){
                cin.get();
                cin.getline(game_name, 100);

                cin>>game_price>>game_on_sale;
                g = new Game(game_name, game_price, game_on_sale);
            }
            else if (game_type == 2){
                cin.get();
                cin.getline(game_name, 100);

                cin>>game_price>>game_on_sale;

                cin>>sub_game_monthly_fee;
                cin>>sub_game_month>>sub_game_year;
                g = new SubscriptionGame(game_name, game_price, game_on_sale, sub_game_monthly_fee, sub_game_month, sub_game_year);
            }

            //cout<<(*g);


            u+=(*g);
        }

        cout<<u;
        cout<<endl;

        cout<<"Total money spent: $"<<u.total_spent()<<endl;
    }
}