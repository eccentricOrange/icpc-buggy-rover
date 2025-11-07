#include <string.h>
#include <stdbool.h>

#ifndef BUGGY_ROVER_H
#define BUGGY_ROVER_H

#define LAYOUT_SIZE 200
#define SEQUENCE_SIZE 10000

typedef struct {
    int r;
    int c;
    char layout[LAYOUT_SIZE][LAYOUT_SIZE];
    char sequence[SEQUENCE_SIZE];
    int min_changes;
} RoverMemory;

/* --- Helper functions for the solution --- */

static int dir_to_index(char dir) {
    switch (dir) {
        case 'N': return 0;
        case 'E': return 1;
        case 'S': return 2;
        case 'W': return 3;
    }
    return -1;
}

static bool has_cycle_dfs(int u, int adj[4][4], bool visited[4], bool rec_stack[4]) {
    visited[u] = true;
    rec_stack[u] = true;

    for (int v = 0; v < 4; v++) {
        if (adj[u][v]) {
            if (!visited[v]) {
                if (has_cycle_dfs(v, adj, visited, rec_stack)) {
                    return true;
                }
            } else if (rec_stack[v]) {
                return true; 
            }
        }
    }
    rec_stack[u] = false;
    return false;
}

static bool has_cycle(int adj[4][4]) {
    bool visited[4] = {false};
    bool rec_stack[4] = {false};

    for (int i = 0; i < 4; i++) {
        if (!visited[i]) {
            if (has_cycle_dfs(i, adj, visited, rec_stack)) {
                return true;
            }
        }
    }
    return false;
}

/**
 * @brief Calculate the minimum number of changes needed in the rulebook for the rover to follow its sequence.
 * @details Ignore the `RoverMemory::min_changes` field in the input structure, this is only for validation later.
 * @param memory Pointer to the RoverMemory structure containing the layout and sequence (any one of the test cases).
 * @return The minimum number of changes needed.
 */
int calculate_min_changes(const RoverMemory* memory) {
    
    // 1. Find the rover's starting position 'S'
    int r = 0, c = 0;
    bool found = false;
    for (int i = 0; i < memory->r; i++) {
        for (int j = 0; j < memory->c; j++) {
            if (memory->layout[i][j] == 'S') {
                r = i;
                c = j;
                found = true;
                break;
            }
        }
        if (found) break;
    }

    // 2. Initialize state
    int changes = 0;
    
    // Constraint graph: adj[u][v] = 1 means 'u' is preferred over 'v'.
    // N=0, E=1, S=2, W=3
    int adj[4][4] = {0};

    // Direction deltas: {N, E, S, W}
    int dr[] = {-1, 0, 1, 0};
    int dc[] = {0, 1, 0, -1};

    int seq_len = strlen(memory->sequence);

    // 3. Linearly scan the path
    for (int i = 0; i < seq_len; i++) {
        char move_char = memory->sequence[i];
        int chosen_idx = dir_to_index(move_char);

        // Constraints for this single move
        int new_constraints[4][4] = {0};

        // Check all 4 possible moves from the current position
        for (int j = 0; j < 4; j++) { // j = 0(N), 1(E), 2(S), 3(W)
            int nr = r + dr[j]; // potential new row
            int nc = c + dc[j]; // potential new col
            bool valid = false;

            // Check in-bounds
            if (nr >= 0 && nr < memory->r && nc >= 0 && nc < memory->c) {
                // Check not a rock
                if (memory->layout[nr][nc] != '#') {
                    valid = true;
                }
            }

            // If this move 'j' was valid, but *not* chosen...
            if (valid && j != chosen_idx) {
                // ...it implies: chosen_idx must be preferred over j.
                new_constraints[chosen_idx][j] = 1;
            }
        }

        // 4. Check for contradiction (cycle)
        int temp_adj[4][4];
        memcpy(temp_adj, adj, sizeof(adj));

        // Add the new constraints
        for(int u = 0; u < 4; u++) {
            for(int v = 0; v < 4; v++) {
                if(new_constraints[u][v]) {
                    temp_adj[u][v] = 1;
                }
            }
        }

        // Test if the combined rules create a cycle
        if (has_cycle(temp_adj)) {
            // CONTRADICTION!
            changes++;
            
            // Reset rulebook to *only* the new constraints
            memcpy(adj, new_constraints, sizeof(adj));
        } else {
            // NO CONTRADICTION
            // Add new constraints to the persistent rulebook
            memcpy(adj, temp_adj, sizeof(adj));
        }

        // 5. Update the rover's position
        r += dr[chosen_idx];
        c += dc[chosen_idx];
    }

    return changes;
}

#endif // BUGGY_ROVER_H