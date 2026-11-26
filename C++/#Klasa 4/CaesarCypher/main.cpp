#include <iostream>
#include <string>

using namespace std;

string caesarCypher(string text, int key)
{
    key = key % 26;
    cout << key << endl;
    string cyphered = text;

    if (key == 0)
        return cyphered;

    for (size_t i = 0; i < cyphered.length(); i++)
    {
        if (cyphered[i] < 97 || cyphered[i] > 122)
            continue;

        // graniceeeeee
        int offset;

        if (cyphered[i] + key > 122)
        {
            offset = cyphered[i] - 122;
            cyphered[i] = 96 + offset + key;
        }
        else if (cyphered[i] + key < 97)
        {
            offset = 97 - cyphered[i];
            cyphered[i] = 123 - offset + key;
        }
        else{
            cyphered[i] += key;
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