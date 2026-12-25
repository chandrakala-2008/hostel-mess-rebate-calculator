# Hostel Mess Rebate & Bill Calculator

A clean, interactive C console application built with AI-assisted planning and debugging workflows (**IBM Bob**) to automate monthly hostel mess billing and leave rebate calculations for college students.

## Real-World Problem Statement
College hostel students frequently apply for mess fee reductions (rebates) when traveling home during holidays or approved leaves. Manually computing monthly bills across varying month lengths (28–31 days), checking minimum consecutive leave-day rules (3-day threshold), detecting overlapping leave entries, and calculating exact deductions is error-prone and time-consuming for both students and hostel offices.

## Solution Overview
This program automates monthly mess billing and leave validation in a lightweight C console interface:
- **Boundary & Overlap Validation:** Ensures leave dates fall within the valid month range (1–31) and prevents overlapping leave periods.
- **Minimum Threshold Enforcement:** Automatically checks each leave interval against the 3-consecutive-day rule, separating eligible rebate days from ineligible short absences.
- **Itemized Receipt Generation:** Displays gross monthly charges, eligible vs. ineligible leave days, total rebate deducted, and the final net payable amount in INR.

## How IBM Bob Was Used
1. **Architecture & Edge-Case Planning:** Structured modular input validation for calendar boundaries, start/end date order, and interval overlaps.
2. **Code Generation & Refinement:** Generated clean, well-commented standard C code (`mess_rebate.c`) with clear user prompts and formatted billing output.
3. **Documentation:** Produced structured usage instructions and sample test cases.

## How to Compile and Run
### Prerequisites
- Any standard C compiler (such as `gcc`, Clang, or MinGW)

### Commands
```bash
gcc mess_rebate.c -o mess_rebate
./mess_rebate
