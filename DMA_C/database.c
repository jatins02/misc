// Design an interactive, real-time in-memory Student Database using structures. The program must
// handle an unknown number of queries until the user types EXIT. It should support dynamic memory resizing
// when the database gets full. Implement the following 5 queries:

// INSERT <id> <name> <cgpa>

// SELECT <id> (Print student details or "Not found")

// UPDATE <id> <new_cgpa>

// DELETE <id> (Remove from memory and shift remaining records)

// COUNT (Print total number of students)


#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_STUD 690

struct Student{
    int id;
    char name[69];
    float cgpa;
};

struct Database{
    int count;
    int capacity;
    struct Student *arr;
} mainDB;

void insertRecord(int id, char name[], float cgpa, int *count, int *capacity, struct Student **arr);
void selectRecord(int id, int *count, struct Student **arr);
void deleteRecord(int id, int *count, struct Student **arr);
void updateRecord(int id, float newcg, int *count, struct Student **arr);

int main(){

    struct Database mainDB;
    mainDB.count = 0;
    mainDB.capacity = 1;
    mainDB.arr = (struct Student *)malloc(sizeof(struct Student));     // initially space for 1 students allocated

    // ask for commands
    char command[122];
    int running = 1;

    do {
        scanf(" %s", command);
        if (strcmp(command, "EXIT") == 0){
            printf("Exiting Database\n");
            running = 0;
        }

        else if (strcmp(command, "INSERT") == 0){
            // code for insert
            int id;
            char name[69];
            float cgpa;
            scanf(" %d %s %f", &id, &name, &cgpa);

            insertRecord(id, name, cgpa, &mainDB.count, &mainDB.capacity, &mainDB.arr);
        }
        else if (strcmp(command, "SELECT") == 0){
            // code for select
            int id = 0;
            scanf(" %d", &id);

            selectRecord(id, &mainDB.count, &mainDB.arr);
        }
        else if (strcmp(command, "DELETE") == 0){
            // code for delete
            int id = 0;
            scanf(" %d", &id);

            deleteRecord(id, &mainDB.count, &mainDB.arr);
        }
        else if (strcmp(command, "COUNT") == 0){
            // code for count

            printf("Total Records: %d\n", mainDB.count);
        }
        else if (strcmp(command, "UPDATE") == 0){
            // code for update
            int id = 0;
            float newcg = 0.0;
            scanf(" %d %f", &id, &newcg);

            updateRecord(id, newcg, &mainDB.count, &mainDB.arr);
        }

        else {
            printf("NOT A VALID COMMAND!\n");
        }
    }while (running);

    return 0;
}

void updateRecord(int id, float newcg, int *count, struct Student **arr){
    for (int i = 0; i < *count; i++){
        struct Student curr = *(*arr+i);
        if (curr.id == id){
            (*(*arr+i)).cgpa = newcg;
            printf("Updated ID %d to CGPA %.2f\n", curr.id, (*(*arr+i)).cgpa);
            return;
        }
    }
    printf("Not Found\n");
}

void deleteRecord(int id, int *count, struct Student **arr){
    for (int i = 0; i < *count; i++){
        struct Student curr = *(*arr+i);
        if (curr.id == id){
            // remove this record from memory, and shift the others
            for (int j = i; j < *count-1; j++){
                *(*arr+j) = *(*arr+j+1);
            }
            printf("Deleted ID %d\n", curr.id);
            (*count)--;
            return;
        }
    }
}

void selectRecord(int id, int *count, struct Student **arr){
    for (int i = 0; i < *count; i++){
        struct Student curr = *(*arr+i);
        if (curr.id == id){
            printf("Found ID: %d, Name: %s, CGPA: %.2f\n", curr.id, curr.name, curr.cgpa);
            return;
        }
    }

    printf("Not Found %d\n", id);
}

void insertRecord(int id, char name[], float cgpa, int *count, int *capacity, struct Student **arr){
    struct Student new;
    new.id = id;
    strcpy(new.name, name);
    new.cgpa = cgpa;

    struct Student *p = *arr;

    if (*capacity > *count){
        // store the new student in memory
        p[*count] = new;
    }
    else{
        // allocate more memory then store the student in location
        int newCapacity = *capacity * 2;
        struct Student *temp = (struct Student *)realloc(p, newCapacity * sizeof(struct Student));
        if (temp == NULL){
            // realloc failed
            fprintf(stderr, "Failed to allocate more memory, new studnet could not be added...\n");
            exit(1);
        }
        p = temp;
        p[*count] = new;
        *capacity = newCapacity;
    }
    printf("Inserted: %d %s %.2f\n", id, name, cgpa);
    *arr = p;
    (*count)++;
}










