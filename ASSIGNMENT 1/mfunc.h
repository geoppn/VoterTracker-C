#pragma once
#include"structs.h"

void LookHashPIN(int, LinHash*);
void InsertVoter(Voter, LinHash*, ListNode*);
void HasVoted(int, LinHash*, ListNode*);
void massFileVoted(char*, LinHash*, ListNode*);
int VoterCount(LinHash*);
void VotePercentage(LinHash*);
// pcodevoteramount covered by SearchListPcode
void PcodesVoted(ListNode*);
