# Call Centre Customer Management System

## 1. Project Overview

The **Call Centre Customer Management System** is a menu-driven C application designed to manage customer queries and assign them to employees.

It uses Data Structures such as **Queue, Deque, and Circular Queue** to manage customer requests efficiently.

The system automatically identifies priority queries using predefined keywords and assigns them to available employees.

## 2. Main Features

- Customer registration with name, phone number, and query.
- Automatic classification of queries into Priority and Normal categories.
- Priority queries are handled before normal queries.
- Critical priority queries are inserted at the front of the priority deque.
- Automatic assignment of customers to available employees.
- Customer can check the current status of their query.
- Employees can view their assigned customers.
- Employees can mark queries as Resolved.
- Employees can delete their resolved customer records from the active view.
- Employee availability is managed using Circular Queues.

## 3. Data Structures Used

| Data Structure | Purpose |
|---|---|
| Queue | Stores normal customer queries in FIFO order. |
| Deque | Stores priority queries and supports insertion at both ends. |
| Circular Queue | Manages available normal and priority employees. |
| Array | Stores customer records. |

## 4. Employee Details

The system has two employee teams:

**Normal Team**
- N1
- N2
- N3

**Priority Team**
- P1
- P2
- P3

Priority queries are assigned to priority employees, while normal queries are assigned to normal employees.

## 5. Query Classification

The system uses predefined keywords and phrases to classify customer queries.

### Priority query examples

**Security-related queries**
- Hacked
- Unauthorized access
- Account compromised
- Phone kho gaya
- Mobile kho gaya
- Phone lost
- Mobile lost
- Phone chori
- SIM stolen

**Financial-related queries**
- Fraud
- Money missing
- Unauthorized payment
- Money deducted
- UPI fraud
- Paise kat gaye
- Payment scam

**Other priority examples**
- Service failure
- Account access problems

The system checks the query against predefined keyword groups and calculates a priority score.

If the score reaches the defined threshold, the query is classified as Priority. Otherwise, it is classified as Normal.

**Note:** Classification is keyword-based, not machine-learning-based. It may not correctly identify every differently worded query.

## 6. Complete System Workflow

### A. Customer Workflow

```text
             START
               |
               v
        Open Customer Portal
               |
               v
        Register New Query
               |
               v
       Enter Customer Details
       (Name, Phone, Query)
               |
               v
       Classify Customer Query
               |
          +----+----+
          |         |
          v         v
       Priority   Normal
          |         |
          v         v
       Priority    Normal
        Deque       Queue
          |         |
          +----+----+
               |
               v
      Automatically Assign
       Available Employee
               |
               v
       Customer Can Check
          Query Status
```

### B. Priority Query Workflow

```text
       Customer Submits Query
                 |
                 v
        Priority Classification
                 |
                 v
        Check Critical Keywords
                 |
          +------+------+
          |             |
          v             v
       Critical      Other Priority
          |             |
          v             v
      Insert at       Insert at
      Deque Front     Deque Rear
          |             |
          +------+------+
                 |
                 v
       Check Available P1/P2/P3
                 |
                 v
        Assign Available Employee
                 |
                 v
             Assigned
```

### C. Normal Query Workflow

```text
       Customer Submits Query
                 |
                 v
        Normal Classification
                 |
                 v
          Insert into Queue
                 |
                 v
       Check Available N1/N2/N3
                 |
                 v
        Assign Available Employee
                 |
                 v
              Assigned
```

### D. Employee Workflow

```text
          Open Employee Portal
                  |
                  v
             Employee Login
                  |
                  v
        View Assigned Customers
                  |
                  v
          Select Customer Query
                  |
                  v
          Resolve Customer Query
                  |
                  v
           Status = Resolved
                  |
                  v
       Employee Becomes Available
                  |
                  v
       Assign Waiting Customers
                  |
                  v
       Delete Resolved Customer
                  |
                  v
          Status = Deleted
```

## 7. Customer Query Status

A customer query can have the following statuses:

| Status | Meaning |
|---|---|
| Waiting | Query is waiting for an available employee. |
| Assigned | Query has been assigned to an employee. |
| Resolved | Employee has resolved the query. |
| Deleted | Employee has marked the resolved record as deleted. |

**Important:** Deletion changes the record's status to `Deleted`. It does not physically erase the record from the array. This allows the system to retain the record during the current program session.

## 8. Menu Structure

### Customer Portal
1. Register New Query
2. Check Query Status
3. Back

### Employee Portal
1. Employee Login
2. Back

### Employee Dashboard
1. View My Assigned Customers
2. Mark Query Resolved
3. Delete Resolved Customer
4. Logout

## 9. Technologies Used

- **Programming Language:** C
- **IDE:** Visual Studio Code
- **Concepts:** Structures, Arrays, Functions, Strings, Conditional Statements, Loops and Data Structures.

## 10. Current Limitations

- Customer records are stored in memory and are lost when the program exits.
- Query classification depends on predefined keywords and phrases.
- Employee login currently checks employee IDs only; passwords are not implemented.
- Employee availability is simulated using Circular Queues.
- Deletion changes the record status rather than physically removing the record.

## 11. Future Scope

- Add file handling to store customer records permanently.
- Add employee passwords and secure authentication.
- Improve query classification using Natural Language Processing.
- Add a customer-facing resolution history.
- Introduce a database for long-term record management.

## 12. Conclusion

The Call Centre Customer Management System demonstrates the practical implementation of Queue, Deque, and Circular Queue in C. It provides an organized approach to customer query classification, employee assignment, query resolution, and status management.
