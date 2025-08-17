#include"InvDList.h"
#include"structs.h"
#include<stdlib.h>
#include<string.h>
#include<stdio.h>

ListNode *initList(){
    ListNode *list = (ListNode*)malloc(sizeof(ListNode));
    list->pcode = 0;
    list->next = NULL;
    list->nextn = NULL;
    return list;
} // INITILIALIZE LIST

void freeList(ListNode *list) { // ITERATE LIST AND FREE ALL POSTAL NODES AND RESPECTIVE VOTER NODES
    ListNode *temp = list;
    while (temp != NULL) {
        ListNode *next = temp->next;
        Node *tempn = temp->nextn;
        while (tempn != NULL) {
            Node *nextn = tempn->next;
            free(tempn);
            tempn = nextn;
        }
        free(temp);
        temp = next;
    }
}

void insertPcode(int pocode, ListNode *list) { // INSERT POSTAL CODE INTO LIST, NULL ITS VOTERS
    if (list->pcode == 0) {
        list->pcode = pocode;
        return;
    } // FIRST ENTRY
    ListNode *temp = list;
    while (temp->next != NULL) {
        if (temp->pcode == pocode) {
            printf("POSTAL CODE ALREADY WITHIN LIST");
            return; // CHECK AND HANDLE REPEAT ENTRIES
        }
        temp = temp->next;
    }
    ListNode *new = (ListNode*)malloc(sizeof(ListNode));
    new->pcode = pocode;
    new->next = NULL;
    new->nextn = NULL;
    temp->next = new;
}

void insertListVoter(Voter voter, ListNode *list) { // INSERT VOTER INTO LIST
    ListNode *temp = list;
    while (temp->pcode != voter.p_code) {
        if (temp->next == NULL) {
            insertPcode(voter.p_code, list); 
            break;
        } // IF THE POSTAL CODE ISN'T FOUND, ADD IT
        temp = temp->next; // KEEP ITERATING IF FALSE
    }
    Node *new = (Node*)malloc(sizeof(Node));
    new->voter = (Voter*)malloc(sizeof(Voter));
    memcpy(new->voter, &voter, sizeof(Voter));
    new->next = NULL;
    if (temp->nextn == NULL) {
        temp->nextn = new;
    } // IF FIRST ENTRY FOR SPECIFIC POSTAL CODE
    else {
        Node *tempn = temp->nextn;
        while (tempn->next != NULL) {
            tempn = tempn->next;
        }
        tempn->next = new;
    } // IF NOT FIRST ENTRY FOR SPECIFIC POSTAL CODE, ITERATE AND FIND LAST ENTRY
}

Voter* searchListVoter(int PIN, ListNode *list) { // SEARCH FOR VOTER IN LIST
    ListNode *temp = list;
    while (temp != NULL) {
        Node *tempn = temp->nextn;
        while (tempn != NULL) {
            if (tempn->voter->PIN == PIN) {
                return tempn->voter;
            }
            tempn = tempn->next;
        }
        temp = temp->next;
    }
    return NULL;
}

void searchListPcode(int pcode, ListNode *list) { // SEARCH FOR POSTAL CODE IN LIST, PRINT ALL VOTERS AND THE AMOUNT.
    int count = 0;
    ListNode *temp = list;
    while (temp != NULL) {
        if (temp->pcode == pcode) {
            Node *tempn = temp->nextn;
            while (tempn != NULL) {
                printf("%d\n", tempn->voter->PIN);
                tempn = tempn->next;
                count++;
            }
        }
        temp = temp->next;
    }
    printf("Amount of voters in postal code %d: %d\n", pcode, count);
}