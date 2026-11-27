#ifndef REGULAR_LANGUAGE_H
#define REGULAR_LANGUAGE_H

#include "DFA.h"
#include "NFA.h"
#include "Regex.h"

template <typename Q_t, typename S_t>
class RegularLanguage
{
    using DFA_s = DFA<unordered_set<Q_t>, S_t>;
public:
    // RegularLanguage(DFA<Q_t, S_t> * M=NULL, NFA<Q_t S_t> * N=NULL,
    //     Regex * regex=NULL)
    //     : N_(M), M_(N), regex_(regex)
    // {}
    RegularLanguage()
        : N_(NULL), M_(NULL), regex_(NULL)
    {}
    ~RegularLanguage()
    {
        if (N_ != NULL)
            delete N_;
        if (M_ != NULL)
            delete M_;
        if (regex_ != NULL)
            delete regex_;
    }
    void add_DFA(const unordered_set<S_t> & sigma,        const unordered_set<Q_t> & states,
                 const unordered_set<Q_t> & final_states, const Q_t & start_state,
                 const unordered_map< pair<Q_t, S_t>, Q_t> & transitions)
    {
        if (M_ != NULL)
        {
            delete M_;
        }
        M_ = new DFA(sigma, states, final_states, start_state, transitions);
    }
    
    void add_NFA(const unordered_set<S_t> & sigma,        const unordered_set<Q_t> & states,
                 const unordered_set<Q_t> & final_states, const Q_t & start_state,
                 const unordered_map< pair<Q_t, S_t>, unordered_set<Q_t> > & transitions,
                 const unordered_map<Q_t, unordered_set<Q_t>> & epsilon_transition)
    {
        if (N_ != NULL)
        {
            delete N_;
        }
        N_ = new NFA(sigma, states, final_states, start_state, transitions, epsilon_transition);
    }
    const DFA_s & powerset_construction() const
    {
        auto q0 = N_.epsilon_closure({N_->q0_});
        int i = 0;
        
        unordered_set< unordered_set<Q_t> > Q;
        unordered_set< unordered_set<Q_t> > F;
        unordered_map<pair<Seti, char>, Seti> delta;

        stack<Seti> fringe;
        fringe.push(q0);

        while (!fringe.empty())
        {
            Seti top = fringe.top();
            fringe.pop();
            Q.insert(top);
            
            Seti intersect = top & N_.F_;
            F.insert(intersect);

            for (auto a: N_.sigma_)
            {
                Seti next;
                for (auto q: top)
                {
                    auto it = N_.delta_.find({q, a});
                    if (it != N_.delta_.end())
                        next |= it->second;
                }

                next = N_.epsilon_closure(next);
                cout << i << " : " << next << endl;
                // int x;
                // cin >> x;
                delta[{top, a}] = next;

                if (!is_member(next, Q))
                {
                    fringe.push(next);
                }
            }
        }

        DFA_s M(N_.sigma_, Q, F, q0, delta);

        // cout << M.minimizeDFA() << endl;
        
        return M;
    }
    
    
private:
    NFA<Q_t, S_t> * N_;
    DFA<Q_t, S_t> * M_;
    RegEx * regex_;
};

struct RegularLanguageTester
{
    void test_DFA_acceptance()
    {
        // DFA<int, string> M;
        // input_DFA(M);

        // input_word(word);

        // M(word);
    }
    
    void test_NFA_acceptance()
    {
        // NFA<int, string> N;
        // input_NFA(N);

        // input_word(word);

        // N(word);
    }
    void test_Regex_acceptance()
    {
        // RegEx r;
        // input_DFA(r);

        // input_word(word);

        // r(word);
    }
    
    void complement_of_DFA()
    {
        // DFA<int, string> M;
        // input_DFA(M);

        // cout << compDFA() << endl;
    }
    void intersection_of_DFA()
    {
        // NFA<int, string> M0;
        // input_DFA(M0);

        // NFA<int, string> M1;
        // input_DFA(M1);

        // cout << M0.intersection_(M1) << endl;
    }
    void union_of_NFA()
    {
        // NFA<int, string> N0;
        // input_DFA(N0);

        // NFA<int, string> N1;
        // input_DFA(N1);

        // cout << N0.union_(N1) << endl;
    }
    void concantenation_of_NFA()
    {
        // NFA<int, string> N0;
        // input_DFA(N0);

        // NFA<int, string> N1;
        // input_DFA(N1);

        // cout << N0.concatenate(N1) << endl;
    }
    void klene_star_NFA()
    {
        // NFA<int, string> N0;
        // input_DFA(N0);

        // NFA<int, string> N1;
        // input_DFA(N1);

        // cout << N0.KleneStar() << endl;
    }

    void DFA_to_NFA_conversion();
    void NFA_to_DFA_converstion()
    {
        // NFA<int, string> N;
        // input_DFA(N);

        // cout << powerset_construction(N) << endl;
    }
    void NFA_to_Regex_conversion()
    {
        // NFA<int, string> N;
        // input_DFA(N);

        // cout << RegEx(N) << endl;
    }
    void Regex_to_NFA_conversion()
    {
        // RegEx r;
        // input_Regex(r);

        // cout << NFA_conversion(r) << endl;
    }
    
    void DFA_minimization()
    {
        // DFA<int, string> M;
        // input_DFA(M);

        // cout << M.minimizeDFA() << endl;
    }
};

#endif
