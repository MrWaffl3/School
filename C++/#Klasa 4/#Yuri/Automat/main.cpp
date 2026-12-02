#include <iostream>
#include <memory>

using namespace std;

class Automat;

class IStan
{
public:
    virtual void wrzucMonete(Automat &a) = 0;
    virtual void wydajNapoj(Automat &a) = 0;
    ~IStan() = default;
};

class Automat
{
    unique_ptr<IStan> curStan;
    int towar;

public:
    Automat(int towar);

    void ustawStan(unique_ptr<IStan> stan)
    {
        curStan = move(stan);
    }

    int ileTowaru() { return towar; }
    void zmniejszTowar() { towar--; }

    void wrzucMonete()
    {
        curStan->wrzucMonete(*this);
    }

    void wydajNapoj()
    {
        curStan->wydajNapoj(*this);
    }
};

// ===== Konkretne stany (same deklaracje) =====
class BrakMonety : public IStan
{
public:
    void wrzucMonete(Automat &a) override;
    void wydajNapoj(Automat &a) override;
};

class MonetaWrzucona : public IStan
{
public:
    void wrzucMonete(Automat &a) override;
    void wydajNapoj(Automat &a) override;
};

class BrakTowaru : public IStan
{
public:
    void wrzucMonete(Automat &a) override;
    void wydajNapoj(Automat &a) override;
};

Automat::Automat(int towar) : towar(towar)
{
    if (towar > 0)
        curStan = make_unique<BrakMonety>();
    else
        curStan = make_unique<BrakTowaru>();
}

void BrakMonety::wrzucMonete(Automat &a)
{
    cout << "Wrzucono monete." << endl;
    a.ustawStan(make_unique<MonetaWrzucona>());
}

void BrakMonety::wydajNapoj(Automat &)
{
    cout << "Najpierw wrzuc monete." << endl;
}

void MonetaWrzucona::wrzucMonete(Automat &)
{
    cout << "Moneta jest juz wrzucona." << endl;
}

void MonetaWrzucona::wydajNapoj(Automat &a)
{
    cout << "Wydano napoj." << endl;
    a.zmniejszTowar();

    if (a.ileTowaru() > 0)
        a.ustawStan(make_unique<BrakMonety>());
    else
        a.ustawStan(make_unique<BrakTowaru>());
}

void BrakTowaru::wrzucMonete(Automat &)
{
    cout << "Brak towaru moneta zwrocona." << endl;
}

void BrakTowaru::wydajNapoj(Automat &)
{
    cout << "Brak towaru." << endl;
}

int main()
{
    Automat automat(2);

    cout << "=----------------=" << endl;
    automat.wydajNapoj();

    cout << "=----------------=" << endl;
    automat.wrzucMonete();
    automat.wrzucMonete();
    automat.wydajNapoj();

    cout << "=----------------=" << endl;
    automat.wrzucMonete();
    automat.wydajNapoj();

    cout << "=----------------=" << endl;
    automat.wrzucMonete();
    automat.wydajNapoj();

    return 0;
}
