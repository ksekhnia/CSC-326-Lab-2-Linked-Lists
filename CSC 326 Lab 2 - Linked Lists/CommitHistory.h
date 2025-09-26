#ifndef COMMITHISTORY_H
#define COMMITHISTORY_H

#include<string> // self-explanatory, #include<string> needs to be included so that string based
// code can actually be implemented properly

struct Commit {
	int hash;
	std::string message;
	Commit* next;

	Commit(int h, const std::string& msg) : hash(h), message(msg), next(nullptr) {}
};

class CommitHistory {
private:

	Commit* head;

public:

	CommitHistory() : head(nullptr) {}

	void commit(const std::string& message); // append
	void log() const;// display all
	void reset(); // Delete last commit
	void gitShow(int hash);
	static CommitHistory merge(const CommitHistory& branch1, const CommitHistory& branch2);

	~CommitHistory();
};

#endif