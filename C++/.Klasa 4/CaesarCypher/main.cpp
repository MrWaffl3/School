#include <iostream>
#include <string>

using namespace std;

string caesarCypher(string text, int key)
{
    string cyphered = text;

    if (key == 0)
        return cyphered;

    for (size_t i = 0; i < cyphered.length(); i++)
    {
        if (cyphered[i] < 97 || cyphered[i] > 122)
            continue;

        cyphered[i] += key;

        // graniceeeeee
        int offset;

        if (cyphered[i] > 122)
        {
            offset = cyphered[i] - 122;
            cyphered[i] = 96 + offset;
        }
        else if (cyphered[i] < 97)
        {
            offset = 97 - cyphered[i];
            cyphered[i] = 123 - offset;
        }
    }

    return cyphered;
}

int main()
{
    string input;
    int key;

    cout << "Podaj tekst do zaszyfrowania: ";
    getline(cin, input);

    cout << endl
         << "Podaj wartość klucza: ";
    cin >> key;
    cout << caesarCypher(input, key) << endl;
}