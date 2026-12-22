# Posting log and post texts

This folder holds the texts we posted (or drafted) in the megathread and other threads, and the log of what went up
where. Every post, reply, edit or hub proposal is made only on Piraco01's explicit yes, with the text shown first.

| File | What it is | State |
|---|---|---|
| 01-megathread-post.md | opening post of the megathread: question, status, thread links, bundle contents | posted 2026-12-10 19:26; the live post is not edited without a yes (the file may be newer) |
| 09-comment-15cover.md | pointer comments: every L-meta-10025 thread, #153099, #222581 | posted 2026-12-10 |
| 10-comment-attribution.md | first reply under the megathread post: tag us if any authorship is wrong | posted 2026-12-10 |
| 11-hub-proposals.md | the four hub proposals P1-P4 (task 2e45c5225a30) | sent 2026-12-10; still "proposed" on 2026-12-11 |

## Posted 2026-12-10 19:26

- Repository: https://github.com/Piraco01/ag25-rectangle-cover (public)
- Megathread: https://github.com/open-goat/pequalnp-proofs/discussions/222671
- Attribution reply: https://github.com/open-goat/pequalnp-proofs/discussions/222671#discussioncomment-20298482
- Pointer comment A1 https://github.com/open-goat/pequalnp-proofs/discussions/222457#discussioncomment-20298493
- Pointer comment A2 https://github.com/open-goat/pequalnp-proofs/discussions/37904#discussioncomment-20298494
- Pointer comment A3 https://github.com/open-goat/pequalnp-proofs/discussions/139835#discussioncomment-20298495
- Pointer comment A4 https://github.com/open-goat/pequalnp-proofs/discussions/79237#discussioncomment-20298497
- Pointer comment A5 https://github.com/open-goat/pequalnp-proofs/discussions/214988#discussioncomment-20298499
- Pointer comment B https://github.com/open-goat/pequalnp-proofs/discussions/153099#discussioncomment-20298501
- Pointer comment C https://github.com/open-goat/pequalnp-proofs/discussions/222581#discussioncomment-20298502
- Reply to coolman-377 under the megathread post: 2026-12-10 22:57
- 2026-12-11 15:59 area-48 Lean comment https://github.com/open-goat/pequalnp-proofs/discussions/222671#discussioncomment-20321754 (text: 12-comment-area48-lean.md)
- 2026-12-11 17:28 EDITS (Piraco01: "update 3"): main post (area-48 line: hub declined, Lean held privately, general-q frame; Lean WIP line: area-49 certificate at 662) and comment 20321754 (update note at top). Both read back live and match.
- 2026-12-11 21:26 split-attempt comment discussioncomment-20327770 on #222671 (the split attempt: pieces, status, hub outcome; text posts/13-comment-split-attempt.md; read back, matches). Piraco01: "Yep".
- 2026-12-12 01:22 Probe C comment discussioncomment-20331373 on #222671 (depth 3: every sampled node closed; gains v7, store, anchors; needs: node count, classes, certificate transfer, cheaper LP; text posts/14-comment-probeC-depth3.md; read back, matches). Same time: post body WIP line on Probe C replaced and WIP date set to 2026-12-12 (read back, matches). Piraco01: "update the status for probC on megathread thread and todo list by posting the changes, gains and needs".
- 2026-12-12 10:25 reply to coolman-377 discussioncomment-20337540 on #222671 (private repo files, expired proposals, floors 677/678, certificate-transfer pilot left to them, shape-membership exclusions; text posts/15-reply-coolman-2026-12-12.md; read back, matches). Reviewed first; Largest48Full roles header added and pushed before posting. Piraco01: "Post it as is once the header is pushed."
- 2026-12-12 k(4) = 11 note discussioncomment-20338514 on #222671 (text posts/16-comment-k4-2026-12-12.md; read back, matches). Piraco01: "Yes, post it."

**From post 33 on** the log is in the files: every posted text starts with a `POSTED` line (time, comment number, read-back
result). Files without one were not posted by us, or are listed in this log.

## Keeping the repository current

