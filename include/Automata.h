#ifndef AUTOMATA_H
#define AUTOMATA_H

// #include "DFA.h"
// #include "NFA.h"
// #include "Regex.h"
// #include "CFG.h"
// #include "PDA.h"

#include "Regular_Language.h"
#include "Context_Free_Language.h"


void range_setter(unordered_set<int> & states, int n)
{
    for (int i = 0; i < n; i++)
        states.insert(i);
}

void delim(const string &input, unordered_set<string> &alphabet)
{
    int i = 0;
    int j = 0;

    
    while ( j < input.size() )
    {
        if (input[i] == ' ')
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

void delim(const string &input, unordered_set<int> &F)
{
    int i = 0;
    int j = 0;

    
    while ( j < input.size() )
    {
        if (input[i] == ' ')
        {
            if (i != j)
            {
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
    if (input[i] != ' ')
        F.insert(stoi(input.substr(i, j-i)));
}

void input_NFA(RegularLanguage<int, string> & rl)
{}
void input_DFA(RegularLanguage<int, string> & rl)
{
    // get alphabets
    cout << "Input the transition alphabets seperate with space: ";

    unordered_set<string> alphabet;
    string input;
    getline(cin, input);

    delim(input, alphabet);

    // input whether random or not
    int random;
    cout << "Random assignment [1], or not [0]";
    cin >> random;

    int start_state = 0;

    unordered_map<pair<int, string>, int> transition;

    // get states
    int n;
    cout << "Get amount of states: ";
    cin >> n;
    
    unordered_set<int> states;
    range_setter(states, n);
    cout << "states: " << states << endl;

    if (random == 1)
    {
        for (int i = 0; i < n; ++i)
        {
            for (auto p: alphabet)
            {
                transition[{i, p}] = rand() % n;
            }
        }
    }
    else
    {
        while (1)
        {
            int state_no;
            cout << "what state number: ";
            cin >> state_no;
            for (auto p: alphabet)
            {
                int transition_state;
                cout << "enter transition state ";
                cin >> transition_state;
                while (states.find(transition_state) == states.end())
                {
                    cout << "enter transition state ";
                    cin >> transition_state;
                }
                transition[{state_no, p}] = transition_state;
            }
        }
    }

    unordered_set<int> F_;
    string final_input;
    cout << "choose final states seperate with space: ";
    getline(cin, final_input);
    delim(final_input, F_);
    rl.add_DFA(alphabet, states, F_, start_state, transition);
}

void test_DFA_inputs();
void test_DFA();

void test_NFA_inputs();
void test_NFA();

void test_Regex_inputs();
void test_Regex();

void test_CFG_inputs();
void test_CFG();

// void test_DFA_inputs();
// void test_DFA();

void sim_Automata(RegularLanguage<int, string> & rl)
{}

void regular_lang_test()
{
    RegularLanguage<int, string> regular_language;
    while (1)
    {
        char input;
        cout << "what do you want to input:\n"
             << "DFA [d]\n"
             << "NFA [n]\n"
             << "Regex [r]" << endl;
        
        switch (input)
        {
            case 'd':
            {
                input_DFA(regular_language);
                break;
            }
            case 'n':
            {
                input_NFA(regular_language);
                break;
            }
            case 'r':
            {
                /* input_Regex(regular_language); */
                break;
            }
            /* default: */
        }

        if (input == 'q') break;
        sim_Automata(regular_language);
    }
    
}

void context_free_test();

#endif
