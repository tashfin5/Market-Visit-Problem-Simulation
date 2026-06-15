# Market Visit Problem Simulation

<!-- Project Image Placeholder -->
![Project Image](<placeholder_for_project_image>)

## Overview
This project provides a multi-threaded C simulation demonstrating a synchronization problem, specifically focusing on an inventory system with both a physical market and an online store. 

The simulation models a scenario where multiple customers (including a specific customer named Alice) try to purchase a vase. It uses `pthreads` for concurrent execution and utilizes `mutex` locks and `semaphores` to ensure thread-safe inventory updates and prevent race conditions when multiple customers attempt to purchase items simultaneously.

## Features
- **Concurrent Customers**: Simulates multiple buyers trying to purchase the same product concurrently.
- **Inventory Synchronization**: A dedicated thread updates the online stock to match the physical market stock.
- **Thread Safety**: Employs `pthread_mutex` and `semaphore` to handle critical sections when the stock is updated or reduced.
- **Interactive Simulation**: Prompts the user to set initial market stock, online stock, and configure Alice's actions (whether she visits the market, searches online, and attempts a purchase).

## Files Included
- `Market-Visit-Problem-Simulation.c`: The main source code containing the threading logic, semaphores, and mutexes.
- `Market-Visit-Problem-Simulation-Report.pdf`: A detailed report covering the problem statement, methodology, and simulation results.

## Requirements
- GCC Compiler
- POSIX Threads (pthreads) library (standard on Linux/Unix systems)

## How to Run

1. **Compile the code:**
   ```bash
   gcc Market-Visit-Problem-Simulation.c -o simulation -lpthread
   ```

2. **Run the executable:**
   ```bash
   ./simulation
   ```

3. **Follow the Prompts:**
   - Enter the number of vases in the physical market.
   - Enter the number of vases available online.
   - Make decisions for Alice regarding her market visit, online search, and purchase intent.

## How it Works
1. **Sync Thread:** Periodically synchronizes the online inventory with the market inventory.
2. **Alice Thread:** Simulates Alice's decision-making process. If she chooses to buy, the thread attempts to safely decrement the online stock using locks.
3. **Customer Threads:** Other concurrent customers who also wait for the semaphore and attempt to purchase from the online stock.

## License
This project is for educational purposes.
