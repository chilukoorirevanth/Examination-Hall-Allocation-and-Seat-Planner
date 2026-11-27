/*EXAMINATION HALL ALLOCATION AND SEATING PLANNER*/
#include <stdio.h>
#include <string.h>

#define MAX 50
#define HALLS 5

struct Student
{
    char roll[15];
    char name[30];
    char branch[10];
    int hall, row, seat;
};

struct Hall
{
    int no, rows, cols;
    int seats[10][10];
};

struct Student s[MAX];
struct Hall h[HALLS];

int ns = 0, nh = 0, ready = 0;

void addStudent();
void addHall();
void listStudents();
void generatePlan();
void displayPlan();
void searchRoll();
void searchName();
void savePlan();
void loadData();
void saveHallInfo();

int main()
{
    int ch;
    loadData();
    do
    {
        printf("\n===== EXAM SEATING PLANNER =====\n");
        printf("1. Register Student\n");
        printf("2. Add Examination Hall\n");
        printf("3. List Students\n");
        printf("4. Generate Seating Plan\n");
        printf("5. Display Seating Plan\n");
        printf("6. Search by Roll Number\n");
        printf("7. Search by Name\n");
        printf("8. Save Plan to File\n");
        printf("9. Exit\n");

        printf("\nEnter choice: ");
        scanf("%d", &ch);

        switch(ch)
        {
            case 1: addStudent(); break;
            case 2: addHall(); break;
            case 3: listStudents(); break;
            case 4: generatePlan(); break;
            case 5: displayPlan(); break;
            case 6: searchRoll(); break;
            case 7: searchName(); break;
            case 8: savePlan(); saveHallInfo(); break;
            case 9: printf("Thank you!\n"); break;
            default: printf("Invalid choice!\n");
        }

    } while(ch != 9);

    return 0;
}

// Register Student
void addStudent()
{
    int i;

    if(ns == MAX)
    {
        printf("Student limit reached!\n");
        return;
    }

    printf("Enter Roll Number: ");
    scanf("%14s", s[ns].roll);

    for(i = 0; i < ns; i++)
    {
        if(strcmp(s[i].roll, s[ns].roll) == 0)
        {
            printf("Roll number already exists!\n");
            return;
        }
    }

    printf("Enter Name: ");
    scanf("%29s", s[ns].name);

    printf("Enter Branch: ");
    scanf("%9s", s[ns].branch);

    s[ns].hall = 0;
    ns++;
    ready = 0;

    printf("Student Registered Successfully!\n");
}

// Add Examination Hall
void addHall()
{
    int r, c, i;

    if(ns == 0)
    {
        printf("Register students first!\n");
        return;
    }

    if(nh == HALLS)
    {
        printf("Hall limit reached!\n");
        return;
    }

    printf("Enter Hall Number: ");
    scanf("%d", &h[nh].no);

    for(i = 0; i < nh; i++)
    {
        if(h[i].no == h[nh].no)
        {
            printf("Hall already exists!\n");
            return;
        }
    }

    printf("Enter Rows (1-10): ");
    scanf("%d", &h[nh].rows);

    printf("Enter Columns (1-10): ");
    scanf("%d", &h[nh].cols);

    if(h[nh].rows < 1 || h[nh].rows > 10 ||
       h[nh].cols < 1 || h[nh].cols > 10)
    {
        printf("Invalid dimensions!\n");
        return;
    }

    for(r = 0; r < h[nh].rows; r++)
    {
        for(c = 0; c < h[nh].cols; c++)
        {
            h[nh].seats[r][c] = -1;
        }
    }

    nh++;
    ready = 0;

    printf("Hall Added Successfully!\n");
}

// List Students in Alphabetical Order
void listStudents()
{
    struct Student temp[MAX], t;
    int i, j;

    if(ns == 0)
    {
        printf("No students registered!\n");
        return;
    }

    for(i = 0; i < ns; i++)
        temp[i] = s[i];

    for(i = 0; i < ns-1; i++)
    {
        for(j = 0; j < ns-i-1; j++)
        {
            if(strcmp(temp[j].name, temp[j+1].name) > 0)
            {
                t = temp[j];
                temp[j] = temp[j+1];
                temp[j+1] = t;
            }
        }
    }

    printf("\nRoll No\tName\tBranch\n");

    for(i = 0; i < ns; i++)
    {
        printf("%s\t%s\t%s\n",
        temp[i].roll, temp[i].name, temp[i].branch);
    }
}

// Generate Seating Plan
void generatePlan()
{
    int i, j, k, r, c, pick;
    int placed = 0, clash;

    if(ns == 0 || nh == 0)
    {
        printf("Add students and halls first!\n");
        return;
    }

    for(i = 0; i < nh; i++)
        for(r = 0; r < h[i].rows; r++)
            for(c = 0; c < h[i].cols; c++)
                h[i].seats[r][c] = -1;

    for(i = 0; i < ns; i++)
        s[i].hall = 0;

    for(i = 0; i < nh && placed < ns; i++)
    {
        for(r = 0; r < h[i].rows && placed < ns; r++)
        {
            for(c = 0; c < h[i].cols && placed < ns; c++)
            {
                pick = -1;

                // Find a student without branch clash
                for(j = 0; j < ns; j++)
                {
                    if(s[j].hall != 0)
                        continue;

                    clash = 0;

                    if(c > 0)
                    {
                        k = h[i].seats[r][c-1];
                        if(k != -1 &&
                           strcmp(s[k].branch, s[j].branch) == 0)
                            clash = 1;
                    }

                    if(r > 0)
                    {
                        k = h[i].seats[r-1][c];
                        if(k != -1 &&
                           strcmp(s[k].branch, s[j].branch) == 0)
                            clash = 1;
                    }

                    if(clash == 0)
                    {
                        pick = j;
                        break;
                    }
                }

                // If no suitable student is found
                if(pick == -1)
                {
                    for(j = 0; j < ns; j++)
                    {
                        if(s[j].hall == 0)
                        {
                            pick = j;
                            break;
                        }
                    }
                }

                if(pick != -1)
                {
                    h[i].seats[r][c] = pick;
                    s[pick].hall = h[i].no;
                    s[pick].row = r+1;
                    s[pick].seat = c+1;
                    placed++;
                }
            }
        }
    }

    if(placed == ns)
    {
        ready = 1;
        printf("Seating Plan Generated Successfully!\n");
    }
    else
        printf("Not enough seats!\n");
}

// Display Seating Plan
void displayPlan()
{
    int i, r, c, k;

    if(ready == 0)
    {
        printf("Generate seating plan first!\n");
        return;
    }

    for(i = 0; i < nh; i++)
    {
        printf("\n===== HALL %d =====\n", h[i].no);

        for(r = 0; r < h[i].rows; r++)
        {
            for(c = 0; c < h[i].cols; c++)
            {
                k = h[i].seats[r][c];

                if(k == -1)
                    printf("EMPTY\t");
                else
                    printf("%s\t", s[k].roll);
            }
            printf("\n");
        }
    }
}

// Search by Roll Number
void searchRoll()
{
    char roll[15];
    int i, found = 0;

    printf("Enter Roll Number: ");
    scanf("%14s", roll);

    for(i = 0; i < ns; i++)
    {
        if(strcmp(s[i].roll, roll) == 0)
        {
            printf("Name: %s\n", s[i].name);
            printf("Branch: %s\n", s[i].branch);

            if(ready)
                printf("Hall: %d Row: %d Seat: %d\n",
                s[i].hall, s[i].row, s[i].seat);
            else
                printf("Seat not allocated!\n");

            found = 1;
            break;
        }
    }

    if(found == 0)
        printf("Student Not Found!\n");
}

