#include <iostream>

using namespace std;

class Bohater
{
private:
    string nick;
    string klasa;
    string bron;
    int pancerz;
    int zycie;
    int poziom;

    Bohater() = default;

    friend class BohaterBuilder;

public:
    void staty()
    {
        cout << "=-----------------------=" << endl;
        cout << "Nick: " << nick << endl;
        cout << "Klasa: " << klasa << endl;
        cout << "Bron: " << bron << endl;
        cout << "Pancerz: " << pancerz << endl;
        cout << "Punkty zycia: " << zycie << endl;
        cout << "Poziom: " << poziom << endl;
        cout << "=-----------------------=" << endl;
    }
};

class BohaterBuilder
{
private:
    string nick = "Anonimowy";
    string klasa = "Rycerz";
    string bron = "Miecz";
    int pancerz = 0;
    int zycie = 100;
    int poziom = 0;

public:
    BohaterBuilder &ustawNick(string n)
    {
        nick = n;
        return *this;
    }

    BohaterBuilder &ustawKlase(string k)
    {
        klasa = k;
        return *this;
    }

    BohaterBuilder &ustawBron(string b)
    {
        bron = b;
        return *this;
    }

    BohaterBuilder &ustawPancerz(int n)
    {
        pancerz = n;
        return *this;
    }

    BohaterBuilder &ustawZycie(int n)
    {
        zycie = n;
        return *this;
    }

    BohaterBuilder &ustawPoziom(int n)
    {
        poziom = n;
        return *this;
    }

    Bohater build()
    {
        Bohater b;
        b.nick = nick;
        b.nick = nick;
        b.klasa = klasa;
        b.bron = bron;
        b.pancerz = pancerz;
        b.zycie = zycie;
        b.poziom = poziom;
        return b;
    }
};

int main()
{
    Bohater bohater = BohaterBuilder()
                          .ustawNick("Netanyahu")
                          .ustawKlase("Bibi")
                          .ustawPancerz(10000)
                          .build();

    bohater.staty();
}