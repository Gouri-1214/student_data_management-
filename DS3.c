#include<stdio.h>
#include<stdlib.h>
#include<string.h>

typedef struct stu
{
    int rollnor;
    char name[50];
    float marks;
    struct stu *next;
} SLL;


/* Function declarations */

void insert_node(SLL **hptr);
void print(SLL *hptr);
void delete_node(SLL **hptr);
void sort_node(SLL *hptr);
void save_in_file(SLL *hptr);
void read_file(SLL **hptr);
void modify_node(SLL **hptr);
void delete_all_node(SLL **hptr);
void reverse_node(SLL **hptr);


/* =========================================================
   MAIN
   ========================================================= */

int main()
{
    SLL *hptr = NULL;
    int op;

    /*
       Automatically load previous saved data
       when program starts.
    */

    read_file(&hptr);

    while(1)
    {
        printf("\n**************************************************\n");
        printf("\n       STUDENT DATABASE MANAGEMENT SYSTEM         \n");
        printf("\n**************************************************\n");

        printf("\n1 - insert student details");
        printf("\n2 - display details");
        printf("\n3 - delete particular student details");
        printf("\n4 - modify student details");
        printf("\n5 - sort student details");
        printf("\n6 - read details from file");
        printf("\n7 - delete all student details");
        printf("\n8 - reverse the list");
        printf("\n9 - save and exit");
        printf("\n10 - exit without saving");

        printf("\n**************************************************\n");

        printf("\nEnter your option : ");

        if(scanf("%d", &op) != 1)
        {
            printf("\nInvalid input. Please enter a number.\n");

            while(getchar() != '\n');

            continue;
        }


        switch(op)
        {
            case 1:
                insert_node(&hptr);
                break;


            case 2:
                print(hptr);
                break;


            case 3:
                delete_node(&hptr);
                break;


            case 4:
                modify_node(&hptr);
                break;


            case 5:
                sort_node(hptr);
                print(hptr);
                break;


            case 6:
                read_file(&hptr);
                break;


            case 7:
                delete_all_node(&hptr);
                break;


            case 8:
                reverse_node(&hptr);
                break;


            case 9:
                save_in_file(hptr);

                printf("\nThank you for using student database.\n");

                exit(0);


            case 10:
                printf("\nThank you for using student database.\n");

                exit(0);


            default:
                printf("\nINVALID OPTION.\n");
                break;
        }
    }

    return 0;
}


/* =========================================================
   INSERT STUDENT
   ========================================================= */

void insert_node(SLL **hptr)
{
    SLL *n;
    SLL *last;
    SLL *temp;

    int roll;


    n = malloc(sizeof(SLL));

    if(n == NULL)
    {
        printf("\nMemory allocation failed.\n");
        return;
    }


    printf("\nEnter the student details(name, marks) to insert : ");

    if(scanf("%49s %f", n->name, &n->marks) != 2)
    {
        printf("\nInvalid student details.\n");

        while(getchar() != '\n');

        free(n);

        return;
    }


    if(n->marks > 100 || n->marks < 0)
    {
        printf("\nInvalid marks. Enter marks between 0 and 100.\n");

        free(n);

        return;
    }


    /*
       Find the highest existing roll number.

       Example:

       Existing:
       1 2 4 5

       New student gets:
       6
    */

    roll = 1;

    temp = *hptr;


    while(temp != NULL)
    {
        if(temp->rollnor >= roll)
        {
            roll = temp->rollnor + 1;
        }

        temp = temp->next;
    }


    /*
       Assign permanent roll number.
    */

    n->rollnor = roll;

    n->next = NULL;


    /*
       First student.
    */

    if(*hptr == NULL)
    {
        *hptr = n;
    }

    /*
       Insert at end.
    */

    else
    {
        last = *hptr;

        while(last->next != NULL)
        {
            last = last->next;
        }

        last->next = n;
    }


    printf("\nStudent inserted successfully.");
    printf("\nAssigned Roll Number = %d\n", n->rollnor);
}


/* =========================================================
   DISPLAY STUDENTS
   ========================================================= */

void print(SLL *hptr)
{
    SLL *p;
    int count = 0;


    printf("\n---------------------------------------\n");


    if(hptr == NULL)
    {
        printf("NO STUDENT RECORDS FOUND TO DISPLAY\n");

        printf("---------------------------------------\n");

        return;
    }


    printf("\nRoll nor       Name            marks\n");
    printf("-----------------------------------------\n");


    p = hptr;


    while(p != NULL)
    {
        /*
           DO NOT change the roll number here.

           Roll number is permanent.
        */

        printf("%6d %12s %17.4f\n",
               p->rollnor,
               p->name,
               p->marks);

        count++;

        p = p->next;
    }


    printf("\nCount of records = %d", count);

    printf("\n---------------------------------------\n");
}


/* =========================================================
   DELETE PARTICULAR STUDENT
   ========================================================= */

void delete_node(SLL **hptr)
{
    SLL *p;
    SLL *prev;

    int choice;
    int num;

    char s[50];


    if(*hptr == NULL)
    {
        printf("\nNo records to be deleted.\n");

        return;
    }


    printf("\nEnter your choice delete details based on\n");
    printf("1 - rollnor\n");
    printf("2 - name\n");
    printf("Enter choice : ");


    if(scanf("%d", &choice) != 1)
    {
        printf("\nInvalid input. Please enter 1 or 2.\n");

        while(getchar() != '\n');

        return;
    }


    /* =====================================================
       DELETE USING ROLL NUMBER
       ===================================================== */

    if(choice == 1)
    {
        printf("\nEnter the rollnor to delete : ");


        if(scanf("%d", &num) != 1)
        {
            printf("\nInvalid roll number.\n");

            while(getchar() != '\n');

            return;
        }


        p = *hptr;
        prev = NULL;


        while(p != NULL)
        {
            if(p->rollnor == num)
            {
                /*
                   Delete first node.
                */

                if(prev == NULL)
                {
                    *hptr = p->next;
                }

                /*
                   Delete middle/end node.
                */

                else
                {
                    prev->next = p->next;
                }


                free(p);


                printf("\nParticular node is deleted successfully.\n");

                /*
                   IMPORTANT:

                   Other roll numbers are NOT changed.
                */

                return;
            }


            prev = p;
            p = p->next;
        }


        printf("\nRecord not found to delete.\n");
    }


    /* =====================================================
       DELETE USING NAME
       ===================================================== */

    else if(choice == 2)
    {
        int found = 0;


        printf("\nEnter the student name : ");


        if(scanf("%49s", s) != 1)
        {
            printf("\nInvalid name.\n");

            while(getchar() != '\n');

            return;
        }


        /*
           Search for the name.
        */

        p = *hptr;


        while(p != NULL)
        {
            if(strcmp(p->name, s) == 0)
            {
                printf("\nRoll No: %d   Name: %s   Marks: %.2f\n",
                       p->rollnor,
                       p->name,
                       p->marks);

                found = 1;
            }

            p = p->next;
        }


        if(found == 0)
        {
            printf("\nStudent name not found to delete.\n");

            return;
        }


        /*
           Ask roll number to identify the exact
           student if names are repeated.
        */

        printf("\nEnter the roll number of the above student to delete : ");


        if(scanf("%d", &num) != 1)
        {
            printf("\nInvalid roll number.\n");

            while(getchar() != '\n');

            return;
        }


        p = *hptr;
        prev = NULL;


        while(p != NULL)
        {
            if(p->rollnor == num &&
               strcmp(p->name, s) == 0)
            {
                if(prev == NULL)
                {
                    *hptr = p->next;
                }
                else
                {
                    prev->next = p->next;
                }


                free(p);


                printf("\nParticular node is deleted successfully.\n");

                return;
            }


            prev = p;
            p = p->next;
        }


        printf("\nInvalid roll number for the entered name.\n");
    }


    else
    {
        printf("\nInvalid option to delete the student details.\n");
    }
}


/* =========================================================
   SORT ALPHABETICALLY BY NAME
   ========================================================= */

void sort_node(SLL *hptr)
{
    SLL *p;
    SLL *p2;

    SLL temp;


    if(hptr == NULL)
    {
        printf("\nNo student details to be sorted.\n");

        return;
    }


    p = hptr;


    while(p != NULL)
    {
        p2 = p->next;


        while(p2 != NULL)
        {
            /*
               Compare student names alphabetically.

               Example:

               a < b
               b < c
               c < e
               e < g
               g < z
            */

            if(strcmp(p->name, p2->name) > 0)
            {
                /*
                   Store COMPLETE first student.
                */

                temp.rollnor = p->rollnor;

                strcpy(temp.name, p->name);

                temp.marks = p->marks;


                /*
                   Move COMPLETE second student
                   into first position.
                */

                p->rollnor = p2->rollnor;

                strcpy(p->name, p2->name);

                p->marks = p2->marks;


                /*
                   Move COMPLETE first student
                   into second position.
                */

                p2->rollnor = temp.rollnor;

                strcpy(p2->name, temp.name);

                p2->marks = temp.marks;
            }


            p2 = p2->next;
        }


        p = p->next;
    }


    printf("\nList sorted successfully based on student name.\n");
}


/* =========================================================
   SAVE DATA TO FILE
   ========================================================= */

void save_in_file(SLL *hptr)
{
    FILE *fp;
    SLL *p;


    /*
       Save and read use the same file.
    */

    fp = fopen("D:\\VECTOR\\Student_database.txt", "w");


    if(fp == NULL)
    {
        printf("\nFile cannot be opened.\n");

        return;
    }


    p = hptr;


    while(p != NULL)
    {
        /*
           Save the existing permanent roll number.

           DO NOT renumber here.
        */

        fprintf(fp, "%d %s %f\n",
                p->rollnor,
                p->name,
                p->marks);

        p = p->next;
    }


    fclose(fp);


    printf("\nStudent records saved successfully.\n");
}


/* =========================================================
   READ PREVIOUS DATA FROM FILE
   ========================================================= */

void read_file(SLL **hptr)
{
    FILE *fp;

    SLL *n;
    SLL *last;


    fp = fopen("D:\\VECTOR\\Student_database.txt", "r");


    /*
       If file does not exist, this is the first run.
    */

    if(fp == NULL)
    {
        return;
    }


    /*
       Remove current list before loading saved data.

       This prevents duplicate records if option 6
       is selected again.
    */

    delete_all_node(hptr);


    while(1)
    {
        n = malloc(sizeof(SLL));


        if(n == NULL)
        {
            printf("\nMemory allocation failed.\n");

            fclose(fp);

            return;
        }


        /*
           Read exactly:

           roll number
           name
           marks

           If all three are not read,
           stop.

           This prevents infinite loop.
        */

        if(fscanf(fp, "%d %49s %f",
                  &n->rollnor,
                  n->name,
                  &n->marks) != 3)
        {
            free(n);

            break;
        }


        n->next = NULL;


        if(*hptr == NULL)
        {
            *hptr = n;
        }

        else
        {
            last = *hptr;


            while(last->next != NULL)
            {
                last = last->next;
            }


            last->next = n;
        }
    }


    fclose(fp);
}


/* =========================================================
   DELETE ALL STUDENTS
   ========================================================= */

void delete_all_node(SLL **hptr)
{
    SLL *p;
    SLL *q;


    if(*hptr == NULL)
    {
        printf("\nNo student records to delete.\n");

        return;
    }


    p = *hptr;


    while(p != NULL)
    {
        q = p;

        p = p->next;

        free(q);
    }


    *hptr = NULL;


    printf("\nAll student records deleted successfully.\n");
}


/* =========================================================
   REVERSE LIST
   ========================================================= */

void reverse_node(SLL **hptr)
{
    SLL *cur;
    SLL *prev;
    SLL *temp;


    if(*hptr == NULL)
    {
        printf("\nNO records found to reverse.\n");

        return;
    }


    cur = *hptr;

    prev = NULL;


    while(cur != NULL)
    {
        temp = cur->next;

        cur->next = prev;

        prev = cur;

        cur = temp;
    }


    *hptr = prev;


    printf("\nList is reversed.\n");
}


/* =========================================================
   MODIFY STUDENT
   ========================================================= */

