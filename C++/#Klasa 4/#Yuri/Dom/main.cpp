#include <iostream>
#include <stack>
#include <memory>

using namespace std;

class Swiatlo
{
public:
    void wlacz() { cout << "Swiatlo wlaczone" << endl; }
    void wylacz() { cout << "Swiatlo wylaczone" << endl; }
};

class Rolety
{
public:
    void gora() { cout << "Rolety w gore" << endl; }
    void dol() { cout << "Rolety w dol" << endl; }
};

class IPolecenie
{
public:
    virtual void wykonaj() = 0;
    virtual void cofnij() = 0;
    virtual ~IPolecenie() = default;
};

class WlaczSwiatloPolecenie : public IPolecenie
{
    Swiatlo &swiatlo;

public:
    WlaczSwiatloPolecenie(Swiatlo &s) : swiatlo(s) {}
    void wykonaj() { swiatlo.wlacz(); }
    void cofnij() { swiatlo.wylacz(); }
};

class SposcRoletyPolecenie : public IPolecenie
{
    Rolety &rolety;

public:
    SposcRoletyPolecenie(Rolety &r) : rolety(r) {}
    void wykonaj() { rolety.dol(); }
    void cofnij() { rolety.gora(); }
};

class Pilot
{
    stack<unique_ptr<IPolecenie>> historia;

public:
    void nacisnij(unique_ptr<IPolecenie> polecenie)
    {
        polecenie->wykonaj();
        historia.push(move(polecenie));
    }

    void cofnij()
    {
        if (historia.empty())
        {
            cout << "Brak akcji do cofniecia." << endl;
            return;
        }

        unique_ptr<IPolecenie> polecenie = move(historia.top());
        polecenie->cofnij();

        historia.pop();
    }
};

int main()
{
    Swiatlo swiatlo;
    Rolety rolety;
    Pilot pilot;

    cout << "=---------------=" << endl;

    pilot.nacisnij(make_unique<WlaczSwiatloPolecenie>(swiatlo));
    pilot.nacisnij(make_unique<SposcRoletyPolecenie>(rolety));

    cout << "=---------------=" << endl;

    pilot.cofnij();
    pilot.cofnij();
    pilot.cofnij();
}