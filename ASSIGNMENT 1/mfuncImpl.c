#include"mfunc.h"
#include"LinHash.h"
#include"InvDList.h"
#include"structs.h"
#include<stdlib.h>
#include<string.h>
#include<stdio.h>

extern int keyAmnt;

void LookHashPIN(int pin, LinHash *hash) { // LOOKUP VOTER IN HASH TABLE
    Voter *v;
    v= searchHashVoter(pin, hash);
    if (v != NULL) {
        printf("PIN: %d Name: %s Surname: %s Postal Code: %d Has Voted %c \n", v->PIN, v->f_name, v->l_name, v->p_code, v->hasVoted);
    } else {
        printf("Voter not found!\n");
    }
}

void InsertVoter(Voter voter, LinHash *hash, ListNode *list) { // INSERT VOTER INTO LIST AND HASH TABLE
    Voter *v;
    v = searchHashVoter(voter.PIN, hash);
    if (v!=NULL){
        printf("Voter already exists!\n");
        return;
    }
    insertHashVoter(voter, hash);
    insertListVoter(voter, list);
    printf("Voter with PIN: %d inserted successfully!\n", voter.PIN);
}

void HasVoted(int pin, LinHash *hash, ListNode *list) {
    Voter *v;
    Voter *v1;
    v1= searchListVoter(pin, list);
    v = searchHashVoter(pin, hash); // FIND THE ACCORDING VOTER IN BOTH THE LIST AND THE HASH TABLE
    if (v != NULL) {
        if (v->hasVoted == 'Y')
            printf("Voter has already voted.");
        else
            v->hasVoted = 'Y';
            v1->hasVoted = 'Y';
    }
    else{
        printf("Voter not found!\n");
        return;
    }
}

void massFileVoted(char *filename, LinHash *hash, ListNode *list) { // READ FILE AND CHANGE VOTER VOTING STATES ACCORDINGLY
    FILE *fp;
    fp = fopen(filename, "r");
    int pin;
    while (fscanf(fp, "%d", &pin) != EOF) {
        HasVoted(pin, hash, list);
    }
    fclose(fp);
}

int VoterCount(LinHash *hash) { // COUNT THE AMOUNT OF VOTERS THAT HAVE VOTED
    int count = 0;
    for (int i = 0; i < hash->size; i++) {
        Bucket *current = hash->A[i];
        while (current != NULL) {
            for (int j = 0; j < keyAmnt; j++) {
                if (current->data[j].V != NULL && current->data[j].V->hasVoted == 'Y') {
                    count++;
                }
            }
            current = current->next;
        } 
    }
    printf("Amount of people that have voted: %d\n", count);
    return count;
}

void VotePercentage(LinHash *hash){ // PRINT THE VOTE PERCENTAGE
    int count = VoterCount(hash);
    printf("Percentage of voters to non-voters: %.1f%\n",((float)count/(float)(hash->count))*100);
}

void PcodesVoted(ListNode *list) { // PRINT THE POSTAL CODES AND THE AMOUNT OF VOTERS THAT HAVE VOTED IN DESCENDING ORDER
    int numPostalCodes = 0;
    ListNode *temp = list;
    while (temp != NULL) {
        numPostalCodes++;
        temp = temp->next;
    }
    int *postalCodes = (int*)malloc(numPostalCodes * sizeof(int));
    int *voterCounts = (int*)malloc(numPostalCodes * sizeof(int)); // CREATE ARRAYS TO HOLD POSTAL CODES AND VOTER COUNTS
    temp = list;
    int i = 0;
    while (temp != NULL) {
        int count = 0;
        Node *tempn = temp->nextn;
        while (tempn != NULL) {
            if (tempn->voter->hasVoted == 'Y') {
                count++;
            }
            tempn = tempn->next;
        }
        postalCodes[i] = temp->pcode;
        voterCounts[i] = count;
        temp = temp->next;
        i++;
    } // ITERATE ALL PCODES AND THEIR RESPECTIVE VOTERS, COUNTING THE VOTERS THAT HAVE VOTED
    for (int i = 0; i < numPostalCodes - 1; i++) {
        for (int j = i + 1; j < numPostalCodes; j++) {
            if (voterCounts[i] < voterCounts[j]) {
                int tempPostalCode = postalCodes[i];
                postalCodes[i] = postalCodes[j];
                postalCodes[j] = tempPostalCode;
                int tempVoterCount = voterCounts[i];
                voterCounts[i] = voterCounts[j];
                voterCounts[j] = tempVoterCount;
            }
        }
    } // SORT THE POSTAL CODES AND VOTER COUNTS IN DESCENDING ORDER
    for (int i = 0; i < numPostalCodes; i++) {
        printf("Postal code: %d, Voters who have voted: %d\n", postalCodes[i], voterCounts[i]);
    } // PRINT THE POSTAL CODES AND VOTER COUNTS
    free(postalCodes);
    free(voterCounts);
}