#ifndef REGULAR_LANGUAGE_H
#define REGULAR_LANGUAGE_H

#include "DFA.h"
#include "NFA.h"
#include "Regex.h"

// template <typename Q_t, typename S_t>
// class RegularLanguage
// {
//     using DFA_s = DFA<unordered_set<Q_t>, S_t>;
// public:
//     // RegularLanguage(DFA<Q_t, S_t> * M=NULL, NFA<Q_t S_t> * N=NULL,
//     //     Regex * regex=NULL)
//     //     : N_(M), M_(N), regex_(regex)
//     // {}
//     RegularLanguage()
//         : N_(NULL), M_(NULL), regex_(NULL)
//     {}
//     ~RegularLanguage()
//     {
//         if (N_ != NULL)
//             delete N_;
//         if (M_ != NULL)
//             delete M_;
//         if (regex_ != NULL)
//             delete regex_;
//     }
//     void add_DFA(const unordered_set<S_t> & sigma,        const unordered_set<Q_t> & states,
//                  const unordered_set<Q_t> & final_states, const Q_t & start_state,
//                  const unordered_map< pair<Q_t, S_t>, Q_t> & transitions)
//     {
//         if (M_ != NULL)
//         {
//             delete M_;
//         }
//         M_ = new DFA(sigma, states, final_states, start_state, transitions);
//     }
    
//     void add_NFA(const unordered_set<S_t> & sigma,        const unordered_set<Q_t> & states,
//                  const unordered_set<Q_t> & final_states, const Q_t & start_state,
//                  const unordered_map< pair<Q_t, S_t>, unordered_set<Q_t> > & transitions,
//                  const unordered_map<Q_t, unordered_set<Q_t>> & epsilon_transition)
//     {
//         if (N_ != NULL)
//         {
//             delete N_;
//         }
//         N_ = new NFA(sigma, states, final_states, start_state, transitions, epsilon_transition);
//     }
//     const DFA_s & powerset_construction() const
//     {
//         auto q0 = N_.epsilon_closure({N_->q0_});
//         int i = 0;
        
//         unordered_set< unordered_set<Q_t> > Q;
//         unordered_set< unordered_set<Q_t> > F;
//         unordered_map<pair<Seti, char>, Seti> delta;

//         stack<Seti> fringe;
//         fringe.push(q0);

//         while (!fringe.empty())
//         {
//             Seti top = fringe.top();
//             fringe.pop();
//             Q.insert(top);
            
//             Seti intersect = top & N_.F_;
//             F.insert(intersect);

//             for (auto a: N_.sigma_)
//             {
//                 Seti next;
//                 for (auto q: top)
//                 {
//                     auto it = N_.delta_.find({q, a});
//                     if (it != N_.delta_.end())
//                         next |= it->second;
//                 }

//                 next = N_.epsilon_closure(next);
//                 cout << i << " : " << next << endl;
//                 // int x;
//                 // cin >> x;
//                 delta[{top, a}] = next;

//                 if (!is_member(next, Q))
//                 {
//                     fringe.push(next);
//                 }
//             }
//         }

//         DFA_s M(N_.sigma_, Q, F, q0, delta);

//         // cout << M.minimizeDFA() << endl;
        
//         return M;
//     }
    
    
// private:
//     NFA<Q_t, S_t> * N_;
//     DFA<Q_t, S_t> * M_;
//     RegEx * regex_;
// };

void input_word(const unordered_set<string> & sigma,
                list<string> & word)
{
    cout << "Alphabets to choose from: " << sigma << endl;
    cout << "Input word seperate with space or endline: \n";
    while (1)
    {
        string input;
        cin >> input;

        if (input == "quit")
            break;
        if (sigma.find(input) != sigma.end())
        {
            word.push_back(input);
        }
        else
        {
            cout << "input not in alphabets: try again: " << endl;
        }

        cout << word << endl;
    }
}

