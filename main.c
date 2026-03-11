#include <stdio.h>
#include <string.h>
#include "parser.h"

int main() {
    char command[200];

    printf("=================================\n");
    printf("      Welcome to FlightQL\n");
    printf("=================================\n");

    while (1) {
        printf("\nFlightQL> ");
        fgets(command, sizeof(command), stdin);

        command[strcspn(command, "\n")] = 0;

        if (strcmp(command, "EXIT") == 0) {
            printf("Shutting down FlightQL...\n");
            break;
        }

        processCommand(command);
    }

    return 0;
}
