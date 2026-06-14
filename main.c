#include <stdio.h>
#include <stdlib.h> 
#include <string.h> 
#include <unistd.h> 

// Structure to hold a key press event
typedef struct {
    char* key;
    int delay_ms;
} KeyPress;

// Structure to hold a sequence of key presses
typedef struct {
    char name[50];
    KeyPress* presses;
    int count;
} Sequence;

#define MAX_SEQUENCES 10
#define MAX_PRESSES_PER_SEQUENCE 50
#define MAX_KEY_LENGTH 10

Sequence sequences[MAX_SEQUENCES];
int sequence_count = 0;

// Function to simulate a key press (placeholder)
void simulate_key_press(const char* key) {
    printf("Simulating key press: %s\n", key);
    // In a real application, this would interact with the OS to send key events.
    // For this example, we just print to the console.
}

// Function to execute a sequence
void execute_sequence(const char* sequence_name) {
    for (int i = 0; i < sequence_count; ++i) {
        if (strcmp(sequences[i].name, sequence_name) == 0) {
            printf("Executing sequence: %s\n", sequence_name);
            for (int j = 0; j < sequences[i].count; ++j) {
                simulate_key_press(sequences[i].presses[j].key);
                if (sequences[i].presses[j].delay_ms > 0) {
                    usleep(sequences[i].presses[j].delay_ms * 1000);
                }
            }
            printf("Sequence %s finished.\n", sequence_name);
            return;
        }
    }
    printf("Error: Sequence '%s' not found.\n", sequence_name);
}

// Function to add a new sequence
void add_sequence(const char* name) {
    if (sequence_count >= MAX_SEQUENCES) {
        printf("Error: Maximum number of sequences reached.\n");
        return;
    }
    strcpy(sequences[sequence_count].name, name);
    sequences[sequence_count].presses = malloc(MAX_PRESSES_PER_SEQUENCE * sizeof(KeyPress));
    if (sequences[sequence_count].presses == NULL) {
        perror("Failed to allocate memory for presses");
        exit(EXIT_FAILURE);
    }
    sequences[sequence_count].count = 0;
    sequence_count++;
    printf("Sequence '%s' created.\n", name);
}

// Function to add a key press to a sequence
void add_key_to_sequence(const char* sequence_name, const char* key, int delay_ms) {
    for (int i = 0; i < sequence_count; ++i) {
        if (strcmp(sequences[i].name, sequence_name) == 0) {
            if (sequences[i].count >= MAX_PRESSES_PER_SEQUENCE) {
                printf("Error: Maximum key presses for sequence '%s' reached.\n", sequence_name);
                return;
            }
            strcpy(sequences[i].presses[sequences[i].count].key, key);
            sequences[i].presses[sequences[i].count].delay_ms = delay_ms;
            sequences[i].count++;
            printf("Added key '%s' with delay %dms to sequence '%s'.\n", key, delay_ms, sequence_name);
            return;
        }
    }
    printf("Error: Sequence '%s' not found for adding key press.\n", sequence_name);
}

// Function to free allocated memory
void free_sequences() {
    for (int i = 0; i < sequence_count; ++i) {
        free(sequences[i].presses);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <sequence_name>\n", argv[0]);
        return 1;
    }

    // Define some example sequences
    add_sequence("type_hello");
    add_key_to_sequence("type_hello", "h", 100);
    add_key_to_sequence("type_hello", "e", 100);
    add_key_to_sequence("type_hello", "l", 100);
    add_key_to_sequence("type_hello", "l", 100);
    add_key_to_sequence("type_hello", "o", 100);

    add_sequence("open_terminal");
    add_key_to_sequence("open_terminal", "Ctrl+Alt+T", 500); // Example for a special key combo

    // Execute the requested sequence
    execute_sequence(argv[1]);

    // Clean up allocated memory
    free_sequences();

    return 0;
}
