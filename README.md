# ICPC 2025 Problem D: Buggy Rover

This is my solution to the problem "Buggy Rover" from the ICPC 2025 contest. Original problem statement: https://worldfinals.icpc.global/scoreboard/2025/finals/problems/D.pdf

## Running test cases

1.  Compile the code using the Makefile

    ```bash
    make rover-test-cases
    ```

2.  Run the test cases

    ```bash
    bin/rover-test-cases
    ```

Sample output:

```text
$ bin/rover-test-cases 
[PASS] Test case 1 passed in 13.000000 microseconds.
[PASS] Test case 2 passed in 11.000000 microseconds.
[PASS] Test case 3 passed in 10.000000 microseconds.
All test cases passed.
```

## Running with user input
1.  Compile the code using the Makefile

    ```bash
    make rover-inputs
    ```

2.  Run the program and provide input

    ```bash
    bin/rover-inputs
    ```

3.  Enter the input in the specified format specified in the problem statement. For example:

    ```text
    3 3
    ...
    ...
    S#.
    NEESNNWWSENESS
    ```

Sample interaction:

```text
$ bin/rover-inputs 
3 3
...
...
S#.
NEESNNWWSENESS
4
Time taken: 12.000000 us
```