#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"LinHash.h"
#include"InvDList.h"
#include"structs.h"
#include"mfunc.h"

int keyAmnt;

int main(int argc, char *argv[]){ // TAKE COMMAND LINE ARGUMENTS
    char *votersFile = NULL;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-f") == 0 && i + 1 < argc) { // IF THE FLAG -F IS FOUND, THE NEXT ARGUMENT IS THE FILENAME
            votersFile = argv[i+1];
            i++;
        } else if (strcmp(argv[i], "-b") == 0 && i + 1 < argc) { // IF THE FLAG -B IS FOUND, THE NEXT ARGUMENT IS THE BUCKET ENTRIY AMOUNT
            keyAmnt = atoi(argv[i+1]);
            i++;
        } else { // ERROR MESSAGE FOR INVALID SYNTAX
            printf("INVALID INPUT, TRY: ./mvote -f registeredvoters -b bucketentries\n");
            return 0;
        }
    }

    if (votersFile == NULL || keyAmnt <= 0) { // ERROR MESSAGE FOR NON-VIABLE VARIABLES
        printf("INVALID INPUT, TRY: ./mvote -f registeredvoters -b bucketentries\n");
        return 0;
    }

    FILE *fp = fopen(votersFile, "r");
    if (fp == NULL) {
        printf("ERROR: Could not open file %s\n", votersFile);
        return 0;
    } // FILE HANDLING
    
    LinHash *hash = initHash(); // INITIALIZE HASH TABLE

    ListNode *list = initList(); // INITIALIZE LIST
    

    char line[250];
    while (fgets(line, sizeof(line), fp)) {
        Voter voter;
        sscanf(line, "%d %s %s %d", &voter.PIN, voter.f_name, voter.l_name, &voter.p_code); // ASSIGN FILE VALUES TO VOTER STRUCT
        voter.hasVoted = 'N'; // SET HASVOTED TO NO [DEFAULT]
        insertListVoter(voter, list); // INSERT VOTER INTO LIST
        insertHashVoter(voter, hash); // INSERT VOTER INTO HASH TABLE
    } // READ FILE LINE BY LINE, INSERT VOTERS INTO LIST AND HASH TABLE
    char* arg;
    char input[250];
    while (strcmp(input, "exit") != 0) { // WHILE THE USER DOESN'T ENTER EXIT, ALLOW COMMANDS
        printf("Provide a prompt or exit to terminate program: ");
        fgets(input, sizeof(input), stdin);
        arg = strtok(input, " \n"); // SEPARATE INPUTS BY SPACE OR NEWLINE, CALL WITH NULL TO MOVE ON TO NEXT ARGUMENT
         if (strcmp(arg, "l") == 0) {// IF THE FIRST ARGUMENT IS L, LOOKUP
            int pin;
            arg = strtok(NULL, " \n"); // MOVE TO SECOND ARGUMENT (EXPECTED PIN)
            if (arg == NULL) { // IF THERE IS NO SECOND ARGUMENT, INVALID SYNTAX
                printf("Invalid command syntax.\n");
                continue;
            }
            pin = atoi(arg);
            LookHashPIN(pin, hash);
        } else if (strcmp(arg, "i") == 0) { // IF THE FIRST ARGUMENT IS I, INSERT
            Voter voter;
            arg = strtok(NULL, " \n");
            if (arg == NULL) {
                printf("Invalid command syntax.\n");
                continue;
            }
            voter.PIN = atoi(arg);
            arg = strtok(NULL, " \n");
            if (arg == NULL) {
                printf("Invalid command syntax.\n");
                continue;
            }
            strcpy(voter.f_name,arg);
            arg = strtok(NULL, " \n");
            if (arg == NULL) {
                printf("Invalid command syntax.\n");
                continue;
            }
            strcpy(voter.l_name,arg);
            arg = strtok(NULL, " \n");
            if (arg == NULL) {
                printf("Invalid command syntax.\n");
                continue;
            }
            voter.p_code = atoi(arg);
            voter.hasVoted = 'N';
        } else if (strcmp(arg, "m") == 0) { // IF THE FIRST ARGUMENT IS M, CHANGE VOTER STATE
            int pin;
            arg = strtok(NULL, " \n"); 
            if (arg == NULL) {
                printf("Invalid command syntax.\n");
                continue;
            }
            pin = atoi(arg);
            HasVoted(pin, hash, list);
        } else if (strcmp(arg, "bv") == 0) { // IF THE FIRST ARGUMENT IS BV, CHANGE VOTER STATE FOR MULTIPLE VOTERS IN A FILE
            arg = strtok(NULL, " \n");
            if (arg == NULL) {
                printf("Invalid command syntax.\n");
                continue;
            }
            char *vfile = arg;
            massFileVoted(vfile, hash, list);
        } else if (strcmp(arg, "v") == 0) {  // IF THE FIRST ARGUMENT IS V, PRINT VOTER COUNT
            VoterCount(hash);
        } else if (strcmp(arg, "perc") == 0) { // IF THE FIRST ARGUMENT IS PERC, PRINT VOTE PERCENTAGE
            VotePercentage(hash);
        } else if (strcmp(arg, "z") == 0) {  // IF THE FIRST ARGUMENT IS Z, PRINT VOTER COUNT FOR SPECIFIC POSTAL CODE
            arg = strtok(NULL, " \n");
            if (arg == NULL) {
                printf("Invalid command syntax.\n");
                continue;
            }
            int pcode;
            pcode = atoi(arg);
            searchListPcode(pcode, list);
        } else if (strcmp(arg, "o") == 0) {  // IF THE FIRST ARGUMENT IS O, PRINT VOTER COUNTS IN DESCENDING ORDER FOR ALL POSTAL CODES
            PcodesVoted(list);
        } else if (strcmp(arg, "exit") == 0) { // IF THE FIRST ARGUMENT IS EXIT, EXIT
            break;
        } else {
            printf("Invalid command syntax..\n"); 
        }
    }

    fclose(fp); // CLOSE FILE
    freeHash(hash);
    freeList(list); // FREE ALL ALLOCATED MEMORY
    return 0;
}
