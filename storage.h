#ifndef STORAGE_H
#define STORAGE_H
void trim(char *str);

void createTableWithSchema(char *tableName, char *columns);
void insertRecord(char *tableName, char *record);

void fetchRecords(char *tableName);
void fetchWithCondition(char *tableName, char *column, char *value);

void deleteRecord(char *tableName, char *id);
void updateRecord(char *tableName, char *id,
                  char *column, char *newValue);

int getColumnCount(char *tableName);   // 🔥 Add this

void bookTicket(char *passenger_id,
                char *flight_id,
                char *class_type);
void cancelTicket(char *booking_id);

void showPassengerHistory(char *passenger_id);

void searchFlights(char *sourceInput, char *destInput);

void fetchWithTwoConditions(char *tableName,
                            char *col1, char *val1,
                            char *col2, char *val2);

#endif
