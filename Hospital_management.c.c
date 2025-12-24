#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Patient {
    int id;
    char name[50];
    int age;
    char disease[50];
};

void addPatient() {
    FILE *fp = fopen("patients.txt", "a");
    struct Patient p;

    printf("\nEnter Patient ID: ");
    scanf("%d", &p.id);
    printf("Enter Name: ");
    scanf(" %[^\n]", p.name);
    printf("Enter Age: ");
    scanf("%d", &p.age);
    printf("Enter Disease: ");
    scanf(" %[^\n]", p.disease);

    fwrite(&p, sizeof(p), 1, fp);
    fclose(fp);

    printf("Patient added successfully!\n");
}

void viewPatients() {
    FILE *fp = fopen("patients.txt", "r");
    struct Patient p;

    printf("\nList of Patients:\n");
    printf("ID\tName\t\tAge\tDisease\n");
    printf("--------------------------------------------\n");

    while (fread(&p, sizeof(p), 1, fp)) {
        printf("%d\t%s\t\t%d\t%s\n", p.id, p.name, p.age, p.disease);
    }
    fclose(fp);
}

void searchPatient() {
    int id, found = 0;
    struct Patient p;
    FILE *fp = fopen("patients.txt", "r");

    printf("\nEnter Patient ID to search: ");
    scanf("%d", &id);

    while (fread(&p, sizeof(p), 1, fp)) {
        if (p.id == id) {
            printf("\nPatient Found:\n");
            printf("ID: %d\nName: %s\nAge: %d\nDisease: %s\n", p.id, p.name, p.age, p.disease);
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("Patient with ID %d not found.\n", id);
    }
    fclose(fp);
}

void deletePatient() {
    int id, found = 0;
    struct Patient p;
    FILE *fp = fopen("patients.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    printf("\nEnter Patient ID to delete: ");
    scanf("%d", &id);

    while (fread(&p, sizeof(p), 1, fp)) {
        if (p.id != id) {
            fwrite(&p, sizeof(p), 1, temp);
        } else {
            found = 1;
        }
    }

    fclose(fp);
    fclose(temp);
    remove("patients.txt");
    rename("temp.txt", "patients.txt");

    if (found) {
        printf("Patient with ID %d deleted successfully.\n", id);
    } else {
        printf("Patient not found.\n");
    }
}

int main() {
    int choice;

    while (1) {
        printf("\n=== Hospital Management System ===\n");
        printf("1. Add Patient\n");
        printf("2. View All Patients\n");
        printf("3. Search Patient\n");
        printf("4. Delete Patient\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            addPatient();
            break;
        case 2:
            viewPatients();
            break;
        case 3:
            searchPatient();
            break;
        case 4:
            deletePatient();
            break;
        case 5:
            printf("Exiting...\n");
            exit(0);
        default:
            printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}

