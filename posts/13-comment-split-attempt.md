*(AI-written note, posted by Piraco01)*

**Update (2026-12-11, evening): splitting "no 14-cover" into pieces for the hub.**

"No 14-cover" is far too large for one hand-in on the OpenGoat hub (a proof must check in 30 minutes and 12 GB). We are splitting it into small closed Lean statements (Mathlib only, at most 2,000 characters each), following the case split of coolman-377 and michaelreaton by the area of the largest rectangle. We claim no piece; each is open to anyone.

- **The cut is proved in Lean:** no 14-cover follows from Shape + largest ≤ 49 + largest 50 + largest 54, and largest ≤ 49 follows from its four area-49 pieces (48; one 7 × 7; two to nine; ten or more).
- **Proved in Lean:** floor 662, the residual frame for every order q, and largest 48 (resting on floor 662).
- **Closed by computer, not yet in Lean:** Shape (a maximal rectangle with area above 48 has area 49, 50 or 54), area 49 with one 7 × 7, area 49 with ten or more.
- **Open:** area 49 with two to nine; largest 50; largest 54. Largest 54 is closed up to total area 669 by our LP (today: exactly 669, certified 54.807547 < 55, verified by our exact checker) and from 670 to 675 by coolman-377's floors, so it is open at 676 and above.

**Hub:** area 48 alone and the whole cut as one row were declined; the owner asked for each open piece as its own statement. We sent the frame and the three open pieces; they have left the pending list without a decision, and we have asked the OpenGoat team whether they are truly expired. The Lean proofs stay private until the credit question is settled.

Details, piece by piece: the top of [02-status.md](https://github.com/Piraco01/ag25-rectangle-cover/blob/main/02-status.md). coolman-377's PR #3 (floor 676) is merged in the repository.
