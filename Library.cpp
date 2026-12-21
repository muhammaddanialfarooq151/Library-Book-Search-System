#include <iostream>
#include <string>
#include <chrono>
#include <random>
#include <unordered_set>
#include <fstream>
#include <iomanip>
using namespace std;

// ============ BOOK RECORD ============
struct Book
{
    int bookID;
    string title;
    string author;
    string category;
    bool available;
};

// ============ 1. UNSORTED ARRAY ============
class BookArray
{
private:
    Book *books;
    int count;
    int capacity;

public:
    BookArray(int size = 100000)
    {
        capacity = size;
        count = 0;
        books = new Book[capacity];
    }

    ~BookArray()
    {
        delete[] books;
    }

    bool insert(Book b)
    {
        if (count == capacity)
            return false;

        books[count] = b;
        count++;
        return true;
    }

    int search(int id)
    {
        for (int i = 0; i < count; i++)
        {
            if (books[i].bookID == id)
                return i;
        }
        return -1;
    }

    bool removeBook(int id)
    {
        int index = search(id);

        if (index == -1)
            return false;

        for (int i = index; i < count - 1; i++)
        {
            books[i] = books[i + 1];
        }

        count--;
        return true;
    }

    int getCount()
    {
        return count;
    }

    long long memoryBytes()
    {
        return (long long)capacity * sizeof(Book);
    }
};

// ============ 2. SINGLY LINKED LIST ============
struct ListNode
{
    Book data;
    ListNode *next;

    ListNode(Book b)
    {
        data = b;
        next = nullptr;
    }
};

class BookList
{
private:
    ListNode *head;
    int count;

public:
    BookList()
    {
        head = nullptr;
        count = 0;
    }

    ~BookList()
    {
        ListNode *current = head;

        while (current != nullptr)
        {
            ListNode *nextNode = current->next;
            delete current;
            current = nextNode;
        }
    }

    void insert(Book b)
    {
        ListNode *newNode = new ListNode(b);

        newNode->next = head;
        head = newNode;

        count++;
    }

    bool search(int id)
    {
        ListNode *current = head;

        while (current != nullptr)
        {
            if (current->data.bookID == id)
                return true;

            current = current->next;
        }

        return false;
    }

    bool removeBook(int id)
    {
        ListNode *current = head;
        ListNode *previous = nullptr;

        while (current != nullptr)
        {

            if (current->data.bookID == id)
            {

                if (previous == nullptr)
                    head = current->next;
                else
                    previous->next = current->next;

                delete current;
                count--;

                return true;
            }

            previous = current;
            current = current->next;
        }

        return false;
    }

    int getCount()
    {
        return count;
    }

    long long memoryBytes()
    {
        return (long long)count * sizeof(ListNode);
    }
};

// ============ 3. BINARY SEARCH TREE ============
struct TreeNode
{
    Book data;
    TreeNode *left;
    TreeNode *right;

    TreeNode(Book b)
    {
        data = b;
        left = nullptr;
        right = nullptr;
    }
};

class BookBST
{
private:
    TreeNode *root;
    int count;

    // Insert function
    TreeNode *insertNode(TreeNode *node, Book b)
    {

        if (node == nullptr)
        {
            count++;
            return new TreeNode(b);
        }

        if (b.bookID < node->data.bookID)
            node->left = insertNode(node->left, b);

        else if (b.bookID > node->data.bookID)
            node->right = insertNode(node->right, b);

        return node;
    }

    // Search function
    bool searchNode(TreeNode *node, int id)
    {

        if (node == nullptr)
            return false;

        if (node->data.bookID == id)
            return true;

        if (id < node->data.bookID)
            return searchNode(node->left, id);

        return searchNode(node->right, id);
    }

    // Find minimum value
    TreeNode *minimumNode(TreeNode *node)
    {

        while (node != nullptr && node->left != nullptr)
            node = node->left;

        return node;
    }

    // Delete function
    TreeNode *deleteNode(TreeNode *node, int id)
    {

        if (node == nullptr)
            return node;

        if (id < node->data.bookID)
        {
            node->left = deleteNode(node->left, id);
        }

        else if (id > node->data.bookID)
        {
            node->right = deleteNode(node->right, id);
        }

        else
        {

            // No left child
            if (node->left == nullptr)
            {
                TreeNode *temp = node->right;
                delete node;
                count--;
                return temp;
            }

            // No right child
            else if (node->right == nullptr)
            {
                TreeNode *temp = node->left;
                delete node;
                count--;
                return temp;
            }

            // Two children
            TreeNode *temp = minimumNode(node->right);

            node->data = temp->data;

            node->right = deleteNode(
                node->right,
                temp->data.bookID);
        }

        return node;
    }

