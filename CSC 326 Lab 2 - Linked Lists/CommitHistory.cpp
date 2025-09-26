#include "CommitHistory.h"
#include <iostream>

//commit – Simulates git commit
void CommitHistory::commit(const std::string& message) {
	int hash = rand() % 10000; // Simulated hash
	
	//create a new node called newCommit that will contain a hash and a message [Commit(hash, message)]
	//check if there is a head pointer. if there is not, assign the head to newCommit.
	//otherwise, create a temporary pointer (temp) that is equal to the head and traverse through the
	//linked list using a while loop (utilize temp->next). When you cannot do this anymore, assign
	//temp->next to your newCommit

	Commit* newCommit = new Commit(hash, message);
	if (!head) {
		head = newCommit;
		return;
	}
	else {
		Commit* temp = head;
		while (temp->next) {
			temp = temp->next;
		}

		temp->next = newCommit;
	}
}




//log – Show all commits
void CommitHistory::log() const {
	//check if there is a head pointer. if there is none, display that no commits have been made.
	//if there is a head pointer, assign a temporary pointer (temp) to the head. create a while loop
	//that allows you to traverse through the linked list using temp, and print out the commit
	//(hash and message) and the arrow (if temp->next isn't null) before assigning temp to temp->next
	//(again, if temp->next isn't null. same if statement likely i'm just typing as i'm thinking

	if (!head) {
		std::cout << "There are currently no commits. Nothing to display." << std::endl;
		return;
	}
	else {
		Commit* temp = head;
		while (temp) {
			std::cout << temp->hash << "||" << temp->message; //not sure how to separate the hash
			//and message so i opted for this. i hope this is okay???
			if (temp->next != nullptr) {
				std::cout << " <- ";
				temp = temp->next;
			}
		}
		//so that when performing other functions, the text won't stay on the same line
		std::cout << std::endl;
	}
}

//reset – Simulates git reset --hard HEAD~1
void CommitHistory::reset() {
	//check if there is a head pointer. if there is none, display that there is nothing to reset.
	//if there IS a head, but there's nothing that comes after it, delete the head and assign the head
	//to nullptr. otherwise, create two temporary pointers, current, which is initially assigned to the
	//head, and previous, which is assigned to nullptr. these are intialized to mimic what we covered in
	//class with a remove function that deleted a node from a particular position. since we cannot
	//utilize a for loop, as we are removing the very last node in a linked list we don't know the size
	//of, keeping track of the previous and current nodes as we loop through a while loop will achieve
	//a similar effect. loop through the linked list with a while loop [while(current->next)] and keep
	//updating the previous and current nodes. then delete the current node and assign previous->next
	//to nullptr. print the display message "Last commit removed(reset)."
	
	//current = functions as "toDelete". previous = used to assign the previous node to nullptr after
	//current is deleted.
	
	if (!head) {
		std::cout << "There are currently no commits. There is nothing to reset." << std::endl;
		return;
	}
	else if (!head->next) {
		delete head;
		head = nullptr;
		return;
	}
	else {
		Commit* current = head;
		Commit* previous = nullptr;
		while (current->next) {
			previous = current;
			current = current->next;
		}
		delete current;
		previous->next = nullptr;

		std::cout << "Last commit removed(reset)." << std::endl;
	}

}

// function definition of gitShow(int)
void CommitHistory::gitShow(int hash) {
	//loop through linked list with temp, initialized to head. If the hash matches the int value,
	//print the commit. assign temp to temp->next to traverse the linked list. 
	// if temp->hash == hash

	Commit* temp = head;
	while (temp) {
		if (temp->hash == hash) {
			std::cout << "Commit found: " << temp->hash << "||" << temp->message << std::endl;
			return;
		}
		temp = temp->next;
	}

	//what returns if nothing is found
	std::cout << "No commit with matching hash, " << hash << ", found." << std::endl;

}

//merge – Simulates merging two branches
CommitHistory CommitHistory::merge(const CommitHistory& branch1, const CommitHistory& branch2) {
	//create new commit history that serves as a copy of branch1 and branch2
	//then copy all of branch1 (while (temp1)). then do the same for branch 2 (while (temp2)) adding it into the same 
	//commit history linked list.

	CommitHistory mergedCommitHistory;

	Commit* temp1 = branch1.head;
	Commit* temp2 = branch2.head;

	while (temp1) {
		mergedCommitHistory.commit(temp1->message); //since the commit is being copied over, you are not copying over
		//the hash as well, as this will just replace the original two linked lists with the new linked list
		temp1 = temp1->next;
	}

	while (temp2) {
		mergedCommitHistory.commit(temp2->message); //see line 131-132
		temp2 = temp2->next;
	}
}

//Destructor
CommitHistory::~CommitHistory() {
	//create a temporary pointer, del. del will be utilized to delete each head (a "temp" variable,
	//figured that "del" would make it more clear what the purpose of the pointer is though).
	//traverse through the linked list while we have a head and reassign del to the head, then
	//reassign head to head->next and delete del.

	Commit* del;
	while (head) {
		del = head;
		head = head->next;
		delete del;
	}


}