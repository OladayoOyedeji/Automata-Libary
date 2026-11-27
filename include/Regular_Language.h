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
    const DFA_s & powerset_construction() const;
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
    Regex * regex_;
};

#endif
