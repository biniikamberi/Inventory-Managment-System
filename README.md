# 📦 Inventory Management System — C++

A terminal-based inventory management system built in C++ from scratch.
Manages products, tracks stock, handles buying/selling, and persists data between sessions.

## Features
- Add, remove, and search products by ID
- Buy and sell products with automatic stock tracking
- Wallet system that tracks balance, total spent, and total earned
- Full transaction history (BUY/SELL logs)
- Sort inventory by price ascending or descending
- Save and load inventory and transaction history from CSV files
- Input validation — handles bad input without crashing
- Clean terminal UI with screen clearing between actions

## Project Structure
- `main.cpp` — entry point, menu loop
- `Inventory.cpp` — core inventory logic (add, remove, buy, sell, sort, save/load)
- `Product.h` — Product class (id, name, price, quantity)
- `wallet_inv.h` — Wallet class (balance, history, save/load)
- `Transcations.h` — Transaction struct and BUY/SELL enum
- `RANDOM.h` — Random number utility (int, float, double, bool)
- `clamp.h` — Generic clamp template utility

## How to Build & Run
```bash
g++ -std=c++17 main.cpp -o inventory
./inventory
```

## How to Use
On first run the wallet starts with $1000.
Use the menu to add products, buy/sell stock, and check your wallet.
All data saves automatically when you choose option 12.
Next time you run it, everything loads back in.

## What I Learned
- OOP in C++ (classes, headers, separation of concerns)
- File I/O with fstream (save/load CSV)
- STL — vectors, algorithms, sorting with lambdas
- Input validation with cin fail states
- Building your own utility header libraries
- Template functions (clamp.h)
