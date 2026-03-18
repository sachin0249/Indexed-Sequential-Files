#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
using namespace std;

struct Transaction {
    int transID;
    int bookID;
    string borrower;
    string borrowDate;
    string returnDate;
};

struct Index {
    int transID;
    long pos;
};

vector<Index> indexTable;

// Load index from file
void loadIndex() {
    ifstream idx("index.txt");
    Index t;
    while(idx >> t.transID >> t.pos) {
        indexTable.push_back(t);
    }
    idx.close();
}

// Save index to file
void saveIndex() {
    ofstream idx("index.txt");
    for(auto &i : indexTable)
        idx << i.transID << " " << i.pos << endl;
    idx.close();
}

// Add new transaction
void addTransaction() {
    Transaction t;
    cout << "Enter TransID BookID Borrower BorrowDate ReturnDate: ";
    cin >> t.transID >> t.bookID >> t.borrower >> t.borrowDate >> t.returnDate;

    fstream file("transactions.txt", ios::app | ios::out);
    long pos = file.tellp();

    file << t.transID << " " << t.bookID << " "
         << t.borrower << " " << t.borrowDate << " "
         << t.returnDate << endl;

    file.close();

    indexTable.push_back({t.transID, pos});
    sort(indexTable.begin(), indexTable.end(),
         [](Index a, Index b){ return a.transID < b.transID; });

    saveIndex();
}

// Search transaction by ID
void searchTransaction() {
    int id;
    cout << "Enter Transaction ID: ";
    cin >> id;

    for(auto &i : indexTable) {
        if(i.transID == id) {
            ifstream file("transactions.txt");
            file.seekg(i.pos);

            Transaction t;
            file >> t.transID >> t.bookID >> t.borrower
                 >> t.borrowDate >> t.returnDate;

            cout << "\nTransaction Found:\n";
            cout << t.transID << " " << t.bookID << " "
                 << t.borrower << " " << t.borrowDate
                 << " " << t.returnDate << endl;

            file.close();
            return;
        }
    }
    cout << "Transaction not found\n";
}

// Display all transactions
void displayTransactions() {
    ifstream file("transactions.txt");
    Transaction t;

    cout << "\nAll Transactions:\n";
    while(file >> t.transID >> t.bookID >> t.borrower
               >> t.borrowDate >> t.returnDate) {
        cout << t.transID << " " << t.bookID << " "
             << t.borrower << " " << t.borrowDate
             << " " << t.returnDate << endl;
    }
    file.close();
}

int main() {
    loadIndex();

    int choice;
    do {
        cout << "\n1. Add Transaction\n2. Search Transaction\n3. Display All\n4. Exit\nChoice: ";
        cin >> choice;

        switch(choice) {
            case 1: addTransaction(); break;
            case 2: searchTransaction(); break;
            case 3: displayTransactions(); break;
        }
    } while(choice != 4);

    return 0;
}