    // Clear tree memory
    void clearTree(TreeNode *node)
    {

        if (node == nullptr)
            return;

        clearTree(node->left);
        clearTree(node->right);

        delete node;
    }

public:
    BookBST()
    {
        root = nullptr;
        count = 0;
    }

    ~BookBST()
    {
        clearTree(root);
    }

    void insert(Book b)
    {
        root = insertNode(root, b);
    }

    bool search(int id)
    {
        return searchNode(root, id);
    }

    void removeBook(int id)
    {
        root = deleteNode(root, id);
    }

    int getCount()
    {
        return count;
    }

    long long memoryBytes()
    {
        return (long long)count * sizeof(TreeNode);
    }
};

// ============ DATASET GENERATION ============
Book *generateBooks(int n)
{

    Book *data = new Book[n];

    unordered_set<int> usedIDs;

    random_device rd;
    mt19937 generator(rd());

    uniform_int_distribution<int> idDistribution(
        100000, 999999999);

    for (int i = 0; i < n; i++)
    {

        int newID;

        do
        {
            newID = idDistribution(generator);
        } while (usedIDs.count(newID) != 0);

        usedIDs.insert(newID);

        data[i].bookID = newID;
        data[i].title = "Book_" + to_string(i + 1);
        data[i].author = "Author_" + to_string(i + 1);
        data[i].category = "General";
        data[i].available = true;
    }

    return data;
}

// ============ BENCHMARKING ============
void runBenchmarks()
{

    int sizes[] = {
        10000, 25000, 50000, 100000};

    ofstream csv("benchmark_results.csv");

    csv << "DatasetSize,Structure,Insert_ms,"
        << "Search_1000_ms,Delete_1000_ms,"
        << "EstimatedMemory_MB\n";

    cout << "\n========== BENCHMARK RESULTS ==========\n";

    cout << left
         << setw(12) << "Records"
         << setw(20) << "Structure"
         << setw(14) << "Insert(ms)"
         << setw(16) << "Search(ms)"
         << setw(14) << "Delete(ms)"
         << "Memory(MB)\n";

    for (int s = 0; s < 4; s++)
    {

        int n = sizes[s];

        Book *data = generateBooks(n);

        int testCount = 1000;

        int *searchIDs = new int[testCount];

        // Select search IDs from across the entire dataset
        for (int i = 0; i < testCount; i++)
        {
            int index = (i * (n - 1)) / (testCount - 1);

            searchIDs[i] = data[index].bookID;
        }
        // -------- ARRAY --------

        BookArray array(n);

        auto start = chrono::high_resolution_clock::now();

        for (int i = 0; i < n; i++)
            array.insert(data[i]);

        auto stop = chrono::high_resolution_clock::now();

        double arrayInsert =
            chrono::duration<double, milli>(
                stop - start)
                .count();

        start = chrono::high_resolution_clock::now();

        for (int i = 0; i < testCount; i++)
            array.search(searchIDs[i]);

        stop = chrono::high_resolution_clock::now();

        double arraySearch =
            chrono::duration<double, milli>(
                stop - start)
                .count();

        start = chrono::high_resolution_clock::now();

        for (int i = 0; i < testCount; i++)
            array.removeBook(searchIDs[i]);

        stop = chrono::high_resolution_clock::now();

        double arrayDelete =
            chrono::duration<double, milli>(
                stop - start)
                .count();

        double arrayMemory =
            array.memoryBytes() / (1024.0 * 1024.0);

        // -------- LINKED LIST --------

        BookList list;

        start = chrono::high_resolution_clock::now();

        for (int i = 0; i < n; i++)
            list.insert(data[i]);

        stop = chrono::high_resolution_clock::now();

        double listInsert =
            chrono::duration<double, milli>(
                stop - start)
                .count();

        start = chrono::high_resolution_clock::now();

        for (int i = 0; i < testCount; i++)
            list.search(searchIDs[i]);

        stop = chrono::high_resolution_clock::now();

        double listSearch =
            chrono::duration<double, milli>(
                stop - start)
                .count();

        start = chrono::high_resolution_clock::now();

        for (int i = 0; i < testCount; i++)
            list.removeBook(searchIDs[i]);

        stop = chrono::high_resolution_clock::now();

        double listDelete =
            chrono::duration<double, milli>(
                stop - start)
                .count();

        double listMemory =
            list.memoryBytes() / (1024.0 * 1024.0);

        // -------- BINARY SEARCH TREE --------

        BookBST tree;

        start = chrono::high_resolution_clock::now();

        for (int i = 0; i < n; i++)
            tree.insert(data[i]);

        stop = chrono::high_resolution_clock::now();

        double treeInsert =
            chrono::duration<double, milli>(
                stop - start)
                .count();

        start = chrono::high_resolution_clock::now();

        for (int i = 0; i < testCount; i++)
            tree.search(searchIDs[i]);

        stop = chrono::high_resolution_clock::now();

        double treeSearch =
            chrono::duration<double, milli>(
                stop - start)
                .count();

        start = chrono::high_resolution_clock::now();

        for (int i = 0; i < testCount; i++)
            tree.removeBook(searchIDs[i]);

        stop = chrono::high_resolution_clock::now();

        double treeDelete =
            chrono::duration<double, milli>(
                stop - start)
                .count();

        double treeMemory =
            tree.memoryBytes() / (1024.0 * 1024.0);

        // -------- DISPLAY RESULTS --------

        cout << fixed << setprecision(3);

        cout << left
             << setw(12) << n
             << setw(20) << "Unsorted Array"
             << setw(14) << arrayInsert
             << setw(16) << arraySearch
             << setw(14) << arrayDelete
             << arrayMemory << "\n";

        cout << left
             << setw(12) << ""
             << setw(20) << "Linked List"
             << setw(14) << listInsert
             << setw(16) << listSearch
             << setw(14) << listDelete
             << listMemory << "\n";

        cout << left
             << setw(12) << ""
             << setw(20) << "BST"
             << setw(14) << treeInsert
             << setw(16) << treeSearch
             << setw(14) << treeDelete
             << treeMemory << "\n";

        // Save results in CSV
        csv << n << ",Unsorted Array,"
            << arrayInsert << ","
            << arraySearch << ","
            << arrayDelete << ","
            << arrayMemory << "\n";

        csv << n << ",Linked List,"
            << listInsert << ","
            << listSearch << ","
            << listDelete << ","
            << listMemory << "\n";

        csv << n << ",BST,"
            << treeInsert << ","
            << treeSearch << ","
            << treeDelete << ","
            << treeMemory << "\n";

        delete[] searchIDs;
        delete[] data;
    }

    csv.close();

    cout << "\nCSV file created: benchmark_results.csv\n";
}

