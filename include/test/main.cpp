#include <iostream>
#include <string>
#include <unordered_set>

using namespace std;

void delim(const string &input, unordered_set<string> &alphabet)
{
    int i = 0;
    int j = 0;

    
    while (j < input.size())
    {
        cout << input[j] << endl;
        if (input[j] == ' ')
        {
            if (i != j)
            {
                alphabet.insert(input.substr(i, j-i));
                i=j;
            }
            i++;j++;
        }
        else
        {
            j++;
        }
    }
    if (input[i] != ' ')
        alphabet.insert(input.substr(i, j-i));
}

int main()
{
    unordered_set<string> d;
    string input;
    getline(cin, input);
    
    delim(input, d);
    
    string delim_ = "";
    for (auto p: d)
    {
        cout << delim_ << '[' << p << ']';
        delim_ = ", ";
    }
    cout << endl;
    
    return 0;
}
