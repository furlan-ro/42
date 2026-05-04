# 42 — Student Projects Portfolio

[![Projects](https://img.shields.io/badge/42%20Projects-portfolio-blue)](#)

This repository contains the 42 curriculum projects I worked through, organised by ring so each subject stays easy to find. Every project folder includes the source code, a `Makefile`, and a README with the build steps and the notes I wanted to keep with the project.

The documentation stays close to the code: each README explains what the project does, how to build it, and any details that matter when reviewing it later.

Table of contents
- [About 42](#about-42)
- [Repository layout](#repository-layout)
- [How to build & run](#how-to-build--run)
- [Project notes](#project-notes)

## About 42

42 is a peer-driven, project-based programming school. Learning is organised around real programming projects rather than lectures. Key principles:

- Peer learning: students learn by working together, reviewing each other's work, and solving problems collaboratively.
- Project-based: each subject is a practical project that enforces good coding practices and real-world constraints.
- Autonomy and responsibility: students lead their learning, from reading the subject to submitting their work for evaluation.
- Continuous evaluation: projects are graded with checkers, intra-evaluations and peer reviews; there are strict coding standards (Norminette) and constraints.

This repo follows that approach: each project README explains the subject goals, the constraints the project enforces, and the details that mattered while I was building it.

## Repository layout

- `COMMON CORE/` — Core projects grouped by ring (0 RING .. 3 RING). Each ring contains several projects and exercises.
- Each project folder contains: source files, `Makefile`, and a project-specific `README.md`.

## How to build & run

1. Open a terminal in the project's folder, for example:

```bash
cd "COMMON CORE/2 RING/push_swap"
```

2. Build with `make` (each project has its own `Makefile`):

```bash
make
```

3. Use the project's README for usage examples, test commands and evaluation tips.

## Project notes

- Keep each README focused on the actual project and update it when the code changes.
- Add screenshots or example output only when they help explain the project.
- Keep commits focused and include the project or subject name in commit messages.

---

Author: Rodrigo Furlan Silva

License: see project folders (add a license file if you wish to publish this repo)
