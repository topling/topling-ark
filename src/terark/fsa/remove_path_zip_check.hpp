#pragma once

#include "fsa.hpp"

namespace terark {

// Wrapper for tests on DFAs that are known to have no zpath states (for
// example, the result of DA-trie minimisation, which is not path-zipped).
// `is_pzip` is non-virtual, so the base implementations cannot be changed;
// instead the ppi fragments that test zpath are re-instantiated inside this
// class, where the unqualified is_pzip() calls below resolve to the constant
// false override.  Only non-final ppi can be re-instantiated: match_prefix,
// match_path, for_each_suffix, path_zip and match_key are override final in
// the base and still use the base is_pzip.
template<class DFA>
class RemovePathZipCheck : public DFA {
	typedef DFA super;
	typedef RemovePathZipCheck MyType;
public:
	using DFA::DFA;
	typedef typename DFA::state_id_t state_id_t;

	bool is_pzip(state_id_t) const { return false; }

	using DFA::get_zpath_data;
	using DFA::is_term;
	using DFA::state_move;
	using DFA::nil_state;
	using DFA::total_states;
	typedef typename DFA::OnNthWord OnNthWord;

#include "ppi/accept.hpp"
#include "ppi/dfa_set_op.hpp"
#include "ppi/post_order.hpp"
};

} // namespace terark
