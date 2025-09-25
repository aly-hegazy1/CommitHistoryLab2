#include <iostream>
#include <string>
using namespace std;

struct Commit {
    int hash;
    string message;
    Commit* next;
    Commit(int h, const string& msg) : hash(h), message(msg),
    next(nullptr) {}
};
class CommitHistory {
    private:
        Commit* head;
    public:
        CommitHistory() : head(nullptr) {}
        void commit(const std::string& message); // append
        void log() const;// display all
        void reset(); // Delete last commit
        static CommitHistory merge(const CommitHistory& branch1, const CommitHistory& branch2);
        ~CommitHistory();
    };
void CommitHistory::commit(const std::string& message) {
    int hash = rand() % 10000; // Simulated hash
    Commit* newCommit = new Commit(hash, message);
    if (!head) head = newCommit;    // if the head doesn't exist, then the newCommit is the head
    else { 
        Commit* temp = head;    
        while(temp->next) temp = temp->next; //while there are still elements in the list, assign temp to the next value until you get to the end of the list
        temp->next = newCommit; //when you get to the end, assign your newCommit to the next value after the end 
        }
    }

void CommitHistory::log() const {
    //display all commits with the arrow between them: commit1 <-commit2<-
    Commit* temp = head;
        while (temp != nullptr) { // while something exists
            cout << "[" << temp->hash << "] " << temp->message; // print the random hash and the message that comes with it
            if (temp->next) cout << " <- "; // if something after the node that is printed exists, then put an arrow after it
            temp = temp->next;// continue through the linked list
        }
        cout << endl;
    }
void CommitHistory::reset() {
    // delete the last node, release memory. Display message: Last commit 
    //removed (reset).
    if (head->next == nullptr) {// if the head is the only node
        delete head;
        head = nullptr;// get rid of the head
        cout << "Last commit removed (reset)." << endl;
        return;//exit the function
        }
    Commit* temp = head;
    while (temp->next->next) temp = temp->next;// get to the second to the last element of the list
    delete temp->next;
    temp->next = nullptr;// get rid of the last node
    cout << "Last commit removed (reset)." << endl;
}

CommitHistory CommitHistory::merge(const CommitHistory& branch1, const CommitHistory& branch2) {
    /*
    Create a new linked list that will have a first branch followed by branch 2.
    Create all new nodes so that original branch 1 and branch 2 are not touched.
    Display a message "Branches merged.” when done! Return new branch (linked list)
    */
   CommitHistory merged;
        Commit* temp = branch1.head;//make a new commit object 

        while (temp) {//while there are still more elements in the first list
            merged.commit(temp->message + " (from branch1)");//add the first element from branch1
            temp = temp->next;// continue through the list
        }

        temp = branch2.head;// same as above for the second branch
        while (temp) {
            merged.commit(temp->message + " (from branch2)");
            temp = temp->next;
        }

        cout << "Branches merged." << endl;
        return merged;// return a CommitHistory object as defined by the function declaration 
}

CommitHistory::~CommitHistory() {
    //Release memory
    while (head != nullptr) {//while there is still a node
        Commit* temp = head;
        head = head->next;// move on in the list
        temp = nullptr;// get rid of the previous head
    }
    
}

int main() {
    srand(time(0)); // For random hash generation
    CommitHistory master;
    master.commit("Initial commit");
    master.commit("Add README");
    master.commit("Implement login system");
    CommitHistory featureBranch;
    featureBranch.commit("Start feature X");
    featureBranch.commit("Fix bug in feature X");
    cout << "\n== Master Branch ==";
    master.log();
    cout << "\n== Feature Branch ==";
    featureBranch.log();
    cout << "\n== Reset last commit on master ==";
    master.reset();
    master.log();
    cout << "\n== Merged History ==";
    CommitHistory merged = CommitHistory::merge(master, featureBranch);
    cout << "\n== Reset last commit on merge =="; // added line
    merged.reset();
    merged.log();
    cout << "\n== Master Branch Unchanged after merge==";
    master.log();
    cout << "\n== Feature Branch Unchanged after merge==";
    featureBranch.log();
    return 0;
}
/*
Output
== Master Branch ==[2647] Initial commit <- [5304] Add README <- [5856] Implement login system

== Feature Branch ==[8898] Start feature X <- [555] Fix bug in feature X

== Reset last commit on master ==Last commit removed (reset).
[2647] Initial commit <- [5304] Add README

== Merged History ==Branches merged.

== Reset last commit on merge ==Last commit removed (reset).
[3074] Initial commit (from branch1) <- [6635] Add README (from branch1) <- [8536] Start feature X (from branch2)

== Master Branch Unchanged after merge==[2647] Initial commit <- [5304] Add README

== Feature Branch Unchanged after merge==[8898] Start feature X <- [555] Fix bug in feature X
*/