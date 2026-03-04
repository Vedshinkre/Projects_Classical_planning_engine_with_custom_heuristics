# Classical Planning & Heuristic Search Engine

## Overview
[cite_start]This repository contains the core components of a classical planning engine, developed in C++ as part of the Artificial Intelligence coursework at Saarland University[cite: 1, 2, 276]. [cite_start]The project focuses on implementing and optimizing various heuristic search algorithms to solve complex planning tasks represented in the FDR/STRIPS formalism[cite: 80]. 

The engine evaluates state-space graphs and calculates the optimal path to a goal state using state-of-the-art heuristics, ranging from baseline goal-counting to advanced delete-relaxation and pattern database abstractions.

---

## Features & Implemented Algorithms

### 1. Baseline Heuristics
* [cite_start]**Blind Heuristic ($h^{0}$):** A trivially admissible heuristic that returns 0 for goal states and the minimal operator cost for non-goal states[cite: 5, 9, 10].
* [cite_start]**Goal-Counting Heuristic ($h^{GC}$):** An inadmissible heuristic that evaluates states by counting the number of goal facts that have not yet been achieved[cite: 5, 12, 13].

### 2. Delete-Relaxation Heuristics
* [cite_start]**Max Heuristic ($h^{max}$):** Computes the cost of achieving a set of facts by ignoring the delete effects of actions, updating a fact cost table to find the greatest cost among the facts[cite: 80, 104, 106].
* [cite_start]**FF Heuristic ($h^{FF}$):** Extracts a delete-relaxed plan from a best supporter function (like $h^{max}$) by backtracing from the goal facts to the initial state without considering delete effects[cite: 88, 115, 127].

### 3. Abstraction & Pattern Database Heuristics
* [cite_start]**Perfect Heuristic via Regression Search ($h^{*}$):** Computes the exact minimum distance from goal states to all other states by constructing a weighted directed regression graph and applying Dijkstra's algorithm[cite: 185, 192, 194, 199].
* **Pattern Database Heuristic ($h^{P}$):** An abstraction heuristic that pre-computes and stores lookup tables for abstract states using syntactic projections of the planning task, ensuring $\mathcal{O}(|P|)$ runtime complexity during evaluation[cite: 163, 174, 212, 215].
* [cite_start]**Cliques Heuristic ($h^{\mathcal{C}}$):** Combines multiple Pattern Databases by calculating the maximal cliques in a compatibility graph, maximizing the sum of heuristic values across patterns[cite: 164, 165, 178, 233].

---

## Technical Stack
* [cite_start]**Language:** C++ [cite: 31, 276]
* **Domain:** Artificial Intelligence, Classical Planning, Graph Search [cite: 2, 5, 194]
* [cite_start]**Concepts:** Heuristic Design, State Abstraction, Delete Relaxation, Regression Search, Dijkstra's Algorithm [cite: 79, 163, 192, 199]
