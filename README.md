# Expense Tracker

A desktop budget tracker written in C++. Set a budget, add your expenses, and see where the money goes on a live bar chart.

## Features

- Add and delete expenses in five categories: Food, Transport, Bills, Fun and Other
- Set a budget, or increase it later
- Bar chart of spending by category, which turns red when you go over budget
- Shows your remaining balance and largest expense

## Run it

1. Install [SplashKit](https://splashkit.io/installation/), a free library for C++ beginners. It includes the `skm` command used below.
2. Download this project:

   ```bash
   git clone https://github.com/anshgarg-01110/budget-tracker.git
   cd budget-tracker
   ```

3. Compile and run. On Windows, use the MSYS2 MINGW64 terminal:

   ```bash
   skm clang++ program.cpp -o program
   ./program
   ```

## Current limits

- Expenses are not saved when you close the app
- It holds up to 100 expenses, and the on-screen list shows the first 12

## Built with

C++ (structs, enums, arrays, pointers) and SplashKit graphics.
