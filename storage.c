#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "storage.h"

#include <ctype.h>

void trim(char *str) {
    char *start = str;

    while (isspace((unsigned char)*start))
        start++;

    if (start != str)
        memmove(str, start, strlen(start) + 1);

    char *end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end))
        end--;

    *(end + 1) = '\0';
}

void createTableWithSchema(char *tableName, char *columns) {

    char filename[100];
    sprintf(filename, "data/%s.tbl", tableName);

    FILE *file = fopen(filename, "w");

    if (file == NULL) {
        printf("Error creating table.\n");
        return;
    }

    fprintf(file, "#SCHEMA:%s\n", columns);

    printf("Table '%s' created with schema.\n", tableName);
    fclose(file);
}

void insertRecord(char *tableName, char *record) {

    char filename[100];
    sprintf(filename, "data/%s.tbl", tableName);

    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        printf("Table does not exist.\n");
        return;
    }

    char newId[20];
    sscanf(record, "%[^,]", newId);

    char line[500];
    char existingId[20];

    // Skip schema line
    fgets(line, sizeof(line), file);

    while (fgets(line, sizeof(line), file)) {
        sscanf(line, "%[^,]", existingId);
        if (strcmp(existingId, newId) == 0) {
            printf("Error: Duplicate ID not allowed.\n");
            fclose(file);
            return;
        }
    }

    fclose(file);

    file = fopen(filename, "a");
    fprintf(file, "%s\n", record);
    fclose(file);

    printf("Record inserted successfully.\n");
}

void fetchRecords(char *tableName) {

    char filename[100];
    sprintf(filename, "data/%s.tbl", tableName);

    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        printf("Table does not exist.\n");
        return;
    }

    char line[500];

    // Read schema line
    if (fgets(line, sizeof(line), file) == NULL) {
        printf("Empty table.\n");
        fclose(file);
        return;
    }

    char *schema = strchr(line, ':');
    if (!schema) {
        printf("Invalid schema.\n");
        fclose(file);
        return;
    }

    schema++;

    // Print header dynamically
    char schemaCopy[500];
    strcpy(schemaCopy, schema);

    char *token = strtok(schemaCopy, ",\n");

    while (token != NULL) {
        printf("%-15s", token);
        token = strtok(NULL, ",\n");
    }

    printf("\n------------------------------------------------------------\n");

    // Print records dynamically
    while (fgets(line, sizeof(line), file)) {

        char recordCopy[500];
        strcpy(recordCopy, line);

        char *value = strtok(recordCopy, ",\n");

        while (value != NULL) {
            printf("%-15s", value);
            value = strtok(NULL, ",\n");
        }

        printf("\n");
    }

    fclose(file);
}

void fetchWithCondition(char *tableName, char *column, char *value) {

    char filename[100];
    sprintf(filename, "data/%s.tbl", tableName);

    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        printf("Table does not exist.\n");
        return;
    }

    char line[500];

    if (fgets(line, sizeof(line), file) == NULL) {
        fclose(file);
        return;
    }

    char *schema = strchr(line, ':');
    if (!schema) {
        fclose(file);
        return;
    }

    schema++;

    char schemaCopy[500];
    strcpy(schemaCopy, schema);

    char *headers[50];
    int colIndex = -1;
    int index = 0;

    trim(column);
    trim(value);

    char *token = strtok(schemaCopy, ",\n");

    while (token != NULL) {

        trim(token);

        headers[index] = token;

        if (strcmp(token, column) == 0)
            colIndex = index;

        index++;
        token = strtok(NULL, ",\n");
    }

    if (colIndex == -1) {
        printf("Invalid column name.\n");
        fclose(file);
        return;
    }

    printf("\n");
    for (int i = 0; i < index; i++)
        printf("%-15s", headers[i]);

    printf("\n------------------------------------------------------------\n");

    while (fgets(line, sizeof(line), file)) {

        char recordCopy[500];
        strcpy(recordCopy, line);

        char *values[50];
        int vIndex = 0;

        char *val = strtok(recordCopy, ",\n");
        while (val != NULL) {
            trim(val);
            values[vIndex++] = val;
            val = strtok(NULL, ",\n");
        }

        if (strcmp(values[colIndex], value) == 0) {

            for (int i = 0; i < vIndex; i++)
                printf("%-15s", values[i]);

            printf("\n");
        }
    }

    fclose(file);
}


void deleteRecord(char *tableName, char *idToDelete) {

    char filename[100], tempFile[100];
    sprintf(filename, "data/%s.tbl", tableName);
    sprintf(tempFile, "data/temp.tbl");

    FILE *file = fopen(filename, "r");
    FILE *temp = fopen(tempFile, "w");

    if (file == NULL) {
        printf("Table does not exist.\n");
        return;
    }

    char line[500];
    int found = 0;

    // Copy schema line first
    fgets(line, sizeof(line), file);
    fputs(line, temp);

    while (fgets(line, sizeof(line), file)) {

        char id[20];
        sscanf(line, "%[^,]", id);

        if (strcmp(id, idToDelete) != 0) {
            fputs(line, temp);
        } else {
            found = 1;
        }
    }

    fclose(file);
    fclose(temp);

    remove(filename);
    rename(tempFile, filename);

    if (found)
        printf("Record deleted successfully.\n");
    else
        printf("Record not found.\n");
}

void updateRecord(char *tableName, char *idToUpdate,
                  char *column, char *newValue) {

    char filename[100], tempFile[100];
    sprintf(filename, "data/%s.tbl", tableName);
    sprintf(tempFile, "data/temp.tbl");

    FILE *file = fopen(filename, "r");
    FILE *temp = fopen(tempFile, "w");

    if (file == NULL) {
        printf("Table does not exist.\n");
        return;
    }

    char line[500];
    int found = 0;

    // Copy schema line first
    fgets(line, sizeof(line), file);
    fputs(line, temp);

    while (fgets(line, sizeof(line), file)) {

        char id[50], col2[50], col3[50], col4[50];

        sscanf(line, "%[^,],%[^,],%[^,],%s",
               id, col2, col3, col4);

        if (strcmp(id, idToUpdate) == 0) {

            if (strcmp(column, "source") == 0)
                strcpy(col2, newValue);
            else if (strcmp(column, "destination") == 0)
                strcpy(col3, newValue);
            else if (strcmp(column, "time") == 0)
                strcpy(col4, newValue);
            else {
                printf("Invalid column name.\n");
                fclose(file);
                fclose(temp);
                return;
            }

            fprintf(temp, "%s,%s,%s,%s\n",
                    id, col2, col3, col4);
            found = 1;
        }
        else {
            fputs(line, temp);
        }
    }

    fclose(file);
    fclose(temp);

    remove(filename);
    rename(tempFile, filename);

    if (found)
        printf("Record updated successfully.\n");
    else
        printf("Record not found.\n");
}

int getColumnCount(char *tableName) {

    char filename[100];
    sprintf(filename, "data/%s.tbl", tableName);

    FILE *file = fopen(filename, "r");

    if (file == NULL)
        return -1;

    char line[500];
    fgets(line, sizeof(line), file);

    fclose(file);

    char *schema = strchr(line, ':');
    if (!schema)
        return -1;

    schema++;

    int count = 1;

    for (int i = 0; schema[i] != '\0'; i++) {
        if (schema[i] == ',')
            count++;
    }

    return count;
}

int getNextBookingNumber() {

    FILE *file = fopen("data/bookings.tbl", "r");

    if (file == NULL)
        return 1001;

    char line[500];
    int max = 1000;

    // Skip schema line
    fgets(line, sizeof(line), file);

    while (fgets(line, sizeof(line), file)) {

        char id[20];
        sscanf(line, "%[^,]", id);

        if (id[0] == 'B') {
            int num = atoi(id + 1);
            if (num > max)
                max = num;
        }
    }

    fclose(file);

    return max + 1;
}

