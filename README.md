# 🃏 Baccarat — Casino Card Game

A fully object-oriented implementation of the classic Baccarat card
game in C++, built as part of the **Object-Oriented Programming**
course at **Dhirubhai Ambani Institute of Information and Communication Technology (DA-IICT)**.

---

## 🎮 Game Rules

- Two hands are dealt: **Banker** and **Player**
- Each hand receives 2 cards initially
- Card values: Ace = 1, 2–9 = face value, 10 = 0
- Hand score = sum of cards mod 10
- If either hand scores **8 or 9** on first 2 cards → **Natural Win**,
  no third card drawn
- If one scores 8 and the other 9 → hand with **9 wins**
- Otherwise both hands draw a **third card**
- Hand closest to **9 wins**
- Bet pays **1:1** on a win, returned on a tie, lost on a loss

---

## 🏗️ OOP Design

| Class | Responsibility |
|---|---|
| `Card` | Stores suit and value, computes Baccarat score |
| `Deck` | Holds 40 cards, handles shuffling and dealing |
| `Hand` | Manages a set of cards, computes total score, detects natural win |
| `Player` | Tracks name, balance, and bet — handles win/lose/draw outcomes |
| `Game` | Orchestrates game flow, round logic, and winner determination |

---

## 💡 Features

- **Natural Win Detection** — if either hand scores 8 or 9 on first
  2 cards, no third card is drawn
- **Third Card Logic** — both hands draw a third card if no natural win
- **Betting System** — place bets each round with real balance tracking
- **Input Validation** — rejects invalid bet amounts and invalid choices
- **Play Again Loop** — keeps playing until player quits or goes broke
- **Automatic Game Over** — ends gracefully when balance hits zero

---

## 🛠️ Tech Stack

- **Language**: C++ (C++11)
- **Concepts**: Classes, Encapsulation, Constructors, Object Composition

---

## 🚀 How to Run

```bash
# Compile
g++ baccarat.cpp -o baccarat

# Run
./baccarat
```

---

## 📁 Repository Structure

```
├── baccarat.cpp       # Complete source code
├── game.PNG           # Gameplay screenshot
└── README.md
```
