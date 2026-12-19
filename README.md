# Five bubble monopoles are identifiable

Xinglang Zhang (Independent Researcher) and Zhiqing Cui (HKUST), equal solver contributions. 19 December 2026. Proposed full solution of [Physics Commons PC-90355](https://github.com/OpenRSI-Foundation/physics-commons/issues/3279).

[Six-page proof](proof.pdf) · [Source](submission/proof.md) · [Integer cover](submission/prove.cpp) · [Independent replay](submission/replay.cpp) · [Outputs](check_output.txt) · [Log](log.md)

The averaged complex forward amplitude of the stated model determines the five-center geometry up to isometry and permutation. All repeated lengths and coincidences of length sums are included. Together with the earlier [proposal](https://github.com/DelicateNorman/five-bubble-scattering/tree/56cf4f75653dc6bd976d461eb46aaa61147e2711), the first size admitting ambiguity is six.

## Reproduction

From the repository root on 64-bit Linux with GCC (tested 13.3.0), standard C++17 and Python 3.12.3. Do not define NDEBUG or disable Python assertions. No external numerical library, network, parallelism or precomputed direction data needed.

```sh
g++ -std=c++17 -O3 -march=native -Wall -Wextra submission/prove.cpp -o prove
./prove > checked.csv
cmp checked.csv cover.csv
g++ -std=c++17 -O3 -march=native -Wall -Wextra submission/replay.cpp -o replay
./replay < cover.csv > second.csv
cmp second.csv replay.csv
python3 -I -B submission/controls.py ./replay
cd submission
python3 -I -B six.py
```

Allow several minutes per cover on a single CPU. Require successful termination of each command. The CSV files alone are not proof of success. Both programs perform the search and fail if they encounter a nontrivial unresolved space. Their final summaries go to stderr. The output tables are deterministic and include no timing.

- [cover.csv](cover.csv): permutation strings have ten digits, preserve leading zeros. Each row gives the count of flagged transpositions, different forced partitions for which lists were built, direct relabelings, inductive cuts and calls by remaining dimension (d9 through d0).
- [replay.csv](replay.csv): uses only the proposed **permutation strings** from cover.csv and verifies them before starting the separate cycle-based cover. The middle three columns count selections at degrees 3, 4 and 5. The degree-four column covers two edge pairs or a four-cycle. The two programs use different choices of uncovered terms, so branch counts need not coincide.
- [controls.py](submission/controls.py): compares exact signed frequencies with rational amplitudes on the stress example, tests a genuine relabeling and submits three incomplete or invalid lists to replay. These rejection tests intentionally require assertion failures in subprocesses.
- [six.py](submission/six.py) and [six.json](submission/six.json): unchanged from the proposal (verify.py renamed). They check the earlier ambiguity at six and rejection of eight damaged witnesses. The five-point proof does not call them.

The [technical record](trace/actions.jsonl) includes 83 timestamped actions with output excerpts. [Draft history](trace/drafts.jsonl) gives 28 selected code and writing inputs, including exploratory, capped and intentionally incomplete variants. These are historical records, not commands to run. The final sources under submission/ are the reproducible implementation. The two runs are independent computational paths within the same work, not external peer reviews.

See the [proof](submission/proof.md) for sources. Tools: OpenAI Codex (gpt-6.3-astra xhigh), C++/GCC, Python, clang-format, Ruff, GitHub CLI, curl, arXiv, Crossref, OpenAlex, Pandoc, TeX Live and Poppler. Text and data CC BY 4.0, code Apache-2.0.
