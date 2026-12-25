#include <stdio.h>
#include <string.h>

#define MAX_LEAVES 10
#define MIN_REBATE_DAYS 3

typedef struct {
    int start_day;
    int end_day;
    int duration;
    int is_eligible;
} LeavePeriod;

int hasOverlap(LeavePeriod leaves[], int count, int start, int end) {
    for (int i = 0; i < count; i++) {
        if (!(end < leaves[i].start_day || start > leaves[i].end_day)) {
            return 1;
        }
    }
    return 0;
}

int main() {
    char student_name[60];
    char hostel_block[30];
    int total_days, num_leaves;
    double daily_rate;
    LeavePeriod leaves[MAX_LEAVES];

    printf("==================================================\n");
    printf("     HOSTEL MESS REBATE & BILL CALCULATOR\n");
    printf("==================================================\n");

    printf("Enter Student Name: ");
    fgets(student_name, sizeof(student_name), stdin);
    student_name[strcspn(student_name, "\n")] = '\0';

    printf("Enter Hostel Block: ");
    fgets(hostel_block, sizeof(hostel_block), stdin);
    hostel_block[strcspn(hostel_block, "\n")] = '\0';

    do {
        printf("Enter Total Days in Month (28-31): ");
        scanf("%d", &total_days);
        if (total_days < 28 || total_days > 31) {
            printf("Invalid input. Please enter a value between 28 and 31.\n");
        }
    } while (total_days < 28 || total_days > 31);

    do {
        printf("Enter Daily Mess Rate (INR): ");
        scanf("%lf", &daily_rate);
        if (daily_rate <= 0) {
            printf("Invalid rate. Please enter a positive amount.\n");
        }
    } while (daily_rate <= 0);

    do {
        printf("Enter Number of Leave Periods (0-%d): ", MAX_LEAVES);
        scanf("%d", &num_leaves);
        if (num_leaves < 0 || num_leaves > MAX_LEAVES) {
            printf("Please enter between 0 and %d leave periods.\n", MAX_LEAVES);
        }
    } while (num_leaves < 0 || num_leaves > MAX_LEAVES);

    int eligible_days = 0;
    int ineligible_days = 0;

    for (int i = 0; i < num_leaves; i++) {
        int start, end;
        while (1) {
            printf("\nLeave Period #%d - Enter Start Day and End Day (e.g., 5 10): ", i + 1);
            scanf("%d %d", &start, &end);

            if (start < 1 || end > total_days || start > end) {
                printf("Error: Dates must be between 1 and %d with Start <= End.\n", total_days);
            } else if (hasOverlap(leaves, i, start, end)) {
                printf("Error: Leave dates overlap with an earlier entry. Try again.\n");
            } else {
                break;
            }
        }

        int duration = (end - start) + 1;
        leaves[i].start_day = start;
        leaves[i].end_day = end;
        leaves[i].duration = duration;

        if (duration >= MIN_REBATE_DAYS) {
            leaves[i].is_eligible = 1;
            eligible_days += duration;
        } else {
            leaves[i].is_eligible = 0;
            ineligible_days += duration;
        }
    }

    double gross_charge = total_days * daily_rate;
    double total_rebate = eligible_days * daily_rate;
    double net_payable = gross_charge - total_rebate;

    printf("\n==================================================\n");
    printf("       HOSTEL MESS MONTHLY BILLING RECEIPT\n");
    printf("==================================================\n");
    printf("Student Name          : %s\n", student_name);
    printf("Hostel Block          : %s\n", hostel_block);
    printf("Total Days in Month   : %d\n", total_days);
    printf("Daily Mess Rate       : INR %.2f\n", daily_rate);
    printf("--------------------------------------------------\n");
    printf("Gross Monthly Charge  : INR %.2f\n", gross_charge);
    printf("Eligible Leave Days   : %d days (Rebate Applied)\n", eligible_days);
    printf("Ineligible Leave Days : %d days (< %d days rule)\n", ineligible_days, MIN_REBATE_DAYS);
    printf("Total Rebate Deducted : INR %.2f\n", total_rebate);
    printf("--------------------------------------------------\n");
    printf("NET PAYABLE AMOUNT    : INR %.2f\n", net_payable);
    printf("==================================================\n");

    return 0;
}
