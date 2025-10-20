---

### `README.md` for Project 2: Multithreaded Bus Simulation

```markdown
# Multithreaded Bus Simulation

## Overview
*   Designed and implemented a multithreaded simulation in C to model student transportation via a bus to a university.
*   Incorporates specific boarding rules and simulates the entire journey with realistic constraints.
*   Serves as a practical demonstration of concurrent programming principles, including thread synchronization and resource management.

## Key Features
*   **Multithreaded Architecture:** Utilizes POSIX threads (`pthread`) to simulate concurrent student and bus activities.
*   **Synchronization Mechanisms:** Employs mutexes, semaphores, condition variables, and barriers to ensure orderly interactions and prevent race conditions between threads.
*   **Capacity and Departmental Limits:** Implements realistic constraints for bus capacity (e.g., 4 students) and per-department student limits for boarding.
*   **Dynamic Student Generation:** Simulates the creation of students with varying attributes (e.g., department, study time) and their movement through different stages of the simulation.
*   **Status Monitoring:** Provides real-time output of the simulation state, including student locations at different stops and on the bus.

## How to Compile and Run

### Prerequisites
*   A C compiler (e.g., GCC)
*   `make` utility
*   POSIX threads library (`-pthread` flag usually sufficient with GCC)

### Steps
1.  **Clone the repository:**
    ```bash
    git clone [your-repo-link]
    cd [your-repo-name-for-bus-simulation]
    ```
2.  **Compile the source code using the provided Makefile:**
    ```bash
    make
    ```
    *Alternatively, manual compilation:*
    ```bash
    gcc -o bus bus.c -pthread # Ensure to link with pthreads library
    ```
3.  **Run the simulation:**
    ```bash
    ./bus
    ```
    The program will then prompt you to enter the number of students for the simulation (e.g., between 4 and 200).

## Expected Output
The simulation will print status updates indicating:
*   Student creation.
*   Bus location changes (Stop A, traveling, Stop B).
*   Students boarding the bus.
*   Students getting off the bus.
*   Students moving to the university.

## Contributing
Feel free to fork the repository, make improvements, and submit pull requests.

## License
[Specify your license here, e.g., MIT, Apache 2.0, etc.]