// Search by Name
void searchName()
{
    char name[30];
    int i, found = 0;

    printf("Enter Name: ");
    scanf("%29s", name);

    for(i = 0; i < ns; i++)
    {
        if(strcmp(s[i].name, name) == 0)
        {
            printf("Roll: %s\n", s[i].roll);
            printf("Branch: %s\n", s[i].branch);

            if(ready)
                printf("Hall: %d Row: %d Seat: %d\n",
                s[i].hall, s[i].row, s[i].seat);
            else
                printf("Seat not allocated!\n");

            found = 1;
        }
    }

    if(found == 0)
        printf("Student Not Found!\n");
}

// Save Seating Plan
void savePlan()
{
    FILE *fp;
    int i, r, c, k;

    if(ready == 0)
    {
        printf("Generate plan first!\n");
        return;
    }

    fp = fopen("seating_plan.txt", "w");

    if(fp == NULL)
    {
        printf("File cannot be saved here. Showing plan on screen:\n");
        displayPlan();
        return;
    }

    fprintf(fp, "ROLL\tNAME\tBRANCH\tHALL\tROW\tSEAT\n");

    for(i = 0; i < ns; i++)
    {
        fprintf(fp, "%s\t%s\t%s\t%d\t%d\t%d\n",
        s[i].roll, s[i].name, s[i].branch,
        s[i].hall, s[i].row, s[i].seat);
    }

    fclose(fp);

    printf("Seating Plan Saved Successfully!\n");
}
void saveHallInfo()
{
    FILE *fp;
    int i;

    if(ready == 0)
        return;

    fp = fopen("halls.txt", "w");
    if(fp == NULL)
        return;

    for(i = 0; i < nh; i++)
        fprintf(fp, "%d %d %d\n", h[i].no, h[i].rows, h[i].cols);

    fclose(fp);
}

/* Loads students and halls saved earlier */
void loadData()
{
    FILE *fp, *fh;
    char line[100];
    struct Student t;
    int i, j, r, c, found;

    fp = fopen("seating_plan.txt", "r");
    if(fp == NULL)
        return;                      /* no old data, start fresh */

    fgets(line, sizeof(line), fp);   /* skip the header line */

    while(ns < MAX &&
          fscanf(fp, "%14s %29s %9s %d %d %d",
                 t.roll, t.name, t.branch,
                 &t.hall, &t.row, &t.seat) == 6)
    {
        s[ns] = t;
        ns++;
    }
    fclose(fp);

    /* read hall sizes if halls.txt exists */
    fh = fopen("halls.txt", "r");
    if(fh != NULL)
    {
        while(nh < HALLS &&
              fscanf(fh, "%d %d %d", &h[nh].no, &h[nh].rows, &h[nh].cols) == 3)
        {
            if(h[nh].rows < 1 || h[nh].rows > 10 ||
               h[nh].cols < 1 || h[nh].cols > 10)
                break;

            for(r = 0; r < 10; r++)
                for(c = 0; c < 10; c++)
                    h[nh].seats[r][c] = -1;
            nh++;
        }
        fclose(fh);
    }

    /* place every student back into his seat */
    for(i = 0; i < ns; i++)
    {
        found = -1;

        for(j = 0; j < nh; j++)
        {
            if(h[j].no == s[i].hall)
            {
                found = j;
                break;
            }
        }

        if(found == -1)              /* hall missing in halls.txt, create it */
        {
            if(nh == HALLS)
                continue;

            found = nh;
            h[nh].no = s[i].hall;
            h[nh].rows = 0;
            h[nh].cols = 0;

            for(r = 0; r < 10; r++)
                for(c = 0; c < 10; c++)
                    h[nh].seats[r][c] = -1;
            nh++;
        }

        if(s[i].row < 1 || s[i].row > 10 ||
           s[i].seat < 1 || s[i].seat > 10)
            continue;

        if(s[i].row > h[found].rows)
            h[found].rows = s[i].row;
        if(s[i].seat > h[found].cols)
            h[found].cols = s[i].seat;

        h[found].seats[s[i].row - 1][s[i].seat - 1] = i;
    }

    if(ns > 0)
    {
        ready = 1;
        printf("Previous data loaded: %d student(s), %d hall(s).\n", ns, nh);
    }
}

int countClashes(int i)
{
    int r, c, a, b, n = 0;

    for(r = 0; r < h[i].rows; r++)
    {
        for(c = 0; c < h[i].cols; c++)
        {
            a = h[i].seats[r][c];
            if(a == -1)
                continue;

            if(c + 1 < h[i].cols)
            {
                b = h[i].seats[r][c+1];
                if(b != -1 && strcmp(s[a].branch, s[b].branch) == 0)
                    n++;
            }

            if(r + 1 < h[i].rows)
            {
                b = h[i].seats[r+1][c];
                if(b != -1 && strcmp(s[a].branch, s[b].branch) == 0)
                    n++;
            }
        }
    }
    return n;
}

/* Exchanges the contents of two seats (a seat may be empty = -1) */
void swapSeats(int i1, int r1, int c1, int i2, int r2, int c2)
{
    int t = h[i1].seats[r1][c1];
    h[i1].seats[r1][c1] = h[i2].seats[r2][c2];
    h[i2].seats[r2][c2] = t;
}

/* Rearranges the plan so same-branch students are not neighbours */
void alternateSeating()
{
    int i1, i2, p1, p2, r1, c1, r2, c2, r, c, k;
    int before, after, improved, total = 0, left = 0;

    if(ready == 0)
    {
        printf("Generate seating plan first!\n");
        return;
    }

    for(i1 = 0; i1 < nh; i1++)
        total += countClashes(i1);

    if(total == 0)
    {
        printf("Seating is already alternate. No same-branch neighbours!\n");
        return;
    }

    printf("Same-branch neighbours found: %d. Rearranging...\n", total);

    do
    {
        improved = 0;

        for(i1 = 0; i1 < nh; i1++)
        for(p1 = 0; p1 < h[i1].rows * h[i1].cols; p1++)
        for(i2 = i1; i2 < nh; i2++)
        for(p2 = (i2 == i1 ? p1 + 1 : 0); p2 < h[i2].rows * h[i2].cols; p2++)
        {
            r1 = p1 / h[i1].cols;  c1 = p1 % h[i1].cols;
            r2 = p2 / h[i2].cols;  c2 = p2 % h[i2].cols;

            /* nothing to swap if both seats are empty */
            if(h[i1].seats[r1][c1] == -1 && h[i2].seats[r2][c2] == -1)
                continue;

            before = countClashes(i1) + (i2 != i1 ? countClashes(i2) : 0);

            swapSeats(i1, r1, c1, i2, r2, c2);

            after = countClashes(i1) + (i2 != i1 ? countClashes(i2) : 0);

            if(after < before)
                improved = 1;                       /* keep the swap */
            else
                swapSeats(i1, r1, c1, i2, r2, c2);  /* undo the swap */
        }
    } while(improved);

    /* update every student's hall, row and seat after rearranging */
    for(i1 = 0; i1 < nh; i1++)
    {
        for(r = 0; r < h[i1].rows; r++)
        {
            for(c = 0; c < h[i1].cols; c++)
            {
                k = h[i1].seats[r][c];
                if(k != -1)
                {
                    s[k].hall = h[i1].no;
                    s[k].row = r + 1;
                    s[k].seat = c + 1;
                }
            }
        }
    }

    for(i1 = 0; i1 < nh; i1++)
        left += countClashes(i1);

    if(left == 0)
        printf("Done! Students of the same branch now sit alternately.\n");
    else
        printf("Improved, but %d same-branch neighbour(s) remain.\n"
               "Too many students of one branch for the seats available.\n"
               "Add another hall and generate the plan again.\n", left);
}

