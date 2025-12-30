/* team members : khaldi karima & chergui missouna*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STATES 20
#define MAX_TRANS 50
#define MAX_SYMBOLS 10

/* ---------- Data Structures ---------- */

typedef struct {
    int to;
    char symbol;   // 'e' for epsilon
} Transition;

typedef struct {
    Transition trans[MAX_TRANS];
    int count;
} State;

State nfa[MAX_STATES];
State newNFA[MAX_STATES];

int nStates, nSymbols;
char symbols[MAX_SYMBOLS];
int startState;
int finalStates[MAX_STATES];
int nFinalStates;

/* epsilon-closure matrix */
int eclosure[MAX_STATES][MAX_STATES];

/* ---------- Task 1: Read the NFA ---------- */
void readNFA() {
    int i, j, t;

    printf("Number of states: ");
    scanf("%d", &nStates);

    printf("Number of input symbols: ");
    scanf("%d", &nSymbols);

    printf("Enter symbols (excluding epsilon): ");
    for (i = 0; i < nSymbols; i++)
        scanf(" %c", &symbols[i]);

    printf("Start state: ");
    scanf("%d", &startState);

    printf("Number of final states: ");
    scanf("%d", &nFinalStates);

    printf("Final states: ");
    for (i = 0; i < nFinalStates; i++)
        scanf("%d", &finalStates[i]);

    for (i = 0; i < nStates; i++) {
        nfa[i].count = 0;
        printf("Number of transitions from state %d: ", i);
        scanf("%d", &t);

        for (j = 0; j < t; j++) {
            printf("  To state and symbol (e for epsilon): ");
            scanf("%d %c", &nfa[i].trans[j].to, &nfa[i].trans[j].symbol);
            nfa[i].count++;
        }
    }
}

/* ---------- Task 2: Compute ε-closure ---------- */
void epsilonClosure() {
    int i, j, k;
    int stack[MAX_STATES], top;

    for (i = 0; i < nStates; i++) {
        for (j = 0; j < nStates; j++)
            eclosure[i][j] = 0;

        top = 0;
        stack[top++] = i;
        eclosure[i][i] = 1;

        while (top > 0) {
            int s = stack[--top];

            for (k = 0; k < nfa[s].count; k++) {
                if (nfa[s].trans[k].symbol == 'e') {
                    int to = nfa[s].trans[k].to;
                    if (!eclosure[i][to]) {
                        eclosure[i][to] = 1;
                        stack[top++] = to;
                    }
                }
            }
        }
    }
}

/* ---------- Task 3: Compute new transitions ---------- */
void computeNewTransitions() {
    int i, j, k, s;

    for (i = 0; i < nStates; i++)
        newNFA[i].count = 0;

    for (i = 0; i < nStates; i++) {
        for (s = 0; s < nSymbols; s++) {
            char sym = symbols[s];
            int reachable[MAX_STATES] = {0};

            for (j = 0; j < nStates; j++) {
                if (eclosure[i][j]) {
                    for (k = 0; k < nfa[j].count; k++) {
                        if (nfa[j].trans[k].symbol == sym) {
                            int to = nfa[j].trans[k].to;
                            int m;
                            for (m = 0; m < nStates; m++) {
                                if (eclosure[to][m])
                                    reachable[m] = 1;
                            }
                        }
                    }
                }
            }

            for (j = 0; j < nStates; j++) {
                if (reachable[j]) {
                    newNFA[i].trans[newNFA[i].count].to = j;
                    newNFA[i].trans[newNFA[i].count].symbol = sym;
                    newNFA[i].count++;
                }
            }
        }
    }
}

/* ---------- Task 4: Compute new final states ---------- */
void computeFinalStates() {
    int newFinal[MAX_STATES] = {0};
    int i, j, k;

    for (i = 0; i < nStates; i++) {
        for (j = 0; j < nStates; j++) {
            if (eclosure[i][j]) {
                for (k = 0; k < nFinalStates; k++) {
                    if (j == finalStates[k])
                        newFinal[i] = 1;
                }
            }
        }
    }

    printf("\nNew Final States: ");
    for (i = 0; i < nStates; i++)
        if (newFinal[i])
            printf("%d ", i);
    printf("\n");
}

/* ---------- Task 5: Display the new automaton ---------- */
void displayNFA() {
    int i, j;

    printf("\nNFA without epsilon transitions:\n");
    for (i = 0; i < nStates; i++) {
        printf("State %d:\n", i);
        for (j = 0; j < newNFA[i].count; j++) {
            printf("  --%c--> %d\n",
                   newNFA[i].trans[j].symbol,
                   newNFA[i].trans[j].to);
        }
    }
}

/* ---------- Main ---------- */
int main() {
    readNFA();
    epsilonClosure();
    computeNewTransitions();
    computeFinalStates();
    displayNFA();
    return 0;
}
