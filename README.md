# Erdős Problem #822 — exact density census for n+phi(n) and variants to 10^8

> **Correction / citation update (2026-12-26).** Definition correction (submission x6nhd3): 'max gap' here means the longest run of missing integers. Read every 'max gap' figure below with that definition. This correction supersedes any contrary novelty, priority, sharpness or wording claim anywhere below in this package. Signed: David Balsa <davidbp87@gmail.com>. Consent to publish: yes. AI disclosure: prepared with Muse Spark 1.3; David Balsa did not personally check this work. No peer review. Finite partial result only — not a complete solution and not prize-eligible.


Finite partial result only. Problem #822 asks whether {n+phi(n)} has
positive lower density; proved by Gabdullin–Iudelevich–Luca (2024), who also
treated n+tau(n) and n+omega(n); n+sigma(n) is the analogous question noted
on the problem page. No new density theorem, no complete solution, no prize.

## Result (exact counts of distinct values <= 10^8, results.txt)
- phi:   44,969,470 values, density 0.44969470, max gap 27 ending 64,676,630
- sigma: 31,013,417 values, density 0.31013417, max gap 48 ending 48,421,055
- tau:   66,738,236 values, density 0.66738236, max gap 12 ending 92,243,469
- omega: 69,238,638 values, density 0.69238638, max gap 5 ending 20,698,320
Checkpoint counts at 10^3..10^8 are in results.txt. Method: segmented
factorisation (main.c) computing phi/sigma/tau/omega exactly per block and
marking values in bitmaps; values <=N are complete since n+f(n)>n.

## Novelty check (2026-12-26, before computing)
OEIS A121048 (n+phi(n), b-file n=1..1000, Links checked) and A155085
(n+sigma(n), b-file n=1..20000) checked. Erdős Problem a Day page for #822
says nobody has sent an attempt yet; web/Zenodo/DataCite searches located
no December-2026 census claim. Dated search, not a priority proof; the
problem is solved in substance and not untouched.

## Verification
`./run.sh` recompiles, recomputes to 10^8 under nice -n 10, and runs
verify.py: independent Python sieves to 10^6 reproducing all four checkpoint
counts, OEIS A121048 initial values, and a negative control.
