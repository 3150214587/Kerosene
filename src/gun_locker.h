enum class Do {
    Nothing,  // on their body already
    Take,     // it's in the locker (or a trunk): that one out
    Add,      // they don't have it: into the locker, then out
    Clear,    // only a leftover that isn't on the body: that goes first, then as Add
};
// *which: the record to take. The one in the locker before one in a trunk, and of several the one with the most parts.
inline Do plan(const std::vector<Record>& have, bool carried, size_t* which) {
    if (carried) return Do::Nothing;
    size_t best = have.size();
    for (uint32_t slot : {kTheirs, kTrunk}) {
        for (size_t i = 0; i < have.size(); ++i)
            if (have[i].slot == slot && (best == have.size() || have[i].parts > have[best].parts)) best = i;
        if (best != have.size()) {
            if (which) *which = best;
            return Do::Take;
        }
    }
    return have.empty() ? Do::Add : Do::Clear;
}
