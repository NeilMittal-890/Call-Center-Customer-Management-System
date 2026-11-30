#include <stdio.h>
#include <string.h>

#define MAX 50
#define AGENTS 5

typedef struct {
    int id;
    char name[30];
    char phone[15];
    char issue[60];
} Customer;

Customer normalQueue[MAX];
int qFront = -1, qRear = -1;

Customer priorityDeque[MAX];
int dFront = -1, dRear = -1;

int agents[AGENTS] = {101, 102, 103, 104, 105};
int aFront = 0, aRear = AGENTS - 1, agentCount = AGENTS;

int nextId = 1;
int completedCount = 0;

Customer inputCustomer(void) {
    Customer c;
    c.id = nextId++;

    printf("Enter customer name : ");
    scanf(" %29[^\n]", c.name);

    printf("Enter phone number  : ");
    scanf(" %14s", c.phone);

    printf("Enter issue         : ");
    scanf(" %59[^\n]", c.issue);

    return c;
}

void enqueueNormal(Customer c) {
    if (qRear == MAX - 1) {
        printf("Normal queue is full!\n");
        nextId--;
        return;
    }

    if (qFront == -1)
        qFront = 0;

    normalQueue[++qRear] = c;
    printf("Normal call #%d added to queue.\n", c.id);
}

Customer dequeueNormal(void) {
    Customer c = normalQueue[qFront++];

    if (qFront > qRear)
        qFront = qRear = -1;

    return c;
}

int isDequeFull(void) {
    return (dFront == 0 && dRear == MAX - 1) || (dFront == dRear + 1);
}

void insertFrontDeque(Customer c) {
    if (isDequeFull()) {
        printf("Priority deque is full!\n");
        nextId--;
        return;
    }

    if (dFront == -1)
        dFront = dRear = 0;
    else if (dFront == 0)
        dFront = MAX - 1;
    else
        dFront--;

    priorityDeque[dFront] = c;
    printf("VIP call #%d added to priority deque.\n", c.id);
}

void insertRearDeque(Customer c) {
    if (isDequeFull()) {
        printf("Priority deque is full!\n");
        nextId--;
        return;
    }

    if (dFront == -1)
        dFront = dRear = 0;
    else
        dRear = (dRear + 1) % MAX;

    priorityDeque[dRear] = c;
    printf("Priority call #%d added to priority deque.\n", c.id);
}

Customer deleteFrontDeque(void) {
    Customer c = priorityDeque[dFront];

    if (dFront == dRear)
        dFront = dRear = -1;
    else
        dFront = (dFront + 1) % MAX;

    return c;
}

void cancelLastPriority(void) {
    if (dFront == -1) {
        printf("No priority calls to cancel.\n");
        return;
    }

    Customer c = priorityDeque[dRear];

    if (dFront == dRear)
        dFront = dRear = -1;
    else if (dRear == 0)
        dRear = MAX - 1;
    else
        dRear--;

    printf("Cancelled last priority call #%d (%s).\n", c.id, c.name);
}

int assignAgent(void) {
    if (agentCount == 0)
        return -1;

    int agentId = agents[aFront];
    aFront = (aFront + 1) % AGENTS;
    agentCount--;

    return agentId;
}

void releaseAgent(int agentId) {
    if (agentCount == AGENTS)
        return;

    aRear = (aRear + 1) % AGENTS;
    agents[aRear] = agentId;
    agentCount++;
}

void handleNextCall(void) {
    if (dFront == -1 && qFront == -1) {
        printf("No pending calls right now.\n");
        return;
    }

    int agentId = assignAgent();

    if (agentId == -1) {
        printf("No agents available!\n");
        return;
    }

    Customer c;
    const char *type;

    if (dFront != -1) {
        c = deleteFrontDeque();
        type = "Priority";
    } else {
        c = dequeueNormal();
        type = "Normal";
    }

    printf("\n--- CALL CONNECTED ---\n");
    printf("Customer ID   : %d\n", c.id);
    printf("Name          : %s\n", c.name);
    printf("Phone         : %s\n", c.phone);
    printf("Issue         : %s\n", c.issue);
    printf("Assigned Agent: Agent %d\n", agentId);
    printf("Call resolved!\n");

    completedCount++;
    releaseAgent(agentId);
}

void displayPendingCalls(void) {
    printf("\n--- PRIORITY CALLS ---\n");

    if (dFront == -1) {
        printf("None\n");
    } else {
        int i = dFront;

        while (1) {
            printf("ID: %d | %s | %s | Issue: %s\n",
                   priorityDeque[i].id,
                   priorityDeque[i].name,
                   priorityDeque[i].phone,
                   priorityDeque[i].issue);

            if (i == dRear)
                break;

            i = (i + 1) % MAX;
        }
    }

    printf("\n--- NORMAL CALLS ---\n");

    if (qFront == -1) {
        printf("None\n");
    } else {
        for (int i = qFront; i <= qRear; i++) {
            printf("ID: %d | %s | %s | Issue: %s\n",
                   normalQueue[i].id,
                   normalQueue[i].name,
                   normalQueue[i].phone,
                   normalQueue[i].issue);
        }
    }

    printf("\nTotal Calls Resolved: %d\n", completedCount);
}

void displayAgents(void) {
    printf("\n--- AGENT ROTATION ORDER ---\n");

    int i = aFront;

    for (int c = 0; c < agentCount; c++) {
        printf("Agent %d%s\n", agents[i], (c == 0) ? " (Next)" : "");
        i = (i + 1) % AGENTS;
    }
}

int main(void) {
    int choice;

    while (1) {
        printf("\n=== CALL CENTER CUSTOMER MANAGEMENT SYSTEM ===\n");
        printf("1. Register Normal Call\n");
        printf("2. Register Urgent VIP Call\n");
        printf("3. Register Priority Call\n");
        printf("4. Handle Next Call\n");
        printf("5. Cancel Last Priority Call\n");
        printf("6. View Pending Calls & Stats\n");
        printf("7. View Agent Rotation Order\n");
        printf("8. Exit\n");

        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("Please enter a valid number.\n");
            continue;
        }

        switch (choice) {
            case 1:
                enqueueNormal(inputCustomer());
                break;

            case 2:
                insertFrontDeque(inputCustomer());
                break;

            case 3:
                insertRearDeque(inputCustomer());
                break;

            case 4:
                handleNextCall();
                break;

            case 5:
                cancelLastPriority();
                break;

            case 6:
                displayPendingCalls();
                break;

            case 7:
                displayAgents();
                break;

            case 8:
                printf("Exiting Call Center System. Goodbye!\n");
                return 0;

            default:
                printf("Invalid choice! Pick 1-8.\n");
        }
    }
}
