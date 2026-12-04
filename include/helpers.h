#ifndef HELPERS_H
#define HELPERS_H

#include "STL_util.h"
#include <fstream>
#include <filesystem>

static int read_int(const string & prompt)
{
    while (true)
    {
        cout << prompt;
        string line;
        getline(cin, line);
        try { return stoi(line); }
        catch (...) { cout << "  not a number, try again\n"; }
    }
}

int    get_new_state(const unordered_set<int>    & states);
string get_new_state(const unordered_set<string> & states);
char   get_new_state(const unordered_set<char>   & states);
inline void range_setter(unordered_set<int> & states, int n)
{
    for (int i = 0; i < n; i++)
        states.insert(i);
}

inline void delim(const string &input, unordered_set<string> &alphabet)
{
    int i = 0;
    int j = 0;

    
    while ( j < input.size() )
    {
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
    if (input[i] != ' ' && i != j)
        alphabet.insert(input.substr(i, j-i));
}

inline void delim(const string &input, unordered_set<int> &F)
{
    int i = 0;
    int j = 0;

    
    while ( j < input.size() )
    {
        if (input[j] == ' ')
        {
            if (i != j)
            {
                cout << input.substr(i, j-i) << endl;
                F.insert(stoi(input.substr(i, j-i)));
                i=j;
            }
            i++;j++;
        }
        else
        {
            j++;
        }
    }
    cout << input.substr(i, j-i) << endl;
    if (input[i] != ' ' && i != j)
        F.insert(stoi(input.substr(i, j-i)));
}
/* template <typename V, typename S> */
/*     void print_graph(const pair<T, S> & t, const unordered_set<S> & s) */
/* { */
/*     for (const auto & p:s) */
/*     { */
/*         f << '\t' << t << ; */
/*     } */
/* } */

/* template <typename V, typename S> */
/*     void print_graph(const unordered_set<V, T> & graph) */
/* { */
/*     std::ostream f; */
/*     f.open("graph/graph.dot"); */
/*     for (const auto & [first, second]: graph) */
/*     { */
/*         print_graph(first, second); */
/*     } */
/* } */

#endif
