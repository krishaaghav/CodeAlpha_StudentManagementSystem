
#include <stdio.h>

struct Student
{
    int roll;
    char name[50];
    float marks;
};

int main()
{
    struct Student s;
    int choice, searchRoll, found;
    FILE *fp, *temp;

    do
    {
        printf("\n--- STUDENT MANAGEMENT SYSTEM ---\n");
        printf("1. Add Student\n");
        printf("2. Display Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                fp = fopen("students.dat", "ab");

                if(fp == NULL)
                {
                    printf("File cannot be opened!\n");
                    break;
                }

                printf("Enter Roll Number: ");
                scanf("%d", &s.roll);

                printf("Enter Name: ");
                scanf(" %49[^\n]", s.name);

                printf("Enter Marks: ");
                scanf("%f", &s.marks);

                fwrite(&s, sizeof(s), 1, fp);
                fclose(fp);

                printf("Student added successfully!\n");
                break;

            case 2:
                fp = fopen("students.dat", "rb");

                if(fp == NULL)
                {
                    printf("No records found!\n");
                    break;
                }

                printf("\nRoll\tName\tMarks\n");

                while(fread(&s, sizeof(s), 1, fp) == 1)
                {
                    printf("%d\t%s\t%.2f\n",
                           s.roll, s.name, s.marks);
                }

                fclose(fp);
                break;

            case 3:
                printf("Enter Roll Number to Search: ");
                scanf("%d", &searchRoll);

                fp = fopen("students.dat", "rb");
                found = 0;

                if(fp == NULL)
                {
                    printf("No records found!\n");
                    break;
                }

                while(fread(&s, sizeof(s), 1, fp) == 1)
                {
                    if(s.roll == searchRoll)
                    {
                        printf("\nStudent Found!\n");
                        printf("Roll: %d\n", s.roll);
                        printf("Name: %s\n", s.name);
                        printf("Marks: %.2f\n", s.marks);
                        found = 1;
                        break;
                    }
                }

                if(found == 0)
                    printf("Student not found!\n");

                fclose(fp);
                break;

            case 4:
                printf("Enter Roll Number to Update: ");
                scanf("%d", &searchRoll);

                fp = fopen("students.dat", "rb");
                temp = fopen("temp.dat", "wb");
                found = 0;

                if(fp == NULL || temp == NULL)
                {
                    printf("File cannot be opened!\n");
                    if(fp != NULL) fclose(fp);
                    if(temp != NULL) fclose(temp);
                    break;
                }

                while(fread(&s, sizeof(s), 1, fp) == 1)
                {
                    if(s.roll == searchRoll)
                    {
                        printf("Enter New Name: ");
                        scanf(" %49[^\n]", s.name);

                        printf("Enter New Marks: ");
                        scanf("%f", &s.marks);

                        found = 1;
                    }

                    fwrite(&s, sizeof(s), 1, temp);
                }

                fclose(fp);
                fclose(temp);

                remove("students.dat");
                rename("temp.dat", "students.dat");

                if(found == 1)
                    printf("Student updated successfully!\n");
                else
                    printf("Student not found!\n");

                break;

            case 5:
                printf("Enter Roll Number to Delete: ");
                scanf("%d", &searchRoll);

                fp = fopen("students.dat", "rb");
                temp = fopen("temp.dat", "wb");
                found = 0;

                if(fp == NULL || temp == NULL)
                {
                    printf("File cannot be opened!\n");
                    if(fp != NULL) fclose(fp);
                    if(temp != NULL) fclose(temp);
                    break;
                }

                while(fread(&s, sizeof(s), 1, fp) == 1)
                {
                    if(s.roll == searchRoll)
                    {
                        found = 1;
                    }
                    else
                    {
                        fwrite(&s, sizeof(s), 1, temp);
                    }
                }

                fclose(fp);
                fclose(temp);

                remove("students.dat");
                rename("temp.dat", "students.dat");

                if(found == 1)
                    printf("Student deleted successfully!\n");
                else
                    printf("Student not found!\n");

                break;

            case 6:
                printf("Exiting Program...\n");
                break;

            default:
                printf("Invalid Choice!\n");
        }

    } while(choice != 6);

    return 0;
}