int passengerExists(char *passenger_id) {

    FILE *file = fopen("data/passengers.tbl", "r");
    if (file == NULL)
        return 0;

    char line[500];
    char id[20];

    fgets(line, sizeof(line), file); // skip schema

    while (fgets(line, sizeof(line), file)) {

        sscanf(line, "%[^,]", id);

        if (strcmp(id, passenger_id) == 0) {
            fclose(file);
            return 1;
        }
    }

    fclose(file);
    return 0;
}

int isDuplicateBooking(char *passenger_id,
                       char *flight_id,
                       char *class_type) {

    FILE *file = fopen("data/bookings.tbl", "r");
    if (file == NULL)
        return 0;

    char line[500];
    char b_id[20], p_id[20], f_id[20];
    char cls[20], status[20];
    int price;

    // Skip schema
    fgets(line, sizeof(line), file);

    while (fgets(line, sizeof(line), file)) {

        sscanf(line,
               "%[^,],%[^,],%[^,],%[^,],%d,%[^,\n]",
               b_id, p_id, f_id, cls, &price, status);

        if (strcmp(p_id, passenger_id) == 0 &&
            strcmp(f_id, flight_id) == 0 &&
            strcmp(cls, class_type) == 0 &&
            strcmp(status, "confirmed") == 0) {

            fclose(file);
            return 1;
        }
    }

    fclose(file);
    return 0;
}


void bookTicket(char *passenger_id,
                char *flight_id,
                char *class_type) {

    // 1️⃣ Passenger validation
    if (!passengerExists(passenger_id)) {
        printf("Passenger ID not found.\n");
        return;
    }

    FILE *file = fopen("data/flights.tbl", "r");
    if (file == NULL) {
        printf("Flights table not found.\n");
        return;
    }

    FILE *temp = fopen("data/temp.tbl", "w");

    char line[500];
    char id[20], source[50], dest[50], time[20];
    int eco_seats, bus_seats;
    int eco_price, bus_price;

    int found = 0;

    // Copy schema
    fgets(line, sizeof(line), file);
    fputs(line, temp);

    while (fgets(line, sizeof(line), file)) {

        sscanf(line,
               "%[^,],%[^,],%[^,],%[^,],%d,%d,%d,%d",
               id, source, dest, time,
               &eco_seats, &bus_seats,
               &eco_price, &bus_price);

        if (strcmp(id, flight_id) == 0) {

            found = 1;

            // 2️⃣ Class validation
            if (strcmp(class_type, "economy") != 0 &&
                strcmp(class_type, "business") != 0) {

                printf("Invalid class type.\n");
                fclose(file);
                fclose(temp);
                remove("data/temp.tbl");
                return;
            }

            // 3️⃣ Duplicate check (after class validation)
           // 3️⃣ Duplicate check (after class validation)
if (isDuplicateBooking(passenger_id,
                       flight_id,
                       class_type)) {

    printf("Duplicate booking not allowed.\n");
    fclose(file);
    fclose(temp);
    remove("data/temp.tbl");
    return;
}


            int price = 0;

            if (strcmp(class_type, "economy") == 0) {

                if (eco_seats <= 0) {
                    printf("No economy seats available.\n");
                    fclose(file);
                    fclose(temp);
                    remove("data/temp.tbl");
                    return;
                }

                eco_seats--;
                price = eco_price;
            }
            else { // business

                if (bus_seats <= 0) {
                    printf("No business seats available.\n");
                    fclose(file);
                    fclose(temp);
                    remove("data/temp.tbl");
                    return;
                }

                bus_seats--;
                price = bus_price;
            }

            // Write updated flight row
            fprintf(temp,
                    "%s,%s,%s,%s,%d,%d,%d,%d\n",
                    id, source, dest, time,
                    eco_seats, bus_seats,
                    eco_price, bus_price);

            // Generate booking ID
            int nextId = getNextBookingNumber();
            char booking_id[20];
            sprintf(booking_id, "B%d", nextId);

            FILE *book = fopen("data/bookings.tbl", "a");
            if (book == NULL) {
                printf("Bookings table not found.\n");
                fclose(file);
                fclose(temp);
                remove("data/temp.tbl");
                return;
            }

            fprintf(book,
                    "%s,%s,%s,%s,%d,confirmed\n",
                    booking_id,
                    passenger_id,
                    flight_id,
                    class_type,
                    price);

            fclose(book);

            printf("Booking confirmed (%s).\n", class_type);
        }
        else {
            fputs(line, temp);
        }
    }

    fclose(file);
    fclose(temp);

    remove("data/flights.tbl");
    rename("data/temp.tbl", "data/flights.tbl");

    if (!found)
        printf("Flight not found.\n");
}


void cancelTicket(char *booking_id) {

    FILE *book = fopen("data/bookings.tbl", "r");
    if (book == NULL) {
        printf("Bookings table not found.\n");
        return;
    }

    FILE *tempBook = fopen("data/temp_book.tbl", "w");

    char line[500];
    char b_id[20], passenger_id[20], flight_id[20];
    char class_type[20], status[20];
    int price;

    int found = 0;

    // Copy schema line
    fgets(line, sizeof(line), book);
    fputs(line, tempBook);

    while (fgets(line, sizeof(line), book)) {

        sscanf(line,
               "%[^,],%[^,],%[^,],%[^,],%d,%s",
               b_id, passenger_id, flight_id,
               class_type, &price, status);

        if (strcmp(b_id, booking_id) == 0) {

            found = 1;

            if (strcmp(status, "cancelled") == 0) {
                printf("Booking already cancelled.\n");
                fclose(book);
                fclose(tempBook);
                remove("data/temp_book.tbl");
                return;
            }

            // 🔥 Restore seat in flights table
            FILE *flight = fopen("data/flights.tbl", "r");
            FILE *tempFlight = fopen("data/temp_flight.tbl", "w");

            char fline[500];
            char id[20], source[50], dest[50], time[20];
            int eco_seats, bus_seats;
            int eco_price, bus_price;

            // Copy schema
            fgets(fline, sizeof(fline), flight);
            fputs(fline, tempFlight);

            while (fgets(fline, sizeof(fline), flight)) {

                sscanf(fline,
                       "%[^,],%[^,],%[^,],%[^,],%d,%d,%d,%d",
                       id, source, dest, time,
                       &eco_seats, &bus_seats,
                       &eco_price, &bus_price);

                if (strcmp(id, flight_id) == 0) {

                    if (strcmp(class_type, "economy") == 0)
                        eco_seats++;
                    else if (strcmp(class_type, "business") == 0)
                        bus_seats++;
                }

                fprintf(tempFlight,
                        "%s,%s,%s,%s,%d,%d,%d,%d\n",
                        id, source, dest, time,
                        eco_seats, bus_seats,
                        eco_price, bus_price);
            }

            fclose(flight);
            fclose(tempFlight);

            remove("data/flights.tbl");
            rename("data/temp_flight.tbl", "data/flights.tbl");

            // Update booking status
            fprintf(tempBook,
                    "%s,%s,%s,%s,%d,cancelled\n",
                    b_id, passenger_id,
                    flight_id, class_type,
                    price);

            printf("Booking %s cancelled successfully.\n", booking_id);
        }
        else {
            fputs(line, tempBook);
        }
    }

    fclose(book);
    fclose(tempBook);

    remove("data/bookings.tbl");
    rename("data/temp_book.tbl", "data/bookings.tbl");

    if (!found)
        printf("Booking ID not found.\n");
}

