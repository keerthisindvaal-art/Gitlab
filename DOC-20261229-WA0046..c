#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUEUE 100
#define MAX_NAME 50

typedef struct Patient {
    int id, age, waiting;
    char name[MAX_NAME], disease[MAX_NAME];
    struct Patient *next;
} Patient;

typedef struct {
    int id[MAX_QUEUE];
    int front, count;
} Queue;

Patient *head = NULL;
Queue emergencyQ, normalQ;

int enqueue(Queue *q, int id) {
    if (q->count == MAX_QUEUE) return 0;
    q->id[(q->front + q->count) % MAX_QUEUE] = id;
    q->count++;
    return 1;
}

int dequeue(Queue *q) {
    int id;
    if (q->count == 0) return -1;
    id = q->id[q->front];
    q->front = (q->front + 1) % MAX_QUEUE;
    q->count--;
    return id;
}

Patient *findPatient(int id) {
    Patient *p = head;
    while (p != NULL && p->id != id) p = p->next;
    return p;
}

int readLine(const char *prompt, char *text) {
    int ch;
    printf("%s", prompt);
    if (fgets(text, MAX_NAME, stdin) == NULL) return 0;
    if (strchr(text, '\n') == NULL)
        while ((ch = getchar()) != '\n' && ch != EOF) {}
    text[strcspn(text, "\n")] = '\0';
    return text[0] != '\0';
}

int readNumber(const char *prompt) {
    char text[MAX_NAME], extra;
    int n;
    if (!readLine(prompt, text)) return -1;
    if (sscanf(text, "%d %c", &n, &extra) != 1) return -1;
    return n;
}

void registerPatient(void) {
    Patient *p;
    int id = readNumber("Patient ID: ");
    if (id <= 0 || findPatient(id) != NULL) {
        printf("Invalid or duplicate ID.\n");
        return;
    }
    p = malloc(sizeof(Patient));
    if (p == NULL) { printf("Memory not available.\n"); return; }
    p->id = id;
    p->waiting = 0;
    if (!readLine("Name: ", p->name) ||
        (p->age = readNumber("Age: ")) < 0 || p->age > 130 ||
        !readLine("Disease: ", p->disease)) {
        printf("Invalid details. Patient not registered.\n");
        free(p);
        return;
    }
    p->next = head;
    head = p;
    printf("Patient registered.\n");
}

void searchPatient(void) {
    Patient *p = findPatient(readNumber("Patient ID: "));
    if (p == NULL) printf("Patient not found.\n");
    else printf("ID %d | %s | Age %d | %s\n",
                p->id, p->name, p->age, p->disease);
}

void addToQueue(void) {
    int type;
    Patient *p = findPatient(readNumber("Patient ID: "));
    if (p == NULL) { printf("Patient not found.\n"); return; }
    if (p->waiting) { printf("Patient is already waiting.\n"); return; }
    type = readNumber("1. Emergency  2. Normal: ");
    if (type != 1 && type != 2) { printf("Invalid type.\n"); return; }
    if (!enqueue(type == 1 ? &emergencyQ : &normalQ, p->id)) {
        printf("Queue is full.\n");
        return;
    }
    p->waiting = 1;
    printf("%s added to the queue.\n", p->name);
}

void callNext(void) {
    Patient *p;
    int id = dequeue(&emergencyQ);
    if (id == -1) id = dequeue(&normalQ);
    if (id == -1) { printf("No patients waiting.\n"); return; }
    p = findPatient(id);
    p->waiting = 0;
    printf("Now consulting: %s (ID %d)\n", p->name, p->id);
}

void displayPatients(void) {
    Patient *p;
    if (head == NULL) { printf("No patient records.\n"); return; }
    for (p = head; p != NULL; p = p->next)
        printf("ID %d | %s | Age %d | %s%s\n", p->id, p->name, p->age,
               p->disease, p->waiting ? " | Waiting" : "");
}

void dischargePatient(void) {
    int id = readNumber("Patient ID: ");
    Patient **link = &head, *p;
    while (*link != NULL && (*link)->id != id) link = &(*link)->next;
    if (*link == NULL) { printf("Patient not found.\n"); return; }
    p = *link;
    if (p->waiting) {
        printf("Patient is waiting. Consult before discharge.\n");
        return;
    }
    *link = p->next;
    printf("%s discharged.\n", p->name);
    free(p);
}

int main(void) {
    int choice;
    do {
        printf("\n===== HOSPITAL PATIENT MANAGEMENT =====\n");
        printf("1. Register Patient\n2. Search Patient\n");
        printf("3. Add to Consultation Queue\n4. Call Next Patient\n");
        printf("5. Display Patients\n6. Discharge Patient\n7. Exit\n");
        choice = readNumber("Enter your choice: ");
        if (feof(stdin)) break;
        switch (choice) {
            case 1: registerPatient(); break;
            case 2: searchPatient(); break;
            case 3: addToQueue(); break;
            case 4: callNext(); break;
            case 5: displayPatients(); break;
            case 6: dischargePatient(); break;
            case 7: printf("Exiting system.\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 7);
    while (head != NULL) {
        Patient *p = head;
        head = head->next;
        free(p);
    }
    return 0;
}
