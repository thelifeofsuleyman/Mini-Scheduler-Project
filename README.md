# Mini-Scheduler Project
![Project Status](https://img.shields.io/badge/Status-Finished-brightgreen)![Requirements](https://img.shields.io/badge/Requirements-Fulfilled-success)![Known Issues](https://img.shields.io/badge/Issues-0-green)![Tests](https://img.shields.io/badge/Tests-All%20Pass-brightgreen)


Note: This project was originally developed on the University of Strasbourg's internal GitLab. Migrated to GitHub for portfolio purposes.

## Team Members
- Shafizada Suleyman
- Aysu Abdullayeva

## Project Description
This project implements a simplistic process scheduler simulation. The scheduler manages processes with different priorities and executes them based on CPU capability constraints and scheduling rules.

### Key Components
1. **Workload Management**: Loading and parsing process information from input files
2. **Scheduling Algorithm**: Implementation of a priority-based scheduler with preemption
3. **Output Generation**: Visual representation of process execution timeline

## Algorithm Description (Pseudo-code)

```
function run_scheduler(items, nproc):
    Set sorting context for items
    Initialize arrays: running, waiting, runningCopy, waitingCopy (each size nproc)
    Initialize rsz = 0, wsz = 0, currentSum = 0  // Size trackers and CPU usage
    Initialize output character array for timeline visualization
    
    Print "[===Results===]"
    
    For each timestep t from 0 to MAX_TIME - 1:
        // Remove finished processes from running list
        rcsz = 0  // Reset copy size
        For each process idx in running (0 to rsz-1):
            If items[idx].duration < 0:
                currentSum -= items[idx].prio  // Process finished
            Else:
                runningCopy[rcsz++] = idx  // Keep in running
        
        Copy runningCopy to running, set rsz = rcsz
        
        // Add new processes that start at this time
        For each process p from 0 to nproc-1:
            If items[p].ts == t:  // Process starts at this time
                currentSum += items[p].prio
                If currentSum <= CPU_LIMIT:
                    Add p to running using adding_by_priority()  // Sort by priority
                Else:
                    Add p to waiting using adding_by_description()  // Sort by priority desc
                    currentSum -= items[p].prio
        
        Copy running/waiting arrays to their respective copies
        wcsz = wsz  // Save waiting size for modification
        
        // Try to move waiting processes to running if possible
        For each waiting process index wi from 0 to wsz-1:
            wp = waiting[wi]  // Get process index
            currentSum += items[wp].prio
            
            If currentSum <= CPU_LIMIT:
                Add wp to running using adding_by_priority()
                Remove wp from waitingCopy, update wcsz
                Continue to next waiting process
            
            currentSum -= items[wp].prio  // Restore sum as process couldn't be added
            
            // Try to preempt lower-priority running processes
            For each running process index ri from 0 to rsz-1:
                rp = running[ri]  // Get process index
                
                If items[rp].prio < items[wp].prio:  // Lower priority found
                    currentSum -= items[rp].prio  // Remove from CPU usage
                    Add rp to waitingCopy using adding_by_description()
                    Remove rp from runningCopy, update rcsz
                    
                    If items[wp].prio + currentSum <= CPU_LIMIT:  // Can now add wp
                        Add wp to runningCopy using adding_by_priority()
                        Remove wp from waitingCopy, update wcsz
                        currentSum += items[wp].prio
                        Break inner loop
                Else:
                    Break inner loop  // No more lower priority processes
            
            // Update arrays after potential changes
            Copy runningCopy to running, update rsz
        
        // Final array updates after all preemptions
        Copy waitingCopy to waiting, wsz = wcsz
        Copy runningCopy to running, rsz = rcsz
        
        // Update output for each process for this time unit
        For each process p from 0 to nproc-1:
            If items[p].ts > t:
                Append "." to output[p]  // Not started yet
            Else if p is in running (use contains() function):
                Append "R" to output[p]  // Running
                items[p].duration--  // Decrease remaining time
            Else if p is in waiting (use contains() function):
                Append "." to output[p]  // Waiting
            Else:
                Append "_" to output[p]  // Finished
    
    // Print output timeline for each process
    For each process i from 0 to 9:
        If output[i] is not empty:
            Print "i\t[output timeline]"
    
    Free allocated memory
```

## Complexity Analysis

### Time Complexity

The time complexity of our scheduling algorithm can be analyzed as follows:

1. **Initialization**: O(nproc) - Initializing arrays for tracking processes
2. **Scheduling Round**: O(MAX_TIME * nproc²)
   - For each timestep (MAX_TIME iterations):
     - Removing finished processes: O(nproc)
     - Adding new processes: O(nproc * log(nproc)) due to sorting
     - Moving waiting processes to running: O(nproc²) in worst case due to nested loops
     - Updating output: O(nproc)

The overall time complexity is dominated by the nested loops in the scheduling round, resulting in O(MAX_TIME * nproc²) for the entire simulation.

### Space Complexity

The space complexity is O(nproc + MAX_TIME), which accounts for:
- Arrays to track running and waiting processes: O(nproc)
- Output array for timeline visualization: O(nproc * MAX_TIME)

## Implementation Details

Our implementation consists of several modules:

1. **workload.c/h**: Handles loading and parsing workload files
2. **sort.c/h**: Provides comparison functions for sorting processes
3. **cpu.c/h**: Manages arrays of running and waiting processes
4. **scheduler.c/h**: Implements the core scheduling algorithm
5. **main.c**: Entry point of the program, parses arguments and runs the scheduler

## Compilation and Execution

Creating execuable program 
```
make
```
To run the scheduler:
```
./test-sched.sh ./src/sched
```
# Setup Instructions
1. Ensure executable permissions:
   ```bash
   chmod +x test-sched.sh
   chmod +x src/sched
   ```
2. Run tests with:
   ```bash
   ./test-sched.sh src/sched
   ```

## Results and Testing

The scheduler correctly implements the specified requirements:
- It reads workload specifications from input files
- It processes tasks according to their priorities
- It correctly handles process preemption
- It generates the required output format

## Project Status

The project fully implements all the required features:
- Workload parsing from file input
- Process scheduling according to specified rules
- Correct handling of CPU capacity limits
- Proper visualization of process execution timeline

All test cases in the provided test directory pass successfully.

### Additional Features (Optional)
- Detailed logging of scheduling decisions
- Visual chronogram representation of process execution