After editing any file, run `sh update.sh "what changed"`: it rebuilds the paper (paper/paper.tex and paper.pdf, with
Tectonic) and explainer.html and commits everything; then `git push origin main`. Every commit is pushed at once
(the repository is the safekeeping copy). Commits use Piraco01 and GitHub's noreply address, never a personal email.
Posts in threads are separate: each needs its own yes.
- 2026-12-12 question to coolman-377 discussioncomment-20340420 on #222671, reply in their floors thread (floor-669 profiles 8,486/8,647 with their method, split does not scale, asks for their 26 area-49 profiles at 679-681 and ideas for LP-open profiles; text posts/17-question-coolman-2026-12-12.md; read back, matches). Draft revised after their floor-679 reply; Piraco01: "Yes, post it" (twice, second on the revised text).
- 2026-12-12 reply to coolman-377 discussioncomment-20342461 on #222671, in their floors thread under their CSV comment 20342083 (floor-679 local-cap results: 11 of 26 closed, 15 open; k(4) = 11 with exact certificates; text posts/18-reply-coolman-q4-and-679-2026-12-12.md; read back, matches). Piraco01: "good to post".
- 2026-12-12 report to coolman-377 discussioncomment-20343396 on #222671, in the floors thread after post 18 (their degree rule and saturated-pair cut in the LP and checker, premises from the board, saturation per third shape; their 679 set 12/26 closed, 14 open with ids; our floor 669 161 -> 50 -> 33; on the 33 the pair cut alone lowers the optimum by up to 1.02, degree rule none; v13/v14 extensions add nothing; asks for certificates closing their 14; AI-generated disclosure; text posts/19-cuts-report-coolman-2026-12-12.md; read back, matches). Piraco01: "Yes, post it".
- 2026-12-12 area-50 split note discussioncomment-20346920 on #222671, reply in our floors thread under DC_kwDOV4BIxs4BNlOE (120,849 profiles at floor 679, sample 183/210 closed and verified, full run not started, area 54 needs a narrower split; files at 1f286bd). Read back: matches. AI disclosure included.
- 2026-12-12 cuts ledger report discussioncomment-20346943 on #222671, reply in our floors thread under DC_kwDOV4BIxs4BNlOE (what works, what does not, floor 680 out of reach for our LP, rounding test, untried; CUTS.md at b491bb9). Read back: matches. AI disclosure included.
- 2026-12-12 edit of discussioncomment-20346920 (post 20): update section added (full area-50 run started, out of cut ideas apart from the per-pair ones row, asks who else works on area 50/54). Read back: matches.
- 2026-12-12 19:02 post 22: question to motoki317 in #37904 (their thoughts; 15-cover, nine symmetry cases, q=8 recipe, no-14 side): https://github.com/open-goat/pequalnp-proofs/discussions/37904#discussioncomment-20347750 (read back, matches)
- 2026-12-12 21:40 post 23: reply to coolman-377 (floor 680 recorded, their nine area-49 profiles matched to our run, area-50 progress, area-54 overclaim corrected) discussioncomment-20350105 on #222671, in our floors thread under DC_kwDOV4BIxs4BNlOE. Read back: matches.
- 2026-12-13 17:25 UTC: post 26 (reply to coolman-377 on floor 681 and their three area-49 profiles; our tool struggles) on #222671: discussioncomment-20369312 (Piraco01's yes). Read back matches.
- 2026-12-13 17:37 UTC: post 27 (to brilliant-hq: profile-split task for no 14-cover and 15-17, declined proposals, single-threaded solvers, proof format, repos tagged into big tasks) on #222581 under discussioncomment-20256262: discussioncomment-20369542 (Piraco01's word). Read back matches.
- 2026-12-13 17:52 UTC: post 27 EDITED (Piraco01's yes): added the board-size paragraph (L-meta-171528 is 25 x 25, five of six directions; the 25 x 30 question stays open) and an edit note. Read back matches.
- 2026-12-13 18:12 UTC: post 27 EDITED again (Piraco01's yes): open-piece count corrected (1,886 from our crawl counted superseded splits; now the hub board's 1,012 open rows at 18:01 UTC); edit note updated. Read back matches.

- 2026-12-13 19:05 UTC: post 28 (reply to jr2macdo: their two split files pulled byte-exact with credit, compiled by us, 0 errors) POSTED in #222692 as discussioncomment-20371017, in the thread of 20362398; read-back matches.

- 2026-12-13 21:02 UTC: post 30 (heads-up: who is working on the area-54 tree; TheLarkInn's two open pieces and jr2macdo's five masks need takers) POSTED on #222671 as discussioncomment-20373123 (new top-level comment); read-back matches. Post 29 (Discord note for TheLarkInn) is for Piraco01 to send, not posted by us.
- 2026-12-14 10:33:48 UTC: post 32 (Energy cut read, floor 681 sizing, cover-size guess additions) as a top-level comment in #222671, discussioncomment-20386978. Read-back matches. User yes: "Yes, post it".
