#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STUDENT_FILE "students.txt"
#define BUS_FILE "buses.txt"
#define TEMP_FILE "temp.txt"

struct Student
{
    char rollNo[10];
    char name[30];
    char contact[15];
    char route[50];
    int seatNo;
    char feeStatus[10];
};

struct Bus
{
    int busNo;
    char route[50];
    char timing[20];
    int capacity;
};

void removeNewline(char *str)
{
    str[strcspn(str, "\n")] = '\0';
}

int adminLogin()
{
    char user[20], pass[20]; ////// username and password

    printf("\n========== ADMIN LOGIN ==========\n");
    printf("Username: ");
    scanf("%s", user);
    printf("Password: ");
    scanf("%s", pass);

    if (strcmp(user, "admin") == 0 && strcmp(pass, "1234") == 0)
    {
        printf("\nLogin successful\n");
        return 1;
    }

    printf("\nCannot Log in. Incorrect username or password.\n");
    return 0;
}

void addBus()
{
    struct Bus b;
    FILE *fp = fopen(BUS_FILE, "a+");

    if (!fp)
    {
        printf("File not found. TYry again.\n");
        return;
    }

    printf("\nEnter bus no: ");
    scanf("%d", &b.busNo);
    getchar();

    printf("Enter route: ");
    fgets(b.route, sizeof(b.route), stdin);
    removeNewline(b.route);

    printf("Enter timing: ");
    fgets(b.timing, sizeof(b.timing), stdin);
    removeNewline(b.timing);

    printf("Enter capacity: ");
    scanf("%d", &b.capacity);

    fprintf(fp, "%d,%s,%s,%d\n", b.busNo, b.route, b.timing, b.capacity);
    fclose(fp);

    printf("\nbus added successfully!\n");
}

void displayBuses()
{
    struct Bus b;
    FILE *fp = fopen(BUS_FILE, "r");

    if (!fp)
    {
        printf("\nNo buses found!\n");
        return;
    }
    printf("\n%-10s %-20s %-15s %-10s\n", "Bus no", "Route", "Timing", "Capacity");
    printf("-----------------------------------------------------------\n");

    while (fscanf(fp, "%d,%29[^,],%19[^,],%d\n", &b.busNo, b.route, b.timing, &b.capacity) != EOF)
    {
        printf("%-10d %-20s %-15s %-10d\n", b.busNo, b.route, b.timing, b.capacity);
    }

    fclose(fp);
}

void addStudent()
{
    struct Student s;
    FILE *fp = fopen(STUDENT_FILE, "a+");

    if (!fp)
    {
        printf("Error! File is not found.\n");
        return;
    }

    printf("\nEnter roll no: ");
    scanf("%s", s.rollNo);
    getchar();

    printf("Enter name of the student: ");
    fgets(s.name, sizeof(s.name), stdin);
    removeNewline(s.name);

    printf("Enter contact no: ");
    fgets(s.contact, sizeof(s.contact), stdin);
    removeNewline(s.contact);

    printf("Enter route: ");
    fgets(s.route, sizeof(s.route), stdin);
    removeNewline(s.route);

    printf("Enter seat no: ");
    scanf("%d", &s.seatNo);
    getchar();

    printf("Fee status (Paid/Pending): ");
    fgets(s.feeStatus, sizeof(s.feeStatus), stdin);
    removeNewline(s.feeStatus);

    fprintf(fp, "%s,%s,%s,%s,%d,%s\n", s.rollNo, s.name, s.contact, s.route, s.seatNo, s.feeStatus);

    fclose(fp);
    printf("\nStudent added successfully!\n");
}

void displayStudents()
{
    FILE *fp = fopen(STUDENT_FILE, "r");
    struct Student s;

    if (!fp)
    {
        printf("\nNo student records!\n");
        return;
    }

    printf("\n%-15s %-20s %-12s %-15s %-7s %-10s\n",
           "Roll No", "Name", "Contact", "Route", "Seat", "Fee");
    printf("------------------------------------------------------------------\n");

    while (fscanf(fp, "%19[^,],%49[^,],%19[^,],%29[^,],%d,%9[^\n]\n", s.rollNo, s.name, s.contact, s.route, &s.seatNo, s.feeStatus) != EOF)
    {
        printf("%-15s %-20s %-12s %-15s %-7d %-10s\n", s.rollNo, s.name, s.contact, s.route, s.seatNo, s.feeStatus);
    }
    fclose(fp);
}

void searchStudent()
{
    FILE *fp = fopen(STUDENT_FILE, "r");
    struct Student s;
    char roll[20];
    int found = 0;

    if (!fp)
    {
        printf("Cannot see any record!\n");
        return;
    }

    printf("\nEnter roll no: ");
    scanf("%s", roll);

    while (fscanf(fp, "%19[^,],%49[^,],%19[^,],%29[^,],%d,%9[^\n]\n", s.rollNo, s.name, s.contact, s.route, &s.seatNo, s.feeStatus) != EOF)
    {
        if (strcmp(s.rollNo, roll) == 0)
        {
            printf("\nRecord Found:\n");
            printf("Roll No: %s\nName: %s\nContact: %s\nRoute: %s\nSeat No: %d\nFee: %s\n", s.rollNo, s.name, s.contact, s.route, s.seatNo, s.feeStatus);
            found = 1;
        }
    }
    if (!found)
        printf("\nStudent Not Found!\n");

    fclose(fp);
}

void updateFee()
{
    FILE *fp = fopen(STUDENT_FILE, "r");
    FILE *temp = fopen(TEMP_FILE, "w");
    struct Student s;
    char roll[20];
    int found = 0;

    if (!fp)
    {
        printf("No any record!\n");
        return;
    }
    printf("\nEnter roll no of the student to update te fee: ");
    scanf("%s", roll);
    getchar();

    while (fscanf(fp, "%19[^,],%49[^,],%19[^,],%29[^,],%d,%9[^\n]\n", s.rollNo, s.name, s.contact, s.route, &s.seatNo, s.feeStatus) != EOF)
    {
        if (strcmp(s.rollNo, roll) == 0)
        {
            found = 1;
            printf("Enter new Fee Status: ");
            fgets(s.feeStatus, sizeof(s.feeStatus), stdin);
            removeNewline(s.feeStatus);
        }
        fprintf(temp, "%s,%s,%s,%s,%d,%s\n", s.rollNo, s.name, s.contact, s.route, s.seatNo, s.feeStatus);
    }
    fclose(fp);
    fclose(temp);

    remove(STUDENT_FILE);
    rename(TEMP_FILE, STUDENT_FILE);

    if (found)
        printf("\nfee updated!\n");
    else
        printf("\nroll no not found!\n");
}

void deleteStudent()
{
    FILE *fp = fopen(STUDENT_FILE, "r");
    FILE *temp = fopen(TEMP_FILE, "w");
    struct Student s;
    char roll[20];
    int found = 0;

    if (!fp)
    {
        printf("No any student added yet. Add the student first\n");
        return;
    }
    printf("\nEnter roll no to delete: ");
    scanf("%s", roll);

    while (fscanf(fp, "%19[^,],%49[^,],%19[^,],%29[^,],%d,%9[^\n]\n", s.rollNo, s.name, s.contact, s.route, &s.seatNo, s.feeStatus) != EOF)
    {
        if (strcmp(s.rollNo, roll) == 0)
        {
            found = 1;
            printf("\n✔ Student Deleted!\n");
            continue;
        }
        fprintf(temp, "%s,%s,%s,%s,%d,%s\n", s.rollNo, s.name, s.contact, s.route, s.seatNo, s.feeStatus);
    }

    fclose(fp);
    fclose(temp);

    remove(STUDENT_FILE);
    rename(TEMP_FILE, STUDENT_FILE);

    if (!found)
        printf("\nRoll no not found\n");
}

int main()
{
    int choice;
    int adminChoice, studentChoice;

    while (1)
    {
        printf("\n========== FAST NUCES Point Management System ==========\n");
        printf("1. Admin login\n");
        printf("2. Students \n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1)
        {
            if (!adminLogin())
                continue;

            while (1)
            {
                printf("\n----- ADMIN MENU -----\n");
                printf("1. Add Bus\n");
                printf("2. Display Buses\n");
                printf("3. Add Student\n");
                printf("4. Display Students\n");
                printf("5. Search Student\n");
                printf("6. Update Fee\n");
                printf("7. Delete Student\n");
                printf("8. Back to Main Menu\n");

                printf("Enter your choice: ");
                scanf("%d", &adminChoice);

                switch (adminChoice)
                {
                case 1:
                    addBus();
                    break;
                case 2:
                    displayBuses();
                    break;
                case 3:
                    addStudent();
                    break;
                case 4:
                    displayStudents();
                    break;
                case 5:
                    searchStudent();
                    break;
                case 6:
                    updateFee();
                    break;
                case 7:
                    deleteStudent();
                    break;
                case 8:
                    goto MAIN_MENU;
                default:
                    printf("Invalid choice!\n");
                }
            }
        }

        else if (choice == 2)
        {
            while (1)
            {
                printf("\n----- STUDENT MENU -----\n");
                printf("1. Display Buses\n");
                printf("2. Display Students\n");
                printf("3. Search Student\n");
                printf("4. Back to Main Menu\n");

                printf("Enter your choice: ");
                scanf("%d", &studentChoice);

                switch (studentChoice)
                {
                case 1:
                    displayBuses();
                    break;
                case 2:
                    displayStudents();
                    break;
                case 3:
                    searchStudent();
                    break;
                case 4:
                    goto MAIN_MENU;
                default:
                    printf("Invalid Choice!\n");
                }
            }
        }

        else if (choice == 3)
        {
            printf("\nExiting Program...\n");
            exit(0);
        }

        else
        {
            printf("\nInvalid Choice!\n");
        }

    MAIN_MENU:
        continue;
    }

    return 0;
}
