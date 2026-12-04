#include <ctype.h>
#include <stdio.h>
#include <string.h>

double gradeToPoint(const char *grade) {
    char g[8];
    int j = 0;
    for (int i = 0; grade[i] != '\0' && j < 7; i++) {
        if (!isspace((unsigned char)grade[i])) {
            g[j++] = (char)toupper((unsigned char)grade[i]);
        }
    }
    g[j] = '\0';

    if (strcmp(g, "A+") == 0) return 4.00;
    if (strcmp(g, "A") == 0)  return 3.75;
    if (strcmp(g, "A-") == 0) return 3.50;
    if (strcmp(g, "B+") == 0) return 3.25;
    if (strcmp(g, "B") == 0)  return 3.00;
    if (strcmp(g, "B-") == 0) return 2.75;
    if (strcmp(g, "C+") == 0) return 2.50;
    if (strcmp(g, "C") == 0)  return 2.25;
    if (strcmp(g, "D") == 0)  return 2.00;
    if (strcmp(g, "F") == 0)  return 0.00;
    return -1.0;
}

void clearInputBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

int main(void) {
    int semesters;
    printf("=== Multi-Semester GPA & CGPA Calculator ===\n");
    printf("Enter number of semesters: ");
    if (scanf("%d", &semesters) != 1 || semesters <= 0 || semesters > 16) {
        printf("Invalid semester count (1-16 allowed).\n");
        return 1;
    }

    FILE *report = fopen("transcript_report.txt", "w");
    if (report != NULL) {
        fprintf(report, "========= ACADEMIC GPA / CGPA REPORT =========\n\n");
    }

    double overallCredits = 0.0;
    double overallWeightedPoints = 0.0;

    for (int s = 1; s <= semesters; s++) {
        int courses;
        printf("\n--- Semester %d ---\n", s);
        printf("Number of courses in Semester %d: ", s);
        if (scanf("%d", &courses) != 1 || courses <= 0 || courses > 15) {
            printf("Invalid course count.\n");
            if (report) fclose(report);
            return 1;
        }

        double semCredits = 0.0;
        double semWeightedPoints = 0.0;

        if (report) fprintf(report, "Semester %d:\n", s);

        for (int c = 1; c <= courses; c++) {
            char courseCode[24];
            char gradeStr[8];
            double credit;

            printf("  Course %d Code (e.g., SWE101): ", c);
            scanf("%23s", courseCode);

            printf("  Course %d Credit (e.g., 3.0): ", c);
            if (scanf("%lf", &credit) != 1 || credit <= 0.0 || credit > 10.0) {
                printf("Invalid credit value.\n");
                if (report) fclose(report);
                return 1;
            }

            printf("  Course %d Letter Grade (A+, A, A-, B+, B, B-, C+, C, D, F): ", c);
            scanf("%7s", gradeStr);
            clearInputBuffer();

            double gp = gradeToPoint(gradeStr);
            if (gp < 0.0) {
                printf("Unknown grade '%s'. Restart and enter valid grade.\n", gradeStr);
                if (report) fclose(report);
                return 1;
            }

            semCredits += credit;
            semWeightedPoints += credit * gp;

            if (report) {
                fprintf(report, "  - %-10s | Credit: %.2f | Grade: %-3s (%.2f)\n",
                        courseCode, credit, gradeStr, gp);
            }
        }

        double sgpa = semWeightedPoints / semCredits;
        overallCredits += semCredits;
        overallWeightedPoints += semWeightedPoints;

        printf(">> Semester %d SGPA: %.2f (Credits: %.2f)\n", s, sgpa, semCredits);
        if (report) {
            fprintf(report, "  >> Semester %d SGPA: %.2f | Credits: %.2f\n\n", s, sgpa, semCredits);
        }
    }

    double cgpa = overallWeightedPoints / overallCredits;
    printf("\n==============================================\n");
    printf("Total Completed Credits : %.2f\n", overallCredits);
    printf("Cumulative GPA (CGPA)   : %.2f / 4.00\n", cgpa);
    printf("==============================================\n");

    if (report) {
        fprintf(report, "==============================================\n");
        fprintf(report, "Total Credits : %.2f\n", overallCredits);
        fprintf(report, "Final CGPA    : %.2f / 4.00\n", cgpa);
        fclose(report);
        printf("Report saved to 'transcript_report.txt'.\n");
    }

    return 0;
}