void input_NFA(NFA<int, string> & N)
{
    // get alphabets
    cout << "Input the transition alphabets seperate with space: ";

    unordered_set<string> alphabet;
    string input;
    getline(cin, input);
    // std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    delim(input, alphabet);
    cout << alphabet << endl;

    // input whether random or not
    int random;
    cout << "Random assignment [1], or not [0]: ";
    cin >> random;

    int start_state = 0;

    unordered_map<pair<int, string>, unordered_set<int> > transition;

    // get states
    int n;
    cout << "Get amount of states: ";
    cin >> n;
    cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    
    unordered_set<int> states;
    range_setter(states, n);
    cout << "states: " << states << endl;

    unordered_map<int, unordered_set<int>> epsilon_transitions;
    if (random == 1)
    {
        for (int i = 0; i < n; ++i)
        {
            for (const auto & p: alphabet)
            {
                for (int j = 0; j < n; ++j)
                {
                    if (rand() % 100 < 30)
                        transition[{i, p}].insert(j);
                }
            }

            for (int j = 0; j < n; ++j)
            {
                if (rand() % 100 < 10)
                {
                    epsilon_transitions[i].insert(j);
                }
            }
        }
    }
    else
    {
        
    }

    unordered_set<int> F_;
    string final_input;
    cout << "choose final states seperate with space: ";
    getline(cin, final_input);
    // std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    delim(final_input, F_);
    N(alphabet, states, F_, start_state, transition, epsilon_transitions);
}


void input_DFA(DFA<int, string> & M)
{
    // get alphabets
    cout << "Input the transition alphabets seperate with space: ";

    unordered_set<string> alphabet;
    string input;
    getline(cin, input);
    // std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    delim(input, alphabet);
    cout << alphabet << endl;

    // input whether random or not
    int random;
    cout << "Random assignment [1], or not [0]: ";
    cin >> random;

    int start_state = 0;

    unordered_map<pair<int, string>, int> transition;

    // get states
    int n;
    cout << "Get amount of states: ";
    cin >> n;
    cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    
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
                cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                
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
    // std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    delim(final_input, F_);
    M(alphabet, states, F_, start_state, transition);
}

/* void parse_regex(Regex& r, const string& s) */
/* { */
/*     // 1. Union has the lowest precedence: split on the first '|' or '+' */
/*     //    that isn't inside parentheses. */
/*     int depth = 0; */
/*     for (size_t i = 0; i < s.size(); ++i) */
/*     { */
/*         if (s[i] == '(') ++depth; */
/*         else if (s[i] == ')') --depth; */
/*         else if ((s[i] == '|') && depth == 0) */
/*         { */
/*             Regex left, right; */
/*             parse_regex(left, s.substr(0, i)); */
/*             parse_regex(right, s.substr(i + 1)); */
/*             left.unite(right); */
/*             r = left; */
/*             return; */
/*         } */
/*         if (depth < 0) throw runtime_error("unmatched ')'"); */
/*     } */
/*     if (depth != 0) throw runtime_error("unmatched '('"); */

/*     // 2. No top-level union: the string is a sequence of atoms, */
/*     //    each followed by any number of '*'. Concatenate them. */
/*     Regex result; */
/*     bool first = true; */
/*     size_t i = 0; */
/*     while (i < s.size()) */
/*     { */
/*         Regex atom; */
/*         if (s[i] == '(') */
/*         { */
/*             // find the matching ')' with a depth counter */
/*             size_t j = i; */
/*             int d = 0; */
/*             do { */
/*                 if (s[j] == '(') ++d; */
/*                 else if (s[j] == ')') --d; */
/*                 ++j; */
/*             } while (d > 0);                      // j is now one past the ')' */
/*             parse_regex(atom, s.substr(i + 1, j - i - 2));   // contents only */
/*             i = j; */
/*         } */
/*         else if (s[i] == '*' || s[i] == '+' || s[i] == ')') */
/*         { */
/*             throw runtime_error(string("unexpected '") + s[i] + "'"); */
/*         } */
/*         else */
/*         { */
/*             atom = Regex(s[i]);                   // single symbol */
/*             ++i; */
/*         } */

