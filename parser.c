#include <stdio.h>
#include <string.h>
#include "parser.h"
#include "storage.h"




void processCommand(char *command) {

    if (command == NULL || strlen(command) == 0)
        return;

    char keyword[20] = {0};

    if (sscanf(command, "%19s", keyword) != 1) {
        printf("Invalid FlightQL command.\n");
        return;
    }

    // ==========================
    // MAKE TABLE
    // ==========================
    if (strcmp(keyword, "MAKE") == 0) {

        char sub[20] = {0};
        char tableName[50] = {0};
        char columns[200] = {0};

        if (sscanf(command,
                   "%*s %19s %49s (%199[^)])",
                   sub, tableName, columns) == 3
            && strcmp(sub, "TABLE") == 0) {

            createTableWithSchema(tableName, columns);
        }
        else {
            printf("Invalid MAKE syntax.\n");
            printf("Example:\n");
            printf("MAKE TABLE flights (id,source,destination,time)\n");
        }
        return;
    }

    // ==========================
    // ADD INTO
    // ==========================
    if (strcmp(keyword, "ADD") == 0) {

        char sub[20] = {0};
        char tableName[50] = {0};
        char values[200] = {0};

        if (sscanf(command,
                   "%*s %19s %49s (%199[^)])",
                   sub, tableName, values) == 3
            && strcmp(sub, "INTO") == 0) {

            int expectedCols = getColumnCount(tableName);

            if (expectedCols <= 0) {
                printf("Table does not exist.\n");
                return;
            }

            int valueCount = 1;
            for (int i = 0; values[i] != '\0'; i++)
                if (values[i] == ',')
                    valueCount++;

            if (valueCount != expectedCols) {
                printf("Column count mismatch.\n");
                return;
            }

            insertRecord(tableName, values);
        }
        else {
            printf("Invalid ADD syntax.\n");
            printf("Example:\n");
            printf("ADD INTO flights (101,Pune,Delhi,10:30)\n");
        }
        return;
    }

    // ==========================
    // FETCH FROM
    // ==========================
    if (strcmp(keyword, "FETCH") == 0) {

        char sub[20] = {0};
        char tableName[50] = {0};
        char where[20] = {0};
        char cond1[100] = {0};
        char andWord[10] = {0};
        char cond2[100] = {0};

        int result = sscanf(command,
                            "%*s %19s %49s %19s %99s %9s %99s",
                            sub, tableName,
                            where, cond1,
                            andWord, cond2);

        if (result >= 2 && strcmp(sub, "FROM") == 0) {

            if (result == 2) {
                fetchRecords(tableName);
            }
            else if (result >= 4 && strcmp(where, "WHERE") == 0) {

                char col1[50], val1[50];
                char col2[50], val2[50];

                if (sscanf(cond1, "%49[^=]=%49s", col1, val1) == 2) {

                    if (result == 4) {
                        fetchWithCondition(tableName, col1, val1);
                    }
                    else if (result == 6 &&
                             strcmp(andWord, "AND") == 0 &&
                             sscanf(cond2, "%49[^=]=%49s", col2, val2) == 2) {

                        fetchWithTwoConditions(tableName,
                                               col1, val1,
                                               col2, val2);
                    }
                    else {
                        printf("Invalid AND syntax.\n");
                    }
                }
                else {
                    printf("Invalid WHERE condition.\n");
                }
            }
            else {
                printf("Invalid FETCH syntax.\n");
            }
        }
        else {
            printf("Invalid FETCH syntax.\n");
            printf("Example:\n");
            printf("FETCH FROM flights\n");
        }
        return;
    }

    // ==========================
    // DELETE FROM
    // ==========================
    if (strcmp(keyword, "DELETE") == 0) {

        char sub[20] = {0};
        char tableName[50] = {0};
        char id[20] = {0};

        if (sscanf(command,
                   "%*s %19s %49s %19s",
                   sub, tableName, id) == 3
            && strcmp(sub, "FROM") == 0) {

            deleteRecord(tableName, id);
        }
        else {
            printf("Invalid DELETE syntax.\n");
            printf("Example:\n");
            printf("DELETE FROM flights 101\n");
        }
        return;
    }

    // ==========================
    // UPDATE
    // ==========================
    if (strcmp(keyword, "UPDATE") == 0) {

        char tableName[50] = {0};
        char id[20] = {0};
        char column[50] = {0};
        char value[50] = {0};

        if (sscanf(command,
                   "%*s %49s %19s %49s %49s",
                   tableName, id, column, value) == 4) {

            updateRecord(tableName, id, column, value);
        }
        else {
            printf("Invalid UPDATE syntax.\n");
            printf("Example:\n");
            printf("UPDATE flights 102 time 16:00\n");
        }
        return;
    }

    // ==========================
// BOOK TICKET
// ==========================
if (strcmp(keyword, "BOOK") == 0) {

    char sub[20] = {0};
    char passenger_id[20] = {0};
    char flight_id[20] = {0};
    char class_type[20] = {0};

    if (sscanf(command,
               "%*s %19s (%19[^,],%19[^,],%19[^)])",
               sub,
               passenger_id,
               flight_id,
               class_type) == 4
        && strcmp(sub, "TICKET") == 0) {

        bookTicket(passenger_id, flight_id, class_type);
    }
    else {
        printf("Invalid BOOK syntax.\n");
        printf("Example:\n");
        printf("BOOK TICKET (1,101,economy)\n");
    }
    return;
}


   // ==========================
// CANCEL BOOKING
// ==========================
if (strcmp(keyword, "CANCEL") == 0) {

    char sub[20] = {0};
    char booking_id[20] = {0};

    if (sscanf(command,
               "%*s %19s %19s",
               sub,
               booking_id) == 2
        && strcmp(sub, "BOOKING") == 0) {

        cancelTicket(booking_id);
    }
    else {
        printf("Invalid CANCEL syntax.\n");
        printf("Example:\n");
        printf("CANCEL BOOKING B1005\n");
    }
    return;
}


   // ==========================
// SEARCH FLIGHTS
// ==========================
if (strcmp(keyword, "SEARCH") == 0) {

    char sub[20] = {0};
    char source[50] = {0};
    char destination[50] = {0};

    if (sscanf(command,
               "%*s %19s (%49[^,],%49[^)])",
               sub,
               source,
               destination) == 3
        && strcmp(sub, "FLIGHTS") == 0) {

        searchFlights(source, destination);
    }
    else {
        printf("Invalid SEARCH syntax.\n");
        printf("Example:\n");
        printf("SEARCH FLIGHTS (Pune,Delhi)\n");
    }
    return;
}


    printf("Invalid FlightQL command.\n");
}
