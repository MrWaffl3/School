#include <iostream>
#include <string>

using namespace std;

class Osoba
{
private:
    int id;
    string imie;

public:
    static int instanceCounter;

    Osoba()
    {
        id = 0;
        imie = "";
        instanceCounter++;
    }

    Osoba(int id, string imie)
    {
        this->id = id;
        this->imie = imie;
        instanceCounter++;
    }

    Osoba(const Osoba &other)
    {
        *this = other;
        instanceCounter++;
    }

    void greet(string dih)
    {
        if (imie == "")
        {
            cout << "Brak danych" << endl;
            return;
        }

        cout << "Cześć " << dih << ", mam na imię " << imie;
    }

    string getName()
    {
        return imie;
    }
};

int Osoba::instanceCounter = 0;

int main()
{
    Osoba osoba1(14, "michal");
    Osoba osoba2(15, "miki");

    osoba1.greet(osoba2.getName());
}