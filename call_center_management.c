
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

void assignCustomers();

int containsAny(char s[], char *words[], int n) {
    for (int i = 0; i < n; i++) {
        if (strstr(s, words[i]))
            return 1;
    }

    return 0;
}

int isPriority(char q[]) {
    char s[150];
    int score = 0;

    strcpy(s, q);

    for (int i = 0; s[i]; i++)
        s[i] = tolower((unsigned char)s[i]);

    char *security[] = {
        "hacked", "unauthorized", "stolen",
        "accessed my account", "someone accessed",
        "account compromised", "account taken over",
        "security breach", "identity theft"
    };

    char *financial[] = {
        "fraud", "money missing", "money lost",
        "wrong transaction", "unauthorized payment",
        "money stolen", "duplicate payment",
        "money deducted", "payment fraud"
    };

    char *service[] = {
        "emergency", "completely down",
        "service down", "not working",
        "no internet", "total failure",
        "system crashed", "service stopped"
    };

    char *access[] = {
        "cannot access", "unable to login",
        "account blocked", "login problem",
        "forgot password", "cannot login"
    };

    if (containsAny(s, security, 9))
        score += 3;

    if (containsAny(s, financial, 9))
        score += 3;

    if (containsAny(s, service, 8))
        score += 2;

    if (containsAny(s, access, 6))
        score += 1;

    return score >= 2;
}

void normalInsert(int id) {
    if (rear < MAX - 1)
        normalQ[++rear] = id;
}

int normalDelete() {
    if (front > rear)
        return -1;

    int id = normalQ[front++];

    if (front > rear) {
        front = 0;
        rear = -1;
    }

    return id;
}

void dequeInsert(int id, int critical) {
    if (df == -1) {
        df = dr = 0;
    }
    else if (critical) {
        df = (df - 1 + MAX) % MAX;
    }
    else {
        dr = (dr + 1) % MAX;
    }

    priorityD[critical ? df : dr] = id;
}

int dequeDelete() {
    if (df == -1)
        return -1;

    int id = priorityD[df];

    if (df == dr) {
        df = dr = -1;
    }
    else {
        df = (df + 1) % MAX;
    }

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

void assignCustomers() {
    while (1) {
        int id = -1, emp = -1;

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

        printf("\nAutomatic Assignment:");
        printf("\nCustomer: %s", c[id].name);

        printf("\nEmployee: %s",
            c[id].priority ?
            priorityNames[emp - 1] :
            normalNames[emp - 1]);

        printf("\nCategory: %s\n",
            c[id].priority ? "PRIORITY" : "NORMAL");
    }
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

        char *criticalWords[] = {
            "emergency", "fraud", "hacked",
            "account stolen", "money missing",
            "money stolen", "unauthorized payment",
            "account compromised", "security breach"
        };

        if (containsAny(s, criticalWords, 9))
            dequeInsert(total, 1);
        else
            dequeInsert(total, 0);
    }
    else {
        normalInsert(total);
    }

    total++;

    printf("\nQuery submitted successfully!");
    printf("\nYour Customer ID is: %d\n", x.id);

    assignCustomers();

    if (c[total - 1].employee != 0)
        printf("\nYour query has been assigned successfully.\n");
    else
        printf("\nAll employees are busy. Your query is in the waiting queue.\n");

    printf("Our support team will contact you soon.\n");
}

void checkStatus() {
    int id;

    printf("\nEnter Customer ID: ");
    scanf("%d", &id);

    if (id < 1 || id > total) {
        printf("\nInvalid Customer ID!\n");
        return;
    }

    printf("\nCustomer Name: %s\n", c[id - 1].name);

    printf("Category: %s\n",
        c[id - 1].priority ? "PRIORITY" : "NORMAL");

    printf("Status: %s\n", c[id - 1].status);

    printf("Employee: %s\n",
        c[id - 1].employee == 0 ? "Not Assigned" :
        c[id - 1].priority ?
        priorityNames[c[id - 1].employee - 1] :
        normalNames[c[id - 1].employee - 1]);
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
            printf("\nInvalid choice!\n");

    } while (ch != 3);
}

void deleteCustomer(int emp, int team) {
    int id, found = 0;

    printf("\nEnter Customer ID to delete: ");
    scanf("%d", &id);

    for (int i = 0; i < total; i++) {
        if (c[i].id == id &&
            c[i].employee == emp &&
            c[i].priority == team &&
            strcmp(c[i].status, "Resolved") == 0) {

            strcpy(c[i].status, "Deleted");

            printf("\nCustomer record deleted successfully!\n");

            found = 1;
            break;
        }
    }

    if (!found)
        printf("\nCustomer not found or query is not resolved or not assigned to you.\n");
}

void employeeLogin() {
    char id[10];
    int team, emp;

    printf("\nEnter Employee ID (P1/P2/P3/N1/N2/N3): ");
    scanf("%9s", id);

    id[0] = toupper((unsigned char)id[0]);

    if (id[0] == 'P' &&
        id[1] >= '1' && id[1] <= '3' &&
        id[2] == '\0') {

        team = 1;
        emp = id[1] - '0';
    }
    else if (id[0] == 'N' &&
             id[1] >= '1' && id[1] <= '3' &&
             id[2] == '\0') {

        team = 0;
        emp = id[1] - '0';
    }
    else {
        printf("\nInvalid Employee ID!\n");
        return;
    }

    while (1) {
        printf("\n===== EMPLOYEE DASHBOARD =====\n");
        printf("Employee: %s\n", id);
        printf("1. View My Assigned Customers\n");
        printf("2. Mark Query Resolved\n");
        printf("3. Delete Resolved Customer\n");
        printf("4. Logout\n");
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

                    printf("Category: %s\n",
                        team ? "PRIORITY" : "NORMAL");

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

                    assignCustomers();

                    break;
                }
            }

            if (!found)
                printf("\nCustomer not found or not assigned to you.\n");
        }

        else if (ch == 3) {
            deleteCustomer(emp, team);
        }

        else if (ch == 4) {
            printf("\nEmployee logged out successfully.\n");
            break;
        }

        else {
            printf("\nInvalid choice!\n");
        }
    }
}

void employeePortal() {
    int ch;

    do {
        printf("\n===== EMPLOYEE PORTAL =====\n");
        printf("1. Employee Login\n");
        printf("2. Back\n");
        printf("Enter choice: ");

        scanf("%d", &ch);

        if (ch == 1)
            employeeLogin();

        else if (ch != 2)
            printf("\nInvalid choice!\n");

    } while (ch != 2);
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
