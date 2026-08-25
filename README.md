#Persistent Priority Queue

>About the Project

*This project is a simple implementation of a persistent priority queue in C++.
*The queue supports inserting items, finding the item with the highest or lowest priority, updating an item, deleting an item and checking whether the queue is empty.
*The queue data is stored in a file called `priority_queue.dat`, so the data is not lost when the program is closed.

>Operations

The following operations are implemented:

* insert
* extract_min
* extract_max
* peek
* update
* delete
* is_empty

>How It Works

I used a vector to store the queue items while the program is running.
Each item has:

* ID
* Priority
* Value

The data is loaded from `priority_queue.dat` and saved back to the file whenever the queue is modified.

`min_element` is used to find the item with the lowest priority and `max_element` is used to find the item with the highest priority.

>Files

* `module.cpp` - main implementation
* `priority_queue.dat` - stores the queue data
* `README.md` - project information and instructions

>How to Run

Compile the program using:

```bash
g++ module.cpp -o module
