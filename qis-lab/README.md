# qis-lab

Private workspace for quantum information science research: notes, simulation code and paper drafts.

## Layout

```
notes/     reading notes, derivations, meeting notes
code/      simulation scripts and small libraries
papers/    LaTeX sources and submission drafts
data/      small input data (large binaries stay out of git)
```

## Conventions

- One folder per project under `code/`, each with its own `README.md` describing how to run it.
- Figures are regenerated from scripts; only the scripts and final PDFs are committed.
- Commit messages: `type: short summary` (`feat` / `fix` / `docs` / `exp` / `refactor`).
- Large datasets, COMSOL models and build artifacts are ignored (see `.gitignore`).

## Environment

Python 3.11+, NumPy / SciPy / QuTiP / Matplotlib. Install with `pip install -r code/requirements.txt` once the first project lands.

## Quick start

```
git clone https://github.com/xxk-phy/qis-lab.git
cd qis-lab
```