/*         // star binds to this atom only */
/*         while (i < s.size() && (s[i] == '*' || s[i] == '+')) */
/*         { */
/*             if (s[i] == '*') */
/*                 atom.klenestar(); */
/*             else */
/*                 atom.multiple(); */
/*             ++i; */
/*         } */

/*         if (first) { result = atom; first = false; } */
/*         else       result.concatenate(atom); */
/*     } */

/*     r = result;   // if s was empty, this is whatever Regex() means (ε, ideally) */
/* } */

/* void input_regex(RegEx & r) */
/* { */
/*     string input_string; */
/*     cout << "input alphabet (reserved: ( ) * + |): "; */
/*     getline(cin, input_string); */
    
/*     unordered_set<char> alphabet; */
/*     delim(input_string, alphabet); */
    
/*     cout << "input regex (reserved: ( ) * + |): "; */
/*     getline(cin, input_string); */

/*     RegEx regex(alphabet); */
    
/*     // recursive regex parser */
/*     parse_regex(regex, input_string); */
/* } */

struct RegularLanguageTester
{
    static void test_DFA_acceptance()
    {
        DFA<int, string> M;
        input_DFA(M);
        cout << M << endl;

        list<string> word;
        input_word(M.sigma_, word);

        cout << M(word) << endl;
    }
    
    static void test_NFA_acceptance()
    {
        NFA<int, string> N;
        input_NFA(N);
        cout << N << endl;

        list<string> word;
        input_word(N.sigma_, word);

        cout << N(vector<string>(word.begin(), word.end())) << endl;;
    }
    /* static void test_Regex_acceptance() */
    /* { */
    /*     RegEx r; */
    /*     input_regex(r); */

    /*     input_word(word); */

    /*     r(word); */
    /* } */
    
    static void complement_of_DFA()
    {
        DFA<int, string> M;
        input_DFA(M);
        cout << M << endl;
        cout << M.compDFA() << endl;
    }
    static void intersection_of_DFA()
    {
        DFA<int, string> M0;
        input_DFA(M0);

        DFA<int, string> M1;
        input_DFA(M1);
        cout << M0 << endl;
        cout << M1 << endl;
        cout << M0.intersection_(M1) << endl;
    }
    static void union_of_NFA()
    {
        NFA<int, string> N0;
        input_NFA(N0);

        NFA<int, string> N1;
        input_NFA(N1);
        
        cout << N0 << endl;
        cout << N1 << endl;
        
        cout << N0.union_(N1) << endl;
    }
    static void concatenation_of_NFA()
    {
        NFA<int, string> N0;
        input_NFA(N0);

        NFA<int, string> N1;
        input_NFA(N1);
        cout << N0 << endl;
        cout << N1 << endl;
        
        cout << N0.concatenate(N1) << endl;
    }
    static void klene_star_NFA()
    {
        NFA<int, string> N;
        input_NFA(N);
        cout << N << endl;
        cout << N.KleneStar() << endl;
    }

    static void DFA_to_NFA_conversion();
    static void NFA_to_DFA_conversion()
    {
        NFA<int, string> N;
        input_NFA(N);
        cout << N << endl;
        cout << N.powerset_construction() << endl;
    }
    static void NFA_to_Regex_conversion()
    {
        // NFA<int, string> N;
        // input_DFA(N);

        // cout << RegEx(N) << endl;
    }
    static void Regex_to_NFA_conversion()
    {
        // RegEx r;
        // input_Regex(r);

        // cout << NFA_conversion(r) << endl;
    }
    
    static void DFA_minimization()
    {
        DFA<int, string> M;
        input_DFA(M);

        cout << M << endl;
        cout << M.minimizeDFA() << endl;
    }
};

#endif
