# Tralelo - Project evaluation

## Code Quality

- The code is commented (and comments formatted appropriately in headers),
  however this is not the case in the scheduler logic implementation which lacks 
  to explain the ideas. Those comments often do not help really clarify
  the implementation, e.g the lines after `// Clean finished processes` does not do this 
  action directly but just omit the processes that have a duration <0 from
  addition to array `run_tmp`. The comments should exaplain that.

- Regarding the file organization, separate compilation, etc, everything is good.


## Tests

- Does not meet the requirement 'reads input data on stdin'.
- All tests passed.


## Report


### Algo Description

The algorithm description is not too helpful. It keeps all the details of the
implementation and does not really help see the significant phases and ideas.
You should have explained the choice of the data structures, why are those
two queue copies needed.

The algo description and the code do not really match, as shown below
if-else branches are inverted between code and pseudo-code, variable
names are changed but the pseudo code is as complex as the real C code.

```c
    // Clean finished processes
        for (int i = 0; i < running; ++i) {
            int pid = run_queue[i];
            if (items[pid].duration >= 0)
                run_tmp[next_run++] = pid;
            else
                cpu_load -= items[pid].prio;
        }
        memcpy(run_queue, run_tmp, next_run * sizeof *run_queue);
        running = next_run;
```

```
// Remove finished processes from running list
        rcsz = 0  // Reset copy size
        For each process idx in running (0 to rsz-1):
            If items[idx].duration < 0:
                currentSum -= items[idx].prio  // Process finished
            Else:
                runningCopy[rcsz++] = idx  // Keep in running
        
        Copy runningCopy to running, set rsz = rcsz
```

## Complexity Analysis

- You have not discussed the choice of your data structures. This is bad
  after a course entitled DSA. This has an impact of course on complexity.
  You use simple linear arrays, use qsort on it, but nowhere you question this choice. 

- I wished the complexity analysis has been more detailed by pointing which significant instructions costs what. The overall assessment is true but the reader needs to see how this was constructed,
for example for the important phase starting at `// Try to move waiting processes to running if possible`
which is indeed in $n^2$ you should have labelled it to refer to it.
Of course, if you had splitted the phases in functions, that would have been the right way to go.


## Project Status

Why do you mention in the end the two 'Additional Features (Optional)' that are non implemented? This is unclear.