void modify_node(SLL **hptr)
{
    int choice;


    if(*hptr == NULL)
    {
        printf("\nNO Student details to be modified.\n");

        return;
    }


    printf("\nEnter your choice to modify the details based on\n");
    printf("1 - rollnor\n");
    printf("2 - name\n");
    printf("3 - marks\n");
    printf("Enter choice : ");


    if(scanf("%d", &choice) != 1)
    {
        printf("\nInvalid input.\n");

        while(getchar() != '\n');

        return;
    }


    /* =====================================================
       MODIFY USING ROLL NUMBER
       ===================================================== */

    if(choice == 1)
    {
        int num;

        SLL *p;


        printf("\nEnter the rollnor to search for modification : ");

        scanf("%d", &num);


        p = *hptr;


        while(p != NULL)
        {
            if(p->rollnor == num)
            {
                char newname[50];
                float newmarks;


                printf("\n%d %s %f\n",
                       p->rollnor,
                       p->name,
                       p->marks);


                printf("\nEnter the new student details(name,marks) to modify : ");

                scanf("%49s %f",
                      newname,
                      &newmarks);


                if(newmarks >= 0 && newmarks <= 100)
                {
                    /*
                       Roll number remains unchanged.
                    */

                    strcpy(p->name, newname);

                    p->marks = newmarks;


                    printf("\nStudent details are successfully modified.\n");
                }

                else
                {
                    printf("\nEntered marks must be between 0 and 100.\n");
                }


                return;
            }


            p = p->next;
        }


        printf("\nRoll number not found.\n");
    }


    /* =====================================================
       MODIFY USING NAME
       ===================================================== */

    else if(choice == 2)
    {
        char s[50];

        int found = 0;

        int num;

        SLL *p;

        SLL *f;


        printf("\nEnter the student name to search for modification : ");

        scanf("%49s", s);


        p = *hptr;


        while(p != NULL)
        {
            if(strcmp(p->name, s) == 0)
            {
                printf("%d %s %f\n",
                       p->rollnor,
                       p->name,
                       p->marks);

                found = 1;
            }


            p = p->next;
        }


        if(found == 0)
        {
            printf("\nStudent name not found.\n");

            return;
        }


        printf("\nEnter the rollnor of above found student details to modify : ");

        scanf("%d", &num);


        f = *hptr;


        while(f != NULL)
        {
            if(f->rollnor == num &&
               strcmp(f->name, s) == 0)
            {
                char newname[50];
                float newmarks;


                printf("\nEnter the new name : ");

                scanf("%49s", newname);


                printf("\nEnter the new marks : ");

                scanf("%f", &newmarks);


                if(newmarks >= 0 && newmarks <= 100)
                {
                    strcpy(f->name, newname);

                    f->marks = newmarks;


                    printf("\nStudent details are successfully modified.\n");
                }

                else
                {
                    printf("\nEntered marks must be between 0 and 100.\n");
                }


                return;
            }


            f = f->next;
        }


        printf("\nInvalid roll number for the selected student.\n");
    }


    /* =====================================================
       MODIFY USING MARKS
       ===================================================== */

    else if(choice == 3)
    {
        float marks;

        int found = 0;

        int num;

        SLL *p;

        SLL *f;


        printf("\nEnter the marks to search for modification : ");

        scanf("%f", &marks);


        if(marks < 0 || marks > 100)
        {
            printf("\nInvalid marks.\n");

            return;
        }


        p = *hptr;


        while(p != NULL)
        {
            if(p->marks == marks)
            {
                printf("%d %s %f\n",
                       p->rollnor,
                       p->name,
                       p->marks);

                found = 1;
            }


            p = p->next;
        }


        if(found == 0)
        {
            printf("\nStudent marks not found.\n");

            return;
        }


        printf("\nEnter the rollnor of above found student details to modify : ");

        scanf("%d", &num);


        f = *hptr;


        while(f != NULL)
        {
            if(f->rollnor == num &&
               f->marks == marks)
            {
                float newmarks;
                char newname[50];


                printf("\nEnter the new marks : ");

                scanf("%f", &newmarks);


                printf("\nEnter the new name : ");

                scanf("%49s", newname);


                if(newmarks >= 0 && newmarks <= 100)
                {
                    strcpy(f->name, newname);

                    f->marks = newmarks;


                    printf("\nStudent details are successfully modified.\n");
                }

                else
                {
                    printf("\nEntered marks must be between 0 and 100.\n");
                }


                return;
            }


            f = f->next;
        }


        printf("\nInvalid roll number for the selected student.\n");
    }


    else
    {
        printf("\nInvalid option to modify student details.\n");
    }
}
