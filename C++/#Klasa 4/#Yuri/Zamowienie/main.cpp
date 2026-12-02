#include <iostream>
#include <memory>
#include <vector>

using namespace std;

class IDostawa
{
public:
    virtual ~IDostawa() = default;

    virtual int kosztDostawy() = 0;
    virtual string opis() = 0;
};

class Kurier : public IDostawa
{
private:
    string firma;

public:
    Kurier(const string &firma) : firma(firma) {}
    int kosztDostawy() { return 20; }
    string opis() { return "Kurier (" + firma + ")"; }
};

class Paczkomat : public IDostawa
{
private:
    string firma;

public:
    Paczkomat(const string &firma) : firma(firma) {}
    int kosztDostawy() { return 12; }
    string opis() { return "Paczkomat (" + firma + ")"; }
};

class OdbiorOs : public IDostawa
{
public:
    int kosztDostawy() { return 0; }
    string opis() { return "Odbior osobisty"; }
};

class Zamowienie
{
private:
    unique_ptr<IDostawa> wybranaDostawa;
    int koszt = 0;

    string wybierzFirme(const vector<string> &firmy)
    {
        cout << "=-----------------------=" << endl;
        for (size_t i = 0; i < firmy.size(); i++)
            cout << i << " - " << firmy[i] << endl;

        int nr = -1;
        while (nr < 0 || nr >= (int)firmy.size())
        {
            cout << "Wybierz firme: ";
            cin >> nr;
        }
        return firmy[nr];
    }

public:
    void ustawDostawe(unique_ptr<IDostawa> dostawa)
    {
        wybranaDostawa = move(dostawa);
    }

    void podajKoszt()
    {
        cout << "=-----------------------=" << endl;
        cout << "Podaj koszt zamowienia: ";
        cin >> koszt;
    }

    void wybierzDostawe()
    {
        cout << "=-----------------------=" << endl;
        cout << "1 - Kurier (20 zl)" << endl;
        cout << "2 - Paczkomat (12 zl)" << endl;
        cout << "3 - Odbior osobisty (0 zl)" << endl;

        int odp = 0;
        while (odp < 1 || odp > 3)
        {
            cout << "Wybierz sposob dostawy: ";
            cin >> odp;
        }

        switch (odp)
        {
        case 1:
            ustawDostawe(make_unique<Kurier>(wybierzFirme({"DHL", "DPD", "UPS"})));
            break;

        case 2:
            ustawDostawe(make_unique<Paczkomat>(wybierzFirme({"InPost", "Orlen Paczka", "DPD Pickup"})));
            break;

        case 3:
            ustawDostawe(make_unique<OdbiorOs>());
            break;
        }
    }

    void podsumowanie()
    {
        cout << "=-----------------------=" << endl;
        cout << "Podusmowanie" << endl;
        cout << "Dostawa: " << wybranaDostawa->opis() << endl;
        cout << "Do zaplaty: " << koszt + wybranaDostawa->kosztDostawy() << endl;
    }
};

int main()
{
    Zamowienie zamowienie1;
    zamowienie1.podajKoszt();
    zamowienie1.wybierzDostawe();
    zamowienie1.podsumowanie();
}