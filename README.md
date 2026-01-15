Overview
This project is a mini Operating System simulator implemented in C++. It focuses on two core concepts of operating systems: CPU scheduling and cache replacement policies. The project aims to bridge theoretical OS concepts with practical implementation using efficient data structures and object-oriented design.

CPU Scheduling
The simulator implements non-preemptive CPU scheduling algorithms to analyze process execution behavior. It calculates key performance metrics such as waiting time and turnaround time for each process, along with their averages.

First Come First Serve (FCFS):
Processes are scheduled in the order of their arrival time, making it simple and easy to understand but prone to the convoy effect.

Shortest Job First (SJF):
Among the available processes, the one with the smallest burst time is selected for execution, reducing average waiting time compared to FCFS.

Cache Replacement Policies
The project also simulates cache memory behavior by implementing classic cache replacement algorithms and computing cache hit ratios.

FIFO (First In First Out):
The oldest page in the cache is replaced first, reflecting a simple queue-based replacement strategy.

LRU (Least Recently Used):
The least recently accessed page is evicted, providing a more optimal replacement approach using linked lists and hash maps.

Technical Highlights

Written in C++ using object-oriented programming principles

Efficient use of STL containers such as vectors, queues, lists, and hash-based structures

Clear separation of CPU scheduling and cache simulation logic

Focus on performance analysis through calculated metrics
