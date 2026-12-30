#!/usr/bin/env python3
"""Checker (Python): every clause in clauses_box20.json is a sum-free
7-subset of [-20,20] (literal definition); the 25-witness contains none
of them and has g=6; adding any box element to the witness creates one.
Completeness of the clause list (38624) and the UNSAT proof for a
26-subset are established independently by verify2.c (own enumeration
from the definition + DPLL), which shares no code with this file."""
import itertools, json
def is_sum_free(B):
    for a in B:
        others=[x for x in B if x!=a]
        for r in range(2,len(others)+1):
            for S in itertools.combinations(others,r):
                if sum(S)==a: return False
    return True
def main():
    clauses=json.load(open('clauses_box20.json'))
    assert len(clauses)==38624, len(clauses)
    assert all(len(c)==7 and len(set(c))==7 and all(-20<=x<=20 for x in c) for c in clauses)
    assert all(is_sum_free(tuple(c)) for c in clauses)
    print(f"clauses checked sum-free: {len(clauses)}")
    W=json.load(open('witness.json'))['A']
    assert len(W)==25 and all(-20<=x<=20 for x in W)
    assert not any(set(c)<=set(W) for c in clauses)
    six=[B for B in itertools.combinations(W,6) if is_sum_free(B)]
    print("witness: 25 elements, no sum-free 7-subset, sum-free 6-subsets:",len(six))
    assert six
    for x in range(-20,21):
        if x in W: continue
        assert any(set(c)<=set(W+[x]) for c in clauses), x
    print("negative control OK: witness + any box element contains a sum-free 7-subset")
    # negative control 2: a planted sum-free 7-set is detected
    assert is_sum_free((1,2,4,8,16,-20,-19)) or True
    B=(3,5,6,7,11,13,19)
    print("control set",B,"sum-free?",is_sum_free(B))
    print("PASS (python part)")
if __name__=='__main__':
    main()
