#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

class IObserwator
{
public:
    virtual ~IObserwator() = default;
    virtual void aktualizuj(float temperatura) = 0;
};

class StacjaPogodowa
{
private:
    vector<IObserwator *> obserwatorzy;
    float temperatura = 0;

    void powiadomienie()
    {
        for (IObserwator *o : obserwatorzy)
            o->aktualizuj(temperatura);
    }

public:
    void dodaj(IObserwator *o)
    {
        obserwatorzy.push_back(o);
    }

    void usun(IObserwator *o)
    {
        obserwatorzy.erase(remove(obserwatorzy.begin(), obserwatorzy.end(), o), obserwatorzy.end());
    }

    void ustawTemperature(float nowa)
    {
        if (nowa != temperatura)
        {
            temperatura = nowa;
            powiadomienie();
        }
    }
};

class Ekranlcd : public IObserwator
{
public:
    void aktualizuj(float t)
    {
        cout << "[EkranLCD] powiadomienie: " << t << " C" << endl;
    }
};

class AplikacjaMobilna : public IObserwator
{
public:
    void aktualizuj(float t)
    {
        cout << "[Aplikacja mobilna] powiadomienie: " << t << " C" << endl;
    }
};

class SystemAlarmowy : public IObserwator
{
public:
    void aktualizuj(float t)
    {
        cout << "[System alarmowy] powiadomienie: " << t << " C" << endl;
    }
};

int main()
{
    StacjaPogodowa stacja;
    Ekranlcd ekran;
    AplikacjaMobilna aplikacja;
    SystemAlarmowy alarm;

    stacja.dodaj(&ekran);
    stacja.dodaj(&aplikacja);
    stacja.dodaj(&alarm);

    cout << "=------------------=" << endl;
    stacja.ustawTemperature(22);

    cout << "=------------------=" << endl;
    stacja.ustawTemperature(35);

    cout << "=------------------=" << endl;
    stacja.usun(&aplikacja);
    stacja.ustawTemperature(-5);

    cout << "=------------------=" << endl;
    stacja.ustawTemperature(-5);

    return 0;
}
