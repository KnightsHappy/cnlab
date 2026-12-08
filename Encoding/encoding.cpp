
#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Heading function
void heading(string name, string s)
{
    cout << "\n\n";
    cout << "========================================\n";
    cout << "          " << name << "\n";
    cout << "========================================\n";
    cout << "Input : ";

    for (char c : s)
        cout << c << " ";

    cout << "\n----------------------------------------\n";
}

// 1. Unipolar NRZ
void unipolar(string binary)
{
    heading("1. UNIPOLAR NRZ", binary);

    cout << "+v  =";
    for (char c : binary)
    {
        if (c == '1')
            cout << "|-------|";
        else
            cout << "|       |";
    }
    cout << endl;

    cout << "0   =";
    for (char c : binary)
    {
        if (c == '0')
            cout << "|-------|";
        else
            cout << "|       |";
    }

    cout << "\n----------------------------------------";
}

// 2. Polar NRZ
void polar(string s)
{
    heading("2. POLAR NRZ", s);

    cout << "+v  =";
    for (char c : s)
    {
        if (c == '1')
            cout << "|-------|";
        else
            cout << "|       |";
    }
    cout << endl;

    cout << "0   =";
    for (char c : s)
        cout << "|       |";

    cout << endl << "-v  =";
    for (char c : s)
    {
        if (c == '0')
            cout << "|-------|";
        else
            cout << "|       |";
    }

    cout << "\n----------------------------------------";
}

// 3. NRZ Inverted (NRZI)
void nrzi(string s)
{
    heading("3. NRZ INVERTED (NRZI)", s);

    bool prev = true;
    string top = "V+ = ";
    string bottom = "0  = ";

    for (int i = 0; i < s.length(); i++)
    {
        if (s[i] == '1')
            prev = !prev;

        if (prev)
        {
            top += "|------|";
            bottom += "|      |";
        }
        else
        {
            top += "|      |";
            bottom += "|------|";
        }
    }

    cout << top << endl;
    cout << bottom << endl;

    cout << "----------------------------------------";
}

// 4. Bipolar Encoding
void bipolar(string s)
{
    heading("4. BIPOLAR ENCODING", s);

    string first = "v+ =";
    string middle = "0  =";
    string last = "v- =";
    bool prev = false;

    for (char c : s)
    {
        if (c == '1')
            prev = !prev;

        if (prev && c == '1')
        {
            first += "|------|";
            last += "|      |";
            middle += "|      |";
        }

        if (!prev && c == '1')
        {
            last += "|------|";
            first += "|      |";
            middle += "|      |";
        }

        if (c == '0')
        {
            middle += "|------|";
            first += "|      |";
            last += "|      |";
        }
    }

    cout << first << endl;
    cout << middle << endl;
    cout << last << endl;

    cout << "----------------------------------------";
}

// 5. Manchester Encoding
void manchester(string s)
{
    heading("5. MANCHESTER ENCODING", s);

    string first = "v+ =";
    string middle = "0  =";
    string last = "v- =";

    for (char c : s)
    {
        if (c == '1')
        {
            first += "__  ";
            middle += "  |";
            last += "  |__";
        }
        else
        {
            first += "   __";
            middle += "    |";
            last += "__|";
        }
    }

    cout << first << endl;
    cout << middle << endl;
    cout << last << endl;

    cout << "----------------------------------------";
}

// 6. Differential Manchester Encoding
void diffManchester(string s)
{
    heading("6. DIFFERENTIAL MANCHESTER", s);

    string first = "v+ =";
    string middle = "    ";
    string last = "0  =";
    bool prev = true;

    for (char c : s)
    {
        if (c == '1')
            prev = !prev;

        if (prev)
        {
            if (c == '1')
            {
                first += "   __";
                middle += "  |  ";
                last += "__  ";
            }
            else
            {
                first += "    __";
                middle += " |  |";
                last += "  |__|  ";
            }
        }

        if (!prev)
        {
            if (c == '1')
            {
                first += "__  ";
                middle += "  |  ";
                last += "   __";
            }
            else
            {
                first += "____  ";
                middle += "|  |  ";
                last += "|  |__";
            }
        }
    }

    cout << first << endl;
    cout << middle << endl;
    cout << last << endl;

    cout << "----------------------------------------";
}

// Main function
int main()
{
    string s;

    cout << "\n========================================\n";
    cout << "       DIGITAL LINE ENCODING\n";
    cout << "========================================\n";

    cout << "\nEnter the binary sequence: ";
    cin >> s;

    unipolar(s);
    polar(s);
    nrzi(s);
    bipolar(s);
    manchester(s);
    diffManchester(s);

    cout << "\n\n========================================\n";
    cout << "       ALL ENCODINGS COMPLETED\n";
    cout << "========================================\n";

    return 0;
}
