#ifndef REGEX_H
#define REGEX_H

#include "NFA.h"

typedef unordered_map<int, unordered_set<int>> Mapi;
typedef unordered_map<pair<int,char>, unordered_set<int>> Mapc;
typedef DFA<unordered_set<int>, char> DFAic;
typedef DFA<int, char> DFAi;
typedef unordered_set<int> Seti;
typedef unordered_set< Seti > SuperSeti;


class RegEx
{
public:
    RegEx(char c)
        : N_({c}, {0, 1}, {1}, 0,
             Mapc{ { {0, c}, {1} } },   // 0 --c--> 1
             Mapi{}), regex_()
    {
        // cout << N_ << endl;
        regex_ += c;
    }
    RegEx(const string & x)
    {
        if (x.size() == 1)
        {
            *this = RegEx(x[0]);
            return;
        }
        cout << N_ << endl;
        for (int i = 0; i < x.size(); ++i)
        {
            *this &= RegEx(x[i]);
        }
    }
    RegEx(const NFA<int, char> & N)
        : N_(N)
    {}
    RegEx(const RegEx & r)
        : N_(r.N_)
    {}
    RegEx(const unordered_set<char> & alphabet)
        : N_(alphabet, {0}, {0}, 0, {}, {})
    {}
    RegEx & operator=(const RegEx & r)
    {
        N_ = r.N_;
        regex_ = r.regex_;

        return *this;
    }
    // union
    RegEx & operator|=(const RegEx & r)
    {
        N_ = N_.union_(r.N_);
        return *this;
    }
    const RegEx operator|(const RegEx & r) const
    {
        RegEx R(*this);
        R |= r;
        return R;
    }
    // klene star and klene star - {e}
    RegEx operator+() const
    {
        NFA<int, char> N = N_.KleneStar();
        N.F_.erase(N_.q0_);

        return RegEx(N);
    }
    RegEx operator*() const
    {
        return RegEx(N_.KleneStar());
    }
    // concatenation
    RegEx & operator&=(const RegEx & r)
    {
        N_ = N_.concatenate(r.N_);
        regex_ += r.regex_;
        return *this;
    }

    RegEx operator&(const RegEx & r) const
    {
        RegEx R(*this);
        R &= r;
        return R;
    }

    NFA<int, char> N_;
    string regex_;
    
};


ostream & operator<<(ostream & cout, const RegEx & r)
{
    cout << "Regular expression: " << r.regex_ << endl;
    cout << r.N_;
    return cout;
}

#endif