// ============ MIXED OPERATIONS BENCHMARK ============
void runMixedOperations()
{
    const int initialCount = 10000;
    const int operationCount = 10000;

    Book *data = generateBooks(initialCount);

    // Create all three structures
    BookArray array(initialCount + operationCount);
    BookList list;
    BookBST tree;

    // Load the same initial records
    for (int i = 0; i < initialCount; i++)
    {
        array.insert(data[i]);
        list.insert(data[i]);
        tree.insert(data[i]);
    }

    cout << "\n========== MIXED OPERATIONS BENCHMARK ==========\n";
    cout << "Initial records: " << initialCount << "\n";
    cout << "Total operations: " << operationCount << "\n";
    cout << "Operation pattern: Search, Insert, Delete\n\n";

    // -------- ARRAY TEST --------
    auto start = chrono::high_resolution_clock::now();

    for (int i = 0; i < operationCount; i++)
    {
        if (i % 3 == 0)
        {
            int id = data[(i * 7919) % initialCount].bookID;
            array.search(id);
        }
        else if (i % 3 == 1)
        {
            Book b;
            b.bookID = 1100000000 + i;
            b.title = "MixedBook";
            b.author = "TestAuthor";
            b.category = "General";
            b.available = true;

            array.insert(b);
        }
        else
        {
            int id = 1100000000 + (i - 1);
            array.removeBook(id);
        }
    }

    auto stop = chrono::high_resolution_clock::now();

    double arrayTime =
        chrono::duration<double, milli>(stop - start).count();

    // -------- LINKED LIST TEST --------
    start = chrono::high_resolution_clock::now();

    for (int i = 0; i < operationCount; i++)
    {
        if (i % 3 == 0)
        {
            int id = data[(i * 7919) % initialCount].bookID;
            list.search(id);
        }
        else if (i % 3 == 1)
        {
            Book b;
            b.bookID = 1100000000 + i;
            b.title = "MixedBook";
            b.author = "TestAuthor";
            b.category = "General";
            b.available = true;

            list.insert(b);
        }
        else
        {
            int id = 1100000000 + (i - 1);
            list.removeBook(id);
        }
    }

    stop = chrono::high_resolution_clock::now();

    double listTime =
        chrono::duration<double, milli>(stop - start).count();

    // -------- BST TEST --------
    start = chrono::high_resolution_clock::now();

    for (int i = 0; i < operationCount; i++)
    {
        if (i % 3 == 0)
        {
            int id = data[(i * 7919) % initialCount].bookID;
            tree.search(id);
        }
        else if (i % 3 == 1)
        {
            Book b;
            b.bookID = 1100000000 + i;
            b.title = "MixedBook";
            b.author = "TestAuthor";
            b.category = "General";
            b.available = true;

            tree.insert(b);
        }
        else
        {
            int id = 1100000000 + (i - 1);
            tree.removeBook(id);
        }
    }

    stop = chrono::high_resolution_clock::now();

    double treeTime =
        chrono::duration<double, milli>(stop - start).count();

    // -------- DISPLAY RESULTS --------
    cout << fixed << setprecision(3);

    cout << left
         << setw(20) << "Structure"
         << setw(18) << "Time(ms)"
         << "Final Records\n";

    cout << setw(20) << "Unsorted Array"
         << setw(18) << arrayTime
         << array.getCount() << "\n";

    cout << setw(20) << "Linked List"
         << setw(18) << listTime
         << list.getCount() << "\n";

    cout << setw(20) << "BST"
         << setw(18) << treeTime
         << tree.getCount() << "\n";

    // Save results separately
    ofstream csv("mixed_operations_results.csv");

    csv << "Structure,Operations,Time_ms,FinalRecords\n";

    csv << "Unsorted Array," << operationCount << ","
        << arrayTime << "," << array.getCount() << "\n";

    csv << "Linked List," << operationCount << ","
        << listTime << "," << list.getCount() << "\n";

    csv << "BST," << operationCount << ","
        << treeTime << "," << tree.getCount() << "\n";

    csv.close();

    delete[] data;

    cout << "\nCSV file created: mixed_operations_results.csv\n";
}
                                 // ============ INTERACTIVE LIBRARY SYSTEM ============

                                 void interactiveMenu()
{

    const int n = 50000;

    cout << "\nGenerating 50,000 books. Please wait...\n";

    Book *data = generateBooks(n);

    BookArray array(n + 1000);
    BookList list;
    BookBST tree;

    // Load same records into all structures
    for (int i = 0; i < n; i++)
    {

        array.insert(data[i]);
        list.insert(data[i]);
        tree.insert(data[i]);
    }

    cout << "Dataset loaded into all three structures.\n";

    int choice;

    do
    {

        cout << "\n===== LIBRARY BOOK SEARCH SYSTEM =====\n";

        cout << "1. Search a book\n";
        cout << "2. Insert a new book\n";
        cout << "3. Delete a book\n";
        cout << "4. Show record counts\n";
        cout << "0. Exit menu\n";

        cout << "Enter choice: ";
        cin >> choice;

        // SEARCH
        if (choice == 1)
        {

            int id;

            cout << "Enter Book ID: ";
            cin >> id;

            cout << "Array: "
                 << (array.search(id) != -1
                         ? "Book Found"
                         : "Not Found")
                 << "\n";

            cout << "Linked List: "
                 << (list.search(id)
                         ? "Book Found"
                         : "Not Found")
                 << "\n";

            cout << "BST: "
                 << (tree.search(id)
                         ? "Book Found"
                         : "Not Found")
                 << "\n";
        }

        // INSERT
        else if (choice == 2)
        {

            Book b;

            cout << "Enter new unique Book ID: ";
            cin >> b.bookID;

            if (array.search(b.bookID) != -1)
            {

                cout << "This ID already exists. "
                     << "Use a different ID.\n";
            }

            else
            {

                cout << "Enter title (one word): ";
                cin >> b.title;

                cout << "Enter author (one word): ";
                cin >> b.author;

                cout << "Enter category (one word): ";
                cin >> b.category;

                b.available = true;

                array.insert(b);
                list.insert(b);
                tree.insert(b);

                cout << "Book inserted into all three structures.\n";
            }
        }

        // DELETE
        else if (choice == 3)
        {

            int id;

            cout << "Enter Book ID to delete: ";
            cin >> id;

            bool found = array.search(id) != -1;

            if (found)
            {

                array.removeBook(id);
                list.removeBook(id);
                tree.removeBook(id);

                cout << "Book deleted from all three structures.\n";
            }

            else
            {

                cout << "Book ID not found.\n";
            }
        }

        // DISPLAY COUNTS
        else if (choice == 4)
        {

            cout << "Array records: "
                 << array.getCount() << "\n";

            cout << "Linked List records: "
                 << list.getCount() << "\n";

            cout << "BST records: "
                 << tree.getCount() << "\n";
        }

        else if (choice != 0)
        {

            cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 0);

    delete[] data;
}

// ============ MAIN FUNCTION ============

int main()
{
    int choice;

    cout << "=====================================\n";
    cout << "       LIBRARY BOOK SEARCH SYSTEM\n";
    cout << "=====================================\n";

    cout << "1. Run performance benchmarks\n";
    cout << "2. Open interactive library system\n";
    cout << "3. Run mixed operations benchmark\n";

    cout << "Enter choice: ";
    cin >> choice;

    if (choice == 1)
    {
        runBenchmarks();
    }
    else if (choice == 2)
    {
        interactiveMenu();
    }
    else if (choice == 3)
    {
        runMixedOperations();
    }
    else
    {
        cout << "Invalid choice.\n";
    }

    return 0;
}
