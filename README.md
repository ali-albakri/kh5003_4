# Task 4 - Deadlock Detection
AA2401221

## KH5003 - Operating Systems, Security and Networking

*This task implements a Deadlock Detection algorithm for a system with multiple processes and resource types. The program reads system state information from an input file and determines whether a deadlock exists by simulating process completion based on currently available resources.*

___

## Requirements

- Develop a program that implements a **deadlock detection algorithm** for a system with multiple processes and resource types.
- The program must read system state information from an **external input file**, including:
  - Number of processes
  - Number of resource types
  - Existing resource vector
  - Allocation matrix
  - Request matrix
- The program must calculate the **available resource vector** using the formula:
