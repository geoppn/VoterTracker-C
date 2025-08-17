#pragma once
#include"structs.h"

ListNode* initList();
void freeList(ListNode*);
void insertPcode(int, ListNode*);
void insertListVoter(Voter, ListNode*);
Voter* searchListVoter(int, ListNode*);
void searchListPcode(int, ListNode*);