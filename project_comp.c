// Abbeche Ahmed Djamel Eddine 
// Bennoui Fouad 
// Boudjema Mohamed Djamel Eddine 
// Speciality : Network / Group : 01


#include <stdio.h>
#include <string.h>

#define MAX_STATES 20
#define MAX_SYMBOLS 10


int num_states, num_symbols;
char alphabet[MAX_SYMBOLS];

int starting_state;
int final_state_list[MAX_STATES];
int isFinalState[MAX_STATES];  


int transition_table[MAX_STATES][MAX_SYMBOLS][MAX_STATES];
int epsilon_transitions[MAX_STATES][MAX_STATES];


int epsilon_closure[MAX_STATES][MAX_STATES];


void readNFA() {
    int i, j, k;
    int num_final_states;
    
    printf("Enter number of states: ");
    scanf("%d", &num_states);

    printf("Enter number of symbols: ");
    scanf("%d", &num_symbols);

    printf("Enter the symbols (space separated):\n");
    for (i = 0; i < num_symbols; i++) {
        scanf(" %c", &alphabet[i]);
    }

    printf("Enter start state: ");
    scanf("%d", &starting_state);

    printf("How many final states? ");
    scanf("%d", &num_final_states);

    
    memset(isFinalState, 0, sizeof(isFinalState));
    printf("Enter final states:\n");
    for (i = 0; i < num_final_states; i++) {
        scanf("%d", &final_state_list[i]);
        isFinalState[final_state_list[i]] = 1;
    }

    
    memset(transition_table, 0, sizeof(transition_table));
    memset(epsilon_transitions, 0, sizeof(epsilon_transitions));

    int total_transitions;
    printf("Enter number of transitions: ");
    scanf("%d", &total_transitions);

    printf("Enter transitions (format: from_state symbol to_state)\n");
    printf("Use 'e' for epsilon transitions:\n");
    
    for (i = 0; i < total_transitions; i++) {
        int from_state, to_state;
        char symbol;
        scanf("%d %c %d", &from_state, &symbol, &to_state);

        if (symbol == 'e') {  
            epsilon_transitions[from_state][to_state] = 1;
        } else {
            
            for (j = 0; j < num_symbols; j++) {
                if (alphabet[j] == symbol) {
                    transition_table[from_state][j][to_state] = 1;
                    break;
                }
            }
        }
    }
}


void computeEClosure() {
    int state, reachable_state, intermediate;
    
    
    for (state = 0; state < num_states; state++) {
        memset(epsilon_closure[state], 0, sizeof(epsilon_closure[state]));
        epsilon_closure[state][state] = 1;  

        
        int something_changed = 1;
        while (something_changed) {
            something_changed = 0;
            
            for (reachable_state = 0; reachable_state < num_states; reachable_state++) {
                if (epsilon_closure[state][reachable_state]) {
                    
                    for (intermediate = 0; intermediate < num_states; intermediate++) {
                        if (epsilon_transitions[reachable_state][intermediate] && 
                            !epsilon_closure[state][intermediate]) {
                            epsilon_closure[state][intermediate] = 1;
                            something_changed = 1;
                        }
                    }
                }
            }
        }
    }
}


void computeNewTransitions(int new_transitions[MAX_STATES][MAX_SYMBOLS][MAX_STATES]) {
    int from, symbol_idx, intermediate1, intermediate2, to;
    
    
    memset(new_transitions, 0, sizeof(int) * MAX_STATES * MAX_SYMBOLS * MAX_STATES);

    
    for (from = 0; from < num_states; from++) {
        for (symbol_idx = 0; symbol_idx < num_symbols; symbol_idx++) {
            
            
            for (intermediate1 = 0; intermediate1 < num_states; intermediate1++) {
                if (epsilon_closure[from][intermediate1]) {
                    
                    
                    for (intermediate2 = 0; intermediate2 < num_states; intermediate2++) {
                        if (transition_table[intermediate1][symbol_idx][intermediate2]) {
                            
                            
                            for (to = 0; to < num_states; to++) {
                                if (epsilon_closure[intermediate2][to]) {
                                    new_transitions[from][symbol_idx][to] = 1;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}


void computeNewFinalStates(int new_final_states[MAX_STATES]) {
    int state, reachable;
    
    memset(new_final_states, 0, sizeof(int) * MAX_STATES);


    for (state = 0; state < num_states; state++) {
        for (reachable = 0; reachable < num_states; reachable++) {
            if (epsilon_closure[state][reachable] && isFinalState[reachable]) {
                new_final_states[state] = 1;
                break;  
            }
        }
    }
}


void displayNFA(int new_transitions[MAX_STATES][MAX_SYMBOLS][MAX_STATES],
                int new_final_states[MAX_STATES]) {
    int state, symbol_idx, next_state;

    printf("\n=== NFA without epsilon transitions ===\n");
    printf("Start state: %d\n", starting_state);

    printf("Final states: ");
    int first = 1;  
    for (state = 0; state < num_states; state++) {
        if (new_final_states[state]) {
            if (!first) printf(", ");
            printf("%d", state);
            first = 0;
        }
    }
    printf("\n");
    
    printf("\nTransition table:\n");
    for (state = 0; state < num_states; state++) {
        for (symbol_idx = 0; symbol_idx < num_symbols; symbol_idx++) {
            for (next_state = 0; next_state < num_states; next_state++) {
                if (new_transitions[state][symbol_idx][next_state]) {
                    printf("δ(%d, %c) = %d\n", state, alphabet[symbol_idx], next_state);
                }
            }
        }
    }
}


int main() {
    
    int new_transition_table[MAX_STATES][MAX_SYMBOLS][MAX_STATES];
    int new_final_state_flags[MAX_STATES];

    printf("=== NFA Epsilon Removal Tool ===\n\n");
    
    readNFA();                          
    computeEClosure();                  
    computeNewTransitions(new_transition_table);  
    computeNewFinalStates(new_final_state_flags); 
    displayNFA(new_transition_table, new_final_state_flags); 

    return 0;
}