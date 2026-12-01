
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 50
#define TEAM 3

typedef struct {
    int id;
    char name[40], phone[20], query[150];
    int priority, employee;
    char status[20];
} Customer;

Customer c[MAX];
int total = 0;

int normalQ[MAX], front = 0, rear = -1;
int priorityD[MAX], df = -1, dr = -1;

int normalE[TEAM] = {1, 2, 3};
int priorityE[TEAM] = {1, 2, 3};

int nf = 0, nr = 2, nc = 3;
int pf = 0, pr = 2, pc = 3;

char *normalNames[] = {"N1", "N2", "N3"};
char *priorityNames[] = {"P1", "P2", "P3"};

int isPriority(char q[]) {
    char s[150];
    strcpy(s, q);

    for (int i = 0; s[i]; i++)
        s[i] = tolower((unsigned char)s[i]);

    char *words[] = {
        "emergency", "fraud", "hacked",
        "blocked", "account stolen",
        "completely down", "not working",
        "no internet", "service down"
    };

    for (int i = 0; i < 9; i++)
        if (strstr(s, words[i]))
            return 1;

    return 0;
}

void normalInsert(int id) {
    normalQ[++rear] = id;
}

int normalDelete() {
    if (front > rear)
        return -1;

    int id = normalQ[front++];

    if (front > rear)
        front = 0, rear = -1;

    return id;
}

void dequeInsert(int id, int critical) {
    if (df == -1)
        df = dr = 0;
    else if (critical)
        df = (df - 1 + MAX) % MAX;
    else
        dr = (dr + 1) % MAX;

    priorityD[critical ? df : dr] = id;
}

int dequeDelete() {
    if (df == -1)
        return -1;

    int id = priorityD[df];

    if (df == dr)
        df = dr = -1;
    else
        df = (df + 1) % MAX;

    return id;
}

int employeeDelete(int q[], int *f, int *count) {
    if (*count == 0)
        return -1;

    int e = q[*f];
    *f = (*f + 1) % TEAM;
    (*count)--;

    return e;
}

void employeeInsert(int q[], int *r, int *count, int e) {
    if (*count == TEAM)
        return;

    *r = (*r + 1) % TEAM;
    q[*r] = e;
    (*count)++;
}

void customerRegister() {
    if (total == MAX) {
        printf("\nCustomer limit reached!\n");
        return;
    }

    Customer x;
    x.id = total + 1;
    x.employee = 0;
    strcpy(x.status, "Waiting");

    printf("\nEnter name: ");
    scanf(" %39[^\n]", x.name);

    printf("Enter phone: ");
    scanf(" %19s", x.phone);

    printf("Enter your query: ");
    scanf(" %149[^\n]", x.query);

    x.priority = isPriority(x.query);
    c[total] = x;

    if (x.priority) {
        char s[150];
        strcpy(s, x.query);

        for (int i = 0; s[i]; i++)
            s[i] = tolower((unsigned char)s[i]);

        if (strstr(s, "emergency") ||
            strstr(s, "fraud") ||
            strstr(s, "hacked") ||
            strstr(s, "account stolen"))
            dequeInsert(total, 1);
        else
            dequeInsert(total, 0);
    } else {
        normalInsert(total);
    }

    printf("\nQuery submitted successfully!\n");
    printf("Your Customer ID is: %d\n", x.id);
    printf("Our support team will contact you soon.\n");

    total++;
}

void checkStatus() {
    int id;

    printf("\nEnter Customer ID: ");
    scanf("%d", &id);

    if (id < 1 || id > total) {
        printf("Invalid Customer ID!\n");
        return;
    }

    printf("\nName: %s\n", c[id-1].name);
    printf("Status: %s\n", c[id-1].status);
    printf("Employee: %s\n",
        c[id-1].employee == 0 ? "Not Assigned" :
        c[id-1].priority ? priorityNames[c[id-1].employee-1] :
        normalNames[c[id-1].employee-1]);
}

void customerPortal() {
    int ch;

    do {
        printf("\n===== CUSTOMER PORTAL =====\n");
        printf("1. Register New Query\n");
        printf("2. Check Query Status\n");
        printf("3. Back\n");
        printf("Enter choice: ");
        scanf("%d", &ch);

        if (ch == 1)
            customerRegister();
        else if (ch == 2)
            checkStatus();
        else if (ch != 3)
            printf("Invalid choice!\n");

    } while (ch != 3);
}

void employeeLogin() {
    char id[10];
    int team, emp;

    printf("\nEnter Employee ID (P1/P2/P3/N1/N2/N3): ");
    scanf("%9s", id);

    if (id[0] == 'P' && id[1] >= '1' && id[1] <= '3' && id[2] == '\0') {
        team = 1;
        emp = id[1] - '0';
    }
    else if (id[0] == 'N' && id[1] >= '1' && id[1] <= '3' && id[2] == '\0') {
        team = 0;
        emp = id[1] - '0';
    }
    else {
        printf("Invalid Employee ID!\n");
        return;
    }

    while (1) {
        printf("\n===== EMPLOYEE DASHBOARD =====\n");
        printf("Employee: %s\n", id);
        printf("1. View My Assigned Customers\n");
        printf("2. Mark Query Resolved\n");
        printf("3. Logout\n");
        printf("Enter choice: ");

        int ch;
        scanf("%d", &ch);

        if (ch == 1) {
            int found = 0;

            for (int i = 0; i < total; i++) {
                if (c[i].employee == emp &&
                    c[i].priority == team &&
                    strcmp(c[i].status, "Assigned") == 0) {

                    printf("\nCustomer ID: %d\n", c[i].id);
                    printf("Name: %s\n", c[i].name);
                    printf("Phone: %s\n", c[i].phone);
                    printf("Query: %s\n", c[i].query);
                    printf("Category: %s\n", team ? "PRIORITY" : "NORMAL");
                    printf("Status: %s\n", c[i].status);

                    found = 1;
                }
            }

            if (!found)
                printf("\nNo assigned customers.\n");
        }

        else if (ch == 2) {
            int cid, found = 0;

            printf("\nEnter Customer ID: ");
            scanf("%d", &cid);

            for (int i = 0; i < total; i++) {
                if (c[i].id == cid &&
                    c[i].employee == emp &&
                    c[i].priority == team &&
                    strcmp(c[i].status, "Assigned") == 0) {

                    strcpy(c[i].status, "Resolved");

                    if (team)
                        employeeInsert(priorityE, &pr, &pc, emp);
                    else
                        employeeInsert(normalE, &nr, &nc, emp);

                    printf("\nQuery resolved successfully!\n");
                    printf("Employee is now available.\n");

                    found = 1;
                    break;
                }
            }

            if (!found)
                printf("\nCustomer not found or not assigned to you.\n");
        }

        else if (ch == 3)
            break;

        else
            printf("\nInvalid choice!\n");
    }
}

void assignCustomers() {
    while (1) {
        int id, emp;

        if (df != -1 && pc > 0) {
            id = dequeDelete();
            emp = employeeDelete(priorityE, &pf, &pc);
        }
        else if (front <= rear && nc > 0) {
            id = normalDelete();
            emp = employeeDelete(normalE, &nf, &nc);
        }
        else {
            break;
        }

        if (id == -1 || emp == -1)
            break;

        c[id].employee = emp;
        strcpy(c[id].status, "Assigned");

        printf("\nCustomer %s assigned to %s.\n",
            c[id].name,
            c[id].priority ? priorityNames[emp-1] : normalNames[emp-1]);
    }
}

void employeePortal() {
    int ch;

    do {
        printf("\n===== EMPLOYEE PORTAL =====\n");
        printf("1. Employee Login\n");
        printf("2. Assign Waiting Customers\n");
        printf("3. Back\n");
        printf("Enter choice: ");
        scanf("%d", &ch);

        if (ch == 1)
            employeeLogin();
        else if (ch == 2)
            assignCustomers();
        else if (ch != 3)
            printf("Invalid choice!\n");

    } while (ch != 3);
}

int main() {
    int ch;

    do {
        printf("\n===== CALL CENTRE MANAGEMENT SYSTEM =====\n");
        printf("1. Customer Portal\n");
        printf("2. Employee Portal\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &ch);

        if (ch == 1)
            customerPortal();
        else if (ch == 2)
            employeePortal();
        else if (ch == 3)
            printf("\nThank you for using the system!\n");
        else
            printf("\nInvalid choice!\n");

    } while (ch != 3);

    return 0;
}
