# Classical Planning & Heuristic Search Engine

## 📌 Overview

This repository contains the core components of a **classical planning engine**, developed in C++ as part of Artificial Intelligence coursework at Saarland University.

The project focuses on implementing and optimizing multiple heuristic search algorithms to solve complex planning tasks represented in the **FDR / STRIPS formalism**.

The engine evaluates state-space graphs and computes optimal plans to reach goal states using state-of-the-art heuristics — ranging from baseline goal-counting methods to advanced delete-relaxation techniques and abstraction-based pattern databases.

---

## 🧠 Core Concepts

- Classical Planning (STRIPS / FDR)
- State-Space Search
- Admissible & Inadmissible Heuristics
- Delete Relaxation
- State Abstraction
- Regression Search
- Optimal Graph Algorithms

---

## ⚙️ Features & Implemented Algorithms

### 1️⃣ Baseline Heuristics

#### **Blind Heuristic (h⁰)**

A trivially admissible heuristic:

- Returns `0` for goal states  
- Returns the minimal operator cost for non-goal states  

Serves as a theoretical lower bound and baseline comparison.

---

#### **Goal-Counting Heuristic (hᴳᶜ)**

An inadmissible heuristic that:

- Counts the number of goal facts not yet satisfied
- Provides fast but optimistic estimates

Useful for speed-oriented search strategies.

---

### 2️⃣ Delete-Relaxation Heuristics

Delete-relaxation heuristics ignore the negative effects (delete lists) of actions, simplifying the planning problem.

---

#### **Max Heuristic (hᵐᵃˣ)**

- Computes the cost of achieving a set of goal facts
- Maintains a fact-cost table
- Updates costs by propagating action costs forward
- Returns the maximum cost among goal facts

Admissible and computationally efficient.

---

#### **FF Heuristic (hᶠᶠ)**

- Builds upon delete relaxation
- Extracts a relaxed plan using a best-supporter function
- Backtraces from goal facts to the initial state
- Ignores delete effects during extraction

Typically more informative than `hᵐᵃˣ`, though inadmissible.

---

### 3️⃣ Abstraction & Pattern Database Heuristics

These heuristics improve accuracy by reducing the state space via abstraction.

---

#### **Perfect Heuristic via Regression Search (h\*)**

- Constructs a weighted directed regression graph
- Performs backward search from goal states
- Uses **Dijkstra's Algorithm** to compute exact distances
- Produces the true optimal cost-to-go for all reachable states

This represents the theoretical upper benchmark for heuristic quality.

---

#### **Pattern Database Heuristic (hᴾ)**

An abstraction heuristic that:

- Projects the planning task onto a subset of variables (pattern)
- Pre-computes exact distances for abstract states
- Stores them in lookup tables (Pattern Databases)
- Ensures evaluation time of:

```
O(|P|)
```

where `P` is the selected pattern.

This balances computational overhead and heuristic accuracy.

---

#### **Cliques Heuristic (hᶜ)**

- Combines multiple Pattern Databases
- Builds a compatibility graph between patterns
- Computes maximal cliques
- Sums heuristic values across compatible abstractions

This maximizes heuristic informativeness while maintaining admissibility.

---

## 🏗️ System Architecture

The engine operates through:

1. **State Representation Layer**  
   Encodes planning states using factored variable assignments.

2. **Successor Generation Module**  
   Applies operators according to preconditions and effects.

3. **Heuristic Evaluation Layer**  
   Dynamically computes heuristic estimates using selected strategies.

4. **Search Engine Core**  
   Executes graph search (e.g., A*, regression search) guided by heuristics.

---

## 🛠 Technical Stack

- **Language:** C++
- **Domain:** Artificial Intelligence, Classical Planning, Graph Search
- **Core Algorithms:**
  - A* Search
  - Regression Search
  - Dijkstra’s Algorithm
- **Advanced Concepts:**
  - Heuristic Design
  - State Abstraction
  - Delete Relaxation
  - Pattern Databases
  - Admissibility & Optimality Guarantees

---

## 🎯 Learning Outcomes

This project demonstrates:

- Deep understanding of heuristic design trade-offs
- Practical implementation of admissible and inadmissible heuristics
- Efficient graph algorithm integration
- Abstraction-based state-space reduction
- Theoretical and empirical evaluation of heuristic performance

---

## 🚀 Purpose

The engine serves both as:

- A research-oriented exploration of heuristic planning  
- A modular foundation for extending into advanced planning systems  

It provides a clear comparison between baseline heuristics and advanced abstraction-based approaches within a unified search framework.
