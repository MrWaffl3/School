
#include <iostream>
#include <memory>
#include <string>

using namespace std;

class INotifier
{
public:
    virtual void wyslij(string wiadomosc) = 0;
    virtual ~INotifier() = default;
};

class EmailNotifier : public INotifier
{
public:
    void wyslij(string wiadomosc)
    {
        cout << "[EMAIL] Wysylam email " << wiadomosc << endl;
    }
};

class Dekorator : public INotifier
{
protected:
    unique_ptr<INotifier> notifier;

public:
    Dekorator(unique_ptr<INotifier> p) : notifier(move(p)) {}
};

class SMSWrapper : public Dekorator
{
public:
    SMSWrapper(unique_ptr<INotifier> p)
        : Dekorator(move(p)) {}

    void wyslij(string wiadomosc)
    {
        notifier->wyslij(wiadomosc);
        cout << "[SMS] Wysylam SMS " << wiadomosc << endl;
    }
};

class SlackWrapper : public Dekorator
{
public:
    SlackWrapper(unique_ptr<INotifier> p)
        : Dekorator(move(p)) {}

    void wyslij(string wiadomosc)
    {
        notifier->wyslij(wiadomosc);
        cout << "[SLACK] Wysylam wiadomosc na Slacku " << wiadomosc << endl;
    }
};

int main()
{

    string wiadomosc = "Nowe powiadomienie";

    cout << "=---------------=" << endl;

    unique_ptr<INotifier> email = make_unique<EmailNotifier>();
    email->wyslij(wiadomosc);

    cout << endl
         << "=---------------=" << endl;

    unique_ptr<INotifier> emailSMS = make_unique<EmailNotifier>();
    emailSMS = make_unique<SMSWrapper>(move(emailSMS));
    emailSMS->wyslij(wiadomosc);

    cout << endl
         << "=---------------=" << endl;

    unique_ptr<INotifier> emailSlack = make_unique<EmailNotifier>();
    emailSlack = make_unique<SlackWrapper>(move(emailSlack));
    emailSlack->wyslij(wiadomosc);

    cout << endl
         << "=---------------=" << endl;

    unique_ptr<INotifier> wszystkie = make_unique<EmailNotifier>();
    wszystkie = make_unique<SMSWrapper>(move(wszystkie));
    wszystkie = make_unique<SlackWrapper>(move(wszystkie));
    wszystkie->wyslij(wiadomosc);

    return 0;
}
