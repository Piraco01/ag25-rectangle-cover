# Our 161 open area-49 profiles at floor 669, rerun with local count caps (2026-12-12)

Credit: shape-profile casework (largest area 49, count a) coolman-377; local count caps coolman-377's suggestion
(discussioncomment-20341647); node LP and charge certificates michaelreaton's method; floor 669 coolman-377's
(reproduced by us). Tools: nodelp v10, chk14node v4 (board 5).

Input: the 161 profiles left open by nodelp v8 at floor 669 (certificates/b49_profiles_669/open_profiles.txt).
Result: **111 closed** by the LP and verified exactly (`cap161_chk.txt`: closed 111, not verified 0), **50 open**
(`open50.txt`; LP values 55.000 to 56.161, median 55.415). Per a (closed / open): a2 1/0, a3 2/3, a4 2/7, a5 11/8,
a6 29/11, a7 33/9, a8 28/8, a9 5/4. LP 1.3 s, checker 2 s (10 threads).
Note: some closed nodes show an LP "value" above 55 in cap161.jsonl; that is the partial master LP's value when the
proven upper bound fell below the need (e.g. v854_a7: bound -1765.42, checked exactly). The bound is what closes.
So at floor 669, 8,597 of 8,647 area-49 profiles (a = 2..9) are closed; 50 open.
