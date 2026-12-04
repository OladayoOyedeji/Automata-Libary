#ifndef PDA_H
#define PDA_H

// class PDA: public CFG
// {
//     bool operator()(const std::vector<S_t>&);
//     CYK();
//     SRP();
// };

template < typename Q_t, typename S_t >
class PDA:
{
  public:
    PDA(const unordered_set<Q_t> & Q, unordered_set<S_t> & sigma,
        unordered_set<Stack_symbols> & gamma, const Q_t & q0,
        const unordered_set<Q_t> & F,
        unordered_map< tuple<Q_t, S_t, Stack_symbols>,  pair<Q_t, Stack_symbol>> & delta)
        : Q_(Q), sigma_(sigma), gamma_(gamma), q0_(q0), F_(F), delta_(delta)
    {}

    bool operator()(const vector<S_t> & word) const
    {
        size_t size = word.size();

        // configuration = (state, position in word, that branch's own stack)
        using Config = tuple<Q_t, size_t, stack<Stack_symbols>>;
        stack<Config> fringe;

        stack<Stack_symbols> start_memory;
        start_memory.push(Z0_);
        fringe.push({q0_, 0, start_memory});

        // guards against ε-moves that loop or grow the stack forever
        const size_t MAX_STEPS = 200000;
        const size_t MAX_STACK = 2 * size + 50;
        size_t steps = 0;

        while (!fringe.empty())
        {
            if (++steps > MAX_STEPS)
                return false;

            auto [q, depth, memory] = fringe.top();   // copy of this branch
            fringe.pop();

            // accept: input fully read and in a final state
            if (depth == size && is_member(q, F_))
                return true;

            if (memory.empty() || memory.size() > MAX_STACK)
                continue;                             // dead branch

            auto top = memory.top();
            memory.pop();                             // every move replaces the top

            // moves that read word[depth]
            if (depth < size)
            {
                auto it = delta_.find({q, word[depth], top});
                if (it != delta_.end())
                {
                    for (const auto & p : it->second)
                    {
                        auto next_memory = memory;     // each branch gets its own copy
                        push_stack(next_memory, p.second);
                        fringe.push({p.first, depth + 1, next_memory});
                    }
                }
            }

            // ε-moves: no input read, depth unchanged
            auto it2 = epDt_.find({q, top});
            if (it2 != epDt_.end())
            {
                for (const auto & p : it2->second)
                {
                    auto next_memory = memory;
                    push_stack(next_memory, p.second);
                    fringe.push({p.first, depth, next_memory});
                }
            }
        }
        return false;                                 // every branch died
    }
    // unordered_set<Q_t>           Q_;
    // unordered_set<S_t>           sigma_;
    // unordered_set<Stack_symbols> gamma_;
    // Q_t q0_;
    // unordered_set<Q_t> F_;
    // unordered_map< tuple<Q_t, S_t, Stack_symbols>,  pair<Q_t, Stack_symbol>> delta_;

    unordered_set<Q_t>           Q_;       // states
    unordered_set<S_t>           sigma_;   // input alphabet
    unordered_set<Stack_symbols> gamma_;   // stack alphabet
    Q_t                          q0_;      // start state
    Stack_symbols                Z0_;      // start stack symbol
    unordered_set<Q_t>           F_;       // final states

// δ(q, a, X) -> {(p, γ), ...}   reads input symbol a
    unordered_map<tuple<Q_t, S_t, Stack_symbols>,
                  unordered_set<pair<Q_t, unordered_set<Stack_symbols>>>> delta_;

// δ(q, ε, X) -> {(p, γ), ...}   ε-moves, no input read
    unordered_map<pair<Q_t, Stack_symbols>,
                  unordered_set<pair<Q_t, unordered_set<Stack_symbols>>>> epDt_;
};

#endif