void showPassengerHistory(char *passenger_id) {

    FILE *file = fopen("data/bookings.tbl", "r");
    if (file == NULL) {
        printf("Bookings table not found.\n");
        return;
    }

    char line[500];
    char b_id[20], p_id[20], f_id[20];
    char class_type[20], status[20];
    int price;

    int found = 0;

    // Print header
    fgets(line, sizeof(line), file);
    printf("Booking History for Passenger %s\n", passenger_id);
    printf("------------------------------------------------------------\n");
    printf("%-12s %-12s %-12s %-12s %-10s %-10s\n",
           "booking_id", "passenger", "flight",
           "class", "price", "status");
    printf("------------------------------------------------------------\n");

    while (fgets(line, sizeof(line), file)) {

        sscanf(line,
               "%[^,],%[^,],%[^,],%[^,],%d,%s",
               b_id, p_id, f_id,
               class_type, &price, status);

        if (strcmp(p_id, passenger_id) == 0) {

            printf("%-12s %-12s %-12s %-12s %-10d %-10s\n",
                   b_id, p_id, f_id,
                   class_type, price, status);

            found = 1;
        }
    }

    if (!found)
        printf("No bookings found for this passenger.\n");

    fclose(file);
}

void searchFlights(char *sourceInput, char *destInput) {

    FILE *file = fopen("data/flights.tbl", "r");
    if (file == NULL) {
        printf("Flights table not found.\n");
        return;
    }

    char line[500];
    char id[20], source[50], dest[50], time[20];
    int eco_seats, bus_seats;
    int eco_price, bus_price;

    int found = 0;

    // Print header
    fgets(line, sizeof(line), file);
    printf("Matching Flights:\n");
    printf("------------------------------------------------------------\n");
    printf("%-8s %-10s %-12s %-8s %-6s %-6s\n",
           "ID", "Source", "Destination",
           "Time", "Eco", "Bus");
    printf("------------------------------------------------------------\n");

    while (fgets(line, sizeof(line), file)) {

        sscanf(line,
               "%[^,],%[^,],%[^,],%[^,],%d,%d,%d,%d",
               id, source, dest, time,
               &eco_seats, &bus_seats,
               &eco_price, &bus_price);

        if (strcmp(source, sourceInput) == 0 &&
            strcmp(dest, destInput) == 0 &&
            (eco_seats > 0 || bus_seats > 0)) {

            printf("%-8s %-10s %-12s %-8s %-6d %-6d\n",
                   id, source, dest,
                   time, eco_seats, bus_seats);

            found = 1;
        }
    }

    if (!found)
        printf("No matching flights found.\n");

    fclose(file);
}

void fetchWithTwoConditions(char *tableName,
                            char *col1, char *val1,
                            char *col2, char *val2) {

    char filename[100];
    sprintf(filename, "data/%s.tbl", tableName);

    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        printf("Table does not exist.\n");
        return;
    }

    char line[500];

    if (fgets(line, sizeof(line), file) == NULL) {
        fclose(file);
        return;
    }

    char *schema = strchr(line, ':');
    if (!schema) {
        fclose(file);
        return;
    }

    schema++;

    char headersCopy[500];
    strcpy(headersCopy, schema);

    char *headers[50];
    int index = 0;
    int colIndex1 = -1, colIndex2 = -1;

    trim(col1);
    trim(val1);
    trim(col2);
    trim(val2);

    char *token = strtok(headersCopy, ",\n");

    while (token != NULL) {

        trim(token);

        headers[index] = token;

        if (strcmp(token, col1) == 0)
            colIndex1 = index;

        if (strcmp(token, col2) == 0)
            colIndex2 = index;

        index++;
        token = strtok(NULL, ",\n");
    }

    if (colIndex1 == -1 || colIndex2 == -1) {
        printf("Invalid column name.\n");
        fclose(file);
        return;
    }

    printf("\n");
    for (int i = 0; i < index; i++)
        printf("%-15s", headers[i]);

    printf("\n------------------------------------------------------------\n");

    while (fgets(line, sizeof(line), file)) {

        char recordCopy[500];
        strcpy(recordCopy, line);

        char *values[50];
        int vIndex = 0;

        char *val = strtok(recordCopy, ",\n");
        while (val != NULL) {
            trim(val);
            values[vIndex++] = val;
            val = strtok(NULL, ",\n");
        }

        if (strcmp(values[colIndex1], val1) == 0 &&
            strcmp(values[colIndex2], val2) == 0) {

            for (int i = 0; i < vIndex; i++)
                printf("%-15s", values[i]);

            printf("\n");
        }
    }

    fclose(file);
}


