#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <cstdio>
#include <mysql.h>
#include <cstring>

using namespace std;


// 1. OOP: EXPENSE CLASS 

class Expense {
private:
    int id;
    double amount;
    string category;
    string date; 
    string description;

public:
    //  Constructor
    Expense() {
        id = 0;
        amount = 0.0;
        category = "General";
        date = "";
        description = "";
    }

    // Expense
    Expense(int id, double amount, string category, string date, string description) {
        this->id = id;
        this->amount = amount;
        this->category = category;
        this->date = date;
        this->description = description;
    }

    // Getters
    int getId() { return id; }
    double getAmount() { return amount; }
    string getCategory() { return category; }
    string getDate() { return date; }
    string getDescription() { return description; }

    // Setters 
    void setId(int newId) { id = newId; }
    void setAmount(double newAmount) { if (newAmount >= 0.0) amount = newAmount; }
    void setCategory(string newCat) { if (!newCat.empty()) category = newCat; }
    void setDate(string newDate) { if (!newDate.empty()) date = newDate; }
    void setDescription(string newDesc) { description = newDesc; }

    // Display
    void display() {
        cout << id << "\t"
             << date << "\t"
             << category << "\t\t$"
             << amount << "\t\t"
             << description << endl;
    }
};

// ============================================================================
// 2. DATA STRUCTURE: SINGLY LINKED LIST (SLL) FOR CATEGORIES
// ============================================================================
struct SLLNode {
    string categoryName;
    SLLNode* next;

    SLLNode(string name) {
        categoryName = name;
        next = nullptr;
    }
};

class CategoryList {
private:
    SLLNode* head;

public:
    CategoryList() {
        head = nullptr;
    }

    ~CategoryList() {
        clear();
    }

    void clear() {
        SLLNode* current = head;
        while (current != nullptr) {
            SLLNode* nextNode = current->next;
            delete current;
            current = nextNode;
        }
        head = nullptr;
    }

    // Add unique category to SLL
    void addCategory(string name) {
        if (name.empty()) return;

        // Check if category already exists
        SLLNode* temp = head;
        while (temp != nullptr) {
            if (temp->categoryName == name) return;
            temp = temp->next;
        }

        // Insert at beginning of SLL
        SLLNode* newNode = new SLLNode(name);
        newNode->next = head;
        head = newNode;
    }

    void displayAll() {
        if (head == nullptr) {
            cout << "[No categories recorded yet]\n";
            return;
        }
        cout << "\n--- CATEGORIES LIST (Stored in SLL) ---\n";
        SLLNode* current = head;
        int index = 1;
        while (current != nullptr) {
            cout << index << ". " << current->categoryName << endl;
            current = current->next;
            index++;
        }
        cout << "--------------------------------------\n";
    }
};

// ============================================================================
// 3. DATA STRUCTURE: DOUBLY LINKED LIST (DLL) FOR EXPENSES
// ============================================================================
struct DLLNode {
    Expense data;
    DLLNode* prev;
    DLLNode* next;

    DLLNode(Expense exp) {
        data = exp;
        prev = nullptr;
        next = nullptr;
    }
};

class ExpenseDLL {
private:
    DLLNode* head;
    DLLNode* tail;
    int count;

public:
    ExpenseDLL() {
        head = nullptr;
        tail = nullptr;
        count = 0;
    }

    ~ExpenseDLL() {
        clear();
    }

    void clear() {
        DLLNode* current = head;
        while (current != nullptr) {
            DLLNode* nextNode = current->next;
            delete current;
            current = nextNode;
        }
        head = nullptr;
        tail = nullptr;
        count = 0;
    }

    // Add expense to the end of the Doubly Linked List
    void addLast(Expense exp) {
        DLLNode* newNode = new DLLNode(exp);
        if (head == nullptr) {
            head = newNode;
            tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        count++;
    }

    // Delete node by ID in DLL
    bool removeById(int id) {
        DLLNode* current = head;
        while (current != nullptr) {
            if (current->data.getId() == id) {
                // If it's head
                if (current == head) {
                    head = head->next;
                    if (head != nullptr) head->prev = nullptr;
                    else tail = nullptr;
                }
                // If it's tail
                else if (current == tail) {
                    tail = tail->prev;
                    if (tail != nullptr) tail->next = nullptr;
                    else head = nullptr;
                }
                // Middle node
                else {
                    current->prev->next = current->next;
                    current->next->prev = current->prev;
                }

                delete current;
                count--;
                return true;
            }
            current = current->next;
        }
        return false;
    }

    // Update expense by ID in DLL
    bool updateById(Expense updatedExp) {
        DLLNode* current = head;
        while (current != nullptr) {
            if (current->data.getId() == updatedExp.getId()) {
                current->data = updatedExp;
                return true;
            }
            current = current->next;
        }
        return false;
    }

    // Method Overloading 1: Search by ID (Finds single record)
    Expense* searchExpense(int id) {
        DLLNode* current = head;
        while (current != nullptr) {
            if (current->data.getId() == id) {
                return &(current->data);
            }
            current = current->next;
        }
        return nullptr;
    }

    // Method Overloading 2: Search by Category (Displays all matching)
    void searchExpense(string category) {
        cout << "\nSearch results for category \"" << category << "\":\n";
        cout << "ID\tDate\t\tCategory\tAmount\t\tDescription\n";
        cout << "--------------------------------------------------------------------\n";
        DLLNode* current = head;
        int matches = 0;
        double sum = 0.0;
        while (current != nullptr) {
            if (current->data.getCategory() == category) {
                current->data.display();
                sum += current->data.getAmount();
                matches++;
            }
            current = current->next;
        }
        if (matches == 0) {
            cout << "[No records found for category: " << category << "]\n";
        } else {
            cout << "--------------------------------------------------------------------\n";
            cout << "Found " << matches << " records totaling $" << sum << "\n";
        }
    }

    // Traversal 1: Display Forward (head to tail)
    void displayForward() {
        if (head == nullptr) {
            cout << "\n[No expenses recorded yet]\n";
            return;
        }
        cout << "\n--- ALL EXPENSES (Forward Order - Oldest to Newest) ---\n";
        cout << "ID\tDate\t\tCategory\tAmount\t\tDescription\n";
        cout << "--------------------------------------------------------------------\n";
        DLLNode* current = head;
        double total = 0.0;
        while (current != nullptr) {
            current->data.display();
            total += current->data.getAmount();
            current = current->next;
        }
        cout << "--------------------------------------------------------------------\n";
        cout << "Total (" << count << " expenses): $" << total << "\n";
    }

    // Traversal 2: Display Backward (tail to head) - Demonstrates DLL capability!
    void displayBackward() {
        if (tail == nullptr) {
            cout << "\n[No expenses recorded yet]\n";
            return;
        }
        cout << "\n--- ALL EXPENSES (Backward Order - Newest to Oldest) ---\n";
        cout << "ID\tDate\t\tCategory\tAmount\t\tDescription\n";
        cout << "--------------------------------------------------------------------\n";
        DLLNode* current = tail;
        double total = 0.0;
        while (current != nullptr) {
            current->data.display();
            total += current->data.getAmount();
            current = current->prev;
        }
        cout << "--------------------------------------------------------------------\n";
        cout << "Total (" << count << " expenses): $" << total << "\n";
    }

    // Filter by Date Range (inclusive YYYY-MM-DD)
    void filterByDate(string startDate, string endDate) {
        cout << "\nExpenses from " << startDate << " to " << endDate << ":\n";
        cout << "ID\tDate\t\tCategory\tAmount\t\tDescription\n";
        cout << "--------------------------------------------------------------------\n";
        DLLNode* current = head;
        int matches = 0;
        double sum = 0.0;
        while (current != nullptr) {
            string d = current->data.getDate();
            if (d >= startDate && d <= endDate) {
                current->data.display();
                sum += current->data.getAmount();
                matches++;
            }
            current = current->next;
        }
        if (matches == 0) {
            cout << "[No records found in this date range]\n";
        } else {
            cout << "--------------------------------------------------------------------\n";
            cout << "Total (" << matches << " matching): $" << sum << "\n";
        }
    }

    double getTotalForRange(string startDate, string endDate) {
        DLLNode* current = head;
        double sum = 0.0;
        while (current != nullptr) {
            string d = current->data.getDate();
            if (d >= startDate && d <= endDate) {
                sum += current->data.getAmount();
            }
            current = current->next;
        }
        return sum;
    }

    double getTotal() {
        DLLNode* current = head;
        double sum = 0.0;
        while (current != nullptr) {
            sum += current->data.getAmount();
            current = current->next;
        }
        return sum;
    }

    int getCount() { return count; }
    DLLNode* getHead() { return head; }
};

// ============================================================================
// 4. DATA STRUCTURE: STACK FOR UNDO FUNCTIONALITY
// ============================================================================
struct StackNode {
    Expense data;
    StackNode* next;

    StackNode(Expense exp) {
        data = exp;
        next = nullptr;
    }
};

class ExpenseStack {
private:
    StackNode* topNode;
    int size;

public:
    ExpenseStack() {
        topNode = nullptr;
        size = 0;
    }

    ~ExpenseStack() {
        clear();
    }

    void clear() {
        while (!isEmpty()) {
            Expense dummy;
            pop(dummy);
        }
    }

    bool isEmpty() {
        return topNode == nullptr;
    }

    // Push expense onto stack
    void push(Expense exp) {
        StackNode* newNode = new StackNode(exp);
        newNode->next = topNode;
        topNode = newNode;
        size++;
    }

    // Pop expense from stack (LIFO)
    bool pop(Expense& outExp) {
        if (isEmpty()) return false;
        StackNode* temp = topNode;
        outExp = temp->data;
        topNode = topNode->next;
        delete temp;
        size--;
        return true;
    }

    // Peek top of stack
    bool peek(Expense& outExp) {
        if (isEmpty()) return false;
        outExp = topNode->data;
        return true;
    }

    int getSize() { return size; }
};

// ============================================================================
// 5. DATE HELPER (Using standard time.h / ctime)
// ============================================================================
class DateHelper {
private:
    static bool isLeap(int year) {
        if (year % 400 == 0) return true;
        if (year % 100 == 0) return false;
        return (year % 4 == 0);
    }
    static int daysInMonth(int y, int m) {
        int days[] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
        if (m == 2 && isLeap(y)) return 29;
        if (m >= 1 && m <= 12) return days[m];
        return 0;
    }
public:
    static string getToday() {
        time_t t = time(nullptr);
        tm* now = localtime(&t);
        char buf[32];
        strftime(buf, sizeof(buf), "%Y-%m-%d", now);
        return string(buf);
    }

    static int getYear() {
        time_t t = time(nullptr);
        tm* now = localtime(&t);
        return now->tm_year + 1900;
    }

    static int getMonth() {
        time_t t = time(nullptr);
        tm* now = localtime(&t);
        return now->tm_mon + 1;
    }

    static bool isValidDate(string dateStr) {
        if (dateStr.length() != 10) return false;
        if (dateStr[4] != '-' || dateStr[7] != '-') return false;

        int y = 0, m = 0, d = 0;
        if (sscanf(dateStr.c_str(), "%d-%d-%d", &y, &m, &d) != 3) return false;
        if (y < 1900 || y > 2100) return false;
        if (m < 1 || m > 12) return false;
        if (d < 1 || d > daysInMonth(y, m)) return false;
        return true;
    }

    // Calculate Monday to Sunday boundaries for a reference date
    static void getWeekBounds(string refDate, string& outMon, string& outSun) {
        int y = 0, m = 0, d = 0;
        if (!isValidDate(refDate)) {
            time_t t = time(nullptr);
            tm* now = localtime(&t);
            y = now->tm_year + 1900;
            m = now->tm_mon + 1;
            d = now->tm_mday;
        } else {
            sscanf(refDate.c_str(), "%d-%d-%d", &y, &m, &d);
        }

        tm tinfo = {};
        tinfo.tm_year = y - 1900;
        tinfo.tm_mon = m - 1;
        tinfo.tm_mday = d;
        tinfo.tm_isdst = -1;
        mktime(&tinfo);

        int daysSinceMonday = (tinfo.tm_wday + 6) % 7;
        tinfo.tm_mday -= daysSinceMonday;
        mktime(&tinfo);

        char bufM[32];
        strftime(bufM, sizeof(bufM), "%Y-%m-%d", &tinfo);
        outMon = bufM;

        tinfo.tm_mday += 6;
        mktime(&tinfo);
        char bufS[32];
        strftime(bufS, sizeof(bufS), "%Y-%m-%d", &tinfo);
        outSun = bufS;
    }

    // Get First and Last day of month
    static void getMonthBounds(int year, int month, string& outStart, string& outEnd) {
        char buf1[32], buf2[32];
        snprintf(buf1, sizeof(buf1), "%04d-%02d-01", year, month);
        outStart = buf1;
        int maxD = daysInMonth(year, month);
        snprintf(buf2, sizeof(buf2), "%04d-%02d-%02d", year, month, maxD);
        outEnd = buf2;
    }
};

// ============================================================================
// 6. DATABASE MANAGER (MySQL / MariaDB Connector-C)
// ============================================================================
class DatabaseManager {
private:
    MYSQL* db;
    string host, databaseName, username, password;
    unsigned int port;

    bool run(const string& sql) {
        if (mysql_query(db, sql.c_str()) != 0) {
            cerr << "MySQL error: " << mysql_error(db) << endl;
            return false;
        }
        return true;
    }

    MYSQL_STMT* prepare(const string& sql) {
        MYSQL_STMT* stmt = mysql_stmt_init(db);
        if (!stmt || mysql_stmt_prepare(stmt, sql.c_str(), (unsigned long)sql.size()) != 0) {
            cerr << "MySQL prepare error: " << (stmt ? mysql_stmt_error(stmt) : mysql_error(db)) << endl;
            if (stmt) mysql_stmt_close(stmt);
            return nullptr;
        }
        return stmt;
    }

    static void bindInteger(MYSQL_BIND& b, int* v) {
        memset(&b, 0, sizeof(b)); b.buffer_type = MYSQL_TYPE_LONG; b.buffer = v;
    }
    static void bindDouble(MYSQL_BIND& b, double* v) {
        memset(&b, 0, sizeof(b)); b.buffer_type = MYSQL_TYPE_DOUBLE; b.buffer = v;
    }
    static void bindString(MYSQL_BIND& b, string& v, unsigned long& n) {
        memset(&b, 0, sizeof(b)); b.buffer_type = MYSQL_TYPE_STRING; b.buffer = const_cast<char*>(v.c_str());
        n = (unsigned long)v.size(); b.buffer_length = n; b.length = &n;
    }

public:
    DatabaseManager(string database = "expense_tracker") : db(nullptr), host("localhost"), databaseName(database), username(""), password(""), port(8889) {
        if (const char* v = getenv("EXPENSE_DB_HOST")) host = v;
        if (const char* v = getenv("EXPENSE_DB_NAME")) databaseName = v;
        if (const char* v = getenv("EXPENSE_DB_USER")) username = v;
        if (const char* v = getenv("EXPENSE_DB_PASSWORD")) password = v;
        if (const char* v = getenv("EXPENSE_DB_PORT")) port = (unsigned int)atoi(v);
    }

    ~DatabaseManager() {
        close();
    }

    bool open() {
        if (db != nullptr) return true;
        db = mysql_init(nullptr);
        if (!db) { cerr << "MySQL initialization failed." << endl; return false; }
        if (username.empty()) { cerr << "Set EXPENSE_DB_USER in your local .env file." << endl; return false; }
        if (password.empty()) { cerr << "Set EXPENSE_DB_PASSWORD in your local .env file." << endl; return false; }
        // MAMP's local MySQL server may not offer TLS; this is a loopback-only
        // development connection, so allow the connector to use plain TCP.
        my_bool sslEnforce = 0;
        mysql_optionsv(db, MYSQL_OPT_SSL_ENFORCE, &sslEnforce);
        if (!mysql_real_connect(db, host.c_str(), username.c_str(), password.c_str(), nullptr, port, nullptr, 0)) {
            cerr << "MySQL connection error: " << (db ? mysql_error(db) : "mysql_init failed") << endl;
            return false;
        }
        string sql = "CREATE DATABASE IF NOT EXISTS `" + databaseName + "` CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci";
        if (!run(sql) || mysql_select_db(db, databaseName.c_str()) != 0) { cerr << mysql_error(db) << endl; return false; }
        return true;
    }

    void close() {
        if (db != nullptr) {
            mysql_close(db);
            db = nullptr;
        }
    }

    bool initTables() {
        if (!open()) return false;

        return run("CREATE TABLE IF NOT EXISTS users (user_id INT AUTO_INCREMENT PRIMARY KEY, username VARCHAR(100) NOT NULL UNIQUE, password VARCHAR(255) NOT NULL) ENGINE=InnoDB") &&
          run("CREATE TABLE IF NOT EXISTS expenses (expense_id INT AUTO_INCREMENT PRIMARY KEY, user_id INT NOT NULL, amount DECIMAL(12,2) NOT NULL, category VARCHAR(100) NOT NULL, expense_date DATE NOT NULL, description VARCHAR(500) NOT NULL, INDEX(user_id), FOREIGN KEY(user_id) REFERENCES users(user_id)) ENGINE=InnoDB") &&
          run("CREATE TABLE IF NOT EXISTS budgets (budget_id INT AUTO_INCREMENT PRIMARY KEY, user_id INT NOT NULL, budget_year INT NOT NULL, budget_month INT NOT NULL, budget_amount DECIMAL(12,2) NOT NULL, UNIQUE KEY(user_id,budget_year,budget_month), FOREIGN KEY(user_id) REFERENCES users(user_id)) ENGINE=InnoDB");
    }

    bool registerUser(string username, string password, int& outUserId, string& errorMsg) {
        if (!open()) return false;
        MYSQL_STMT* s=prepare("INSERT INTO users(username,password) VALUES(?,?)"); if(!s)return false;
        MYSQL_BIND b[2]{}; unsigned long n1=(unsigned long)username.size(),n2=(unsigned long)password.size(); bindString(b[0],username,n1);bindString(b[1],password,n2);
        bool ok=mysql_stmt_bind_param(s,b)==0&&mysql_stmt_execute(s)==0;
        if(ok)outUserId=(int)mysql_stmt_insert_id(s); else errorMsg=mysql_stmt_errno(s)==1062?"Username already exists.":mysql_stmt_error(s);
        mysql_stmt_close(s);return ok;
    }

    bool loginUser(string username, string password, int& outUserId) {
        if (!open()) return false;

        MYSQL_STMT*s=prepare("SELECT user_id FROM users WHERE username=? AND password=?");if(!s)return false;
        MYSQL_BIND p[2]{};unsigned long a=username.size(),b=password.size();bindString(p[0],username,a);bindString(p[1],password,b);
        int id=0;MYSQL_BIND r{};bindInteger(r,&id);bool ok=mysql_stmt_bind_param(s,p)==0&&mysql_stmt_execute(s)==0&&mysql_stmt_bind_result(s,&r)==0&&mysql_stmt_store_result(s)==0&&mysql_stmt_fetch(s)==0;if(ok)outUserId=id;mysql_stmt_close(s);return ok;
    }

    bool loadUserExpenses(int userId, ExpenseDLL& dll, CategoryList& categories) {
        if (!open()) return false;
        dll.clear(); MYSQL_STMT*s=prepare("SELECT expense_id,amount,category,DATE_FORMAT(expense_date,'%Y-%m-%d'),description FROM expenses WHERE user_id=? ORDER BY expense_date,expense_id");if(!s)return false;
        MYSQL_BIND p{};bindInteger(p,&userId);if(mysql_stmt_bind_param(s,&p)||mysql_stmt_execute(s)){mysql_stmt_close(s);return false;}
        int id=0;double amount=0;char cat[401]{},date[32]{},desc[2001]{};unsigned long lens[3]{};MYSQL_BIND r[5]{};bindInteger(r[0],&id);bindDouble(r[1],&amount);
        char* bufs[]={cat,date,desc};unsigned long caps[]={400,31,2000};int cols[]={2,3,4};for(int j=0;j<3;j++){r[cols[j]].buffer_type=MYSQL_TYPE_STRING;r[cols[j]].buffer=bufs[j];r[cols[j]].buffer_length=caps[j];r[cols[j]].length=&lens[j];}if(mysql_stmt_bind_result(s,r)){mysql_stmt_close(s);return false;}mysql_stmt_store_result(s);
        while(mysql_stmt_fetch(s)==0){Expense e(id,amount,cat,date,desc);dll.addLast(e);categories.addCategory(cat);}mysql_stmt_close(s);return true;
    }

    bool insertExpense(int userId, Expense& exp) {
        if (!open()) return false;

        MYSQL_STMT*s=prepare("INSERT INTO expenses(user_id,amount,category,expense_date,description) VALUES(?,?,?, ?,?)");if(!s)return false;int uid=userId;double amt=exp.getAmount();string c=exp.getCategory(),d=exp.getDate(),x=exp.getDescription();MYSQL_BIND b[5]{};unsigned long n[3]={c.size(),d.size(),x.size()};bindInteger(b[0],&uid);bindDouble(b[1],&amt);bindString(b[2],c,n[0]);bindString(b[3],d,n[1]);bindString(b[4],x,n[2]);bool ok=!mysql_stmt_bind_param(s,b)&&!mysql_stmt_execute(s);if(ok)exp.setId((int)mysql_stmt_insert_id(s));else cerr<<mysql_stmt_error(s)<<endl;mysql_stmt_close(s);return ok;
    }

    bool updateExpense(int userId, Expense exp) {
        if (!open()) return false;

        MYSQL_STMT*s=prepare("UPDATE expenses SET amount=?,category=?,expense_date=?,description=? WHERE expense_id=? AND user_id=?");if(!s)return false;double a=exp.getAmount();string c=exp.getCategory(),d=exp.getDate(),x=exp.getDescription();int id=exp.getId();MYSQL_BIND b[6]{};unsigned long n[3]={c.size(),d.size(),x.size()};bindDouble(b[0],&a);bindString(b[1],c,n[0]);bindString(b[2],d,n[1]);bindString(b[3],x,n[2]);bindInteger(b[4],&id);bindInteger(b[5],&userId);bool ok=!mysql_stmt_bind_param(s,b)&&!mysql_stmt_execute(s);mysql_stmt_close(s);return ok;
    }

    bool deleteExpense(int userId, int expenseId) {
        if (!open()) return false;

        MYSQL_STMT*s=prepare("DELETE FROM expenses WHERE expense_id=? AND user_id=?");if(!s)return false;MYSQL_BIND b[2]{};bindInteger(b[0],&expenseId);bindInteger(b[1],&userId);bool ok=!mysql_stmt_bind_param(s,b)&&!mysql_stmt_execute(s);mysql_stmt_close(s);return ok;
    }

    bool setBudget(int userId, int year, int month, double amount) {
        if (!open()) return false;

        MYSQL_STMT*s=prepare("INSERT INTO budgets(user_id,budget_year,budget_month,budget_amount) VALUES(?,?,?,?) ON DUPLICATE KEY UPDATE budget_amount=VALUES(budget_amount)");if(!s)return false;MYSQL_BIND b[4]{};bindInteger(b[0],&userId);bindInteger(b[1],&year);bindInteger(b[2],&month);bindDouble(b[3],&amount);bool ok=!mysql_stmt_bind_param(s,b)&&!mysql_stmt_execute(s);mysql_stmt_close(s);return ok;
    }

    bool getBudget(int userId, int year, int month, double& outAmount) {
        if (!open()) return false;

        MYSQL_STMT*s=prepare("SELECT budget_amount FROM budgets WHERE user_id=? AND budget_year=? AND budget_month=?");if(!s)return false;MYSQL_BIND p[3]{};bindInteger(p[0],&userId);bindInteger(p[1],&year);bindInteger(p[2],&month);double val=0;MYSQL_BIND r{};bindDouble(r,&val);bool ok=!mysql_stmt_bind_param(s,p)&&!mysql_stmt_execute(s)&&!mysql_stmt_bind_result(s,&r)&&!mysql_stmt_store_result(s)&&mysql_stmt_fetch(s)==0;outAmount=ok?val:0;mysql_stmt_close(s);return ok;
    }
};

// ============================================================================
// 7. FILE I/O (CSV Export and Import using <fstream>)
// ============================================================================
class FileIO {
public:
    static bool exportToCSV(string filename, ExpenseDLL& dll) {
        ofstream outFile(filename.c_str());
        if (!outFile.is_open()) return false;

        outFile << "expense_id,amount,category,expense_date,description\n";

        DLLNode* current = dll.getHead();
        while (current != nullptr) {
            outFile << current->data.getId() << ","
                    << current->data.getAmount() << ","
                    << current->data.getCategory() << ","
                    << current->data.getDate() << ","
                    << current->data.getDescription() << "\n";
            current = current->next;
        }
        outFile.close();
        return true;
    }

    static bool importFromCSV(string filename, int userId, DatabaseManager& db, ExpenseDLL& dll, CategoryList& cats, int& count) {
        ifstream inFile(filename.c_str());
        if (!inFile.is_open()) return false;

        string line;
        if (!getline(inFile, line)) { // skip header
            inFile.close();
            return false;
        }

        count = 0;
        while (getline(inFile, line)) {
            if (line.empty()) continue;

            // Simple CSV line parse by commas
            size_t p1 = line.find(',');
            if (p1 == string::npos) continue;
            size_t p2 = line.find(',', p1 + 1);
            if (p2 == string::npos) continue;
            size_t p3 = line.find(',', p2 + 1);
            if (p3 == string::npos) continue;
            size_t p4 = line.find(',', p3 + 1);
            if (p4 == string::npos) continue;

            string sAmount = line.substr(p1 + 1, p2 - p1 - 1);
            string cat = line.substr(p2 + 1, p3 - p2 - 1);
            string date = line.substr(p3 + 1, p4 - p3 - 1);
            string desc = line.substr(p4 + 1);

            double amt = atof(sAmount.c_str());
            if (amt <= 0.0 || date.empty()) continue;

            Expense exp(0, amt, cat, date, desc);
            if (db.insertExpense(userId, exp)) {
                dll.addLast(exp);
                cats.addCategory(cat);
                count++;
            }
        }
        inFile.close();
        return true;
    }
};

// ============================================================================
// 8. HELPER: WEEKLY & MONTHLY REPORT SUMMARY
// ============================================================================
void showWeeklyReport(ExpenseDLL& dll, string refDate) {
    string mon, sun;
    DateHelper::getWeekBounds(refDate, mon, sun);

    cout << "\n====================================================\n";
    cout << "  WEEKLY EXPENSE REPORT (" << mon << " to " << sun << ")\n";
    cout << "====================================================\n";

    double weekTotal = dll.getTotalForRange(mon, sun);
    dll.filterByDate(mon, sun);

    cout << "\nWeekly Total Spending: $" << weekTotal << "\n";
    cout << "Daily Average (over 7 days): $" << (weekTotal / 7.0) << "\n";
    cout << "====================================================\n";
}

void showMonthlyBudget(int userId, DatabaseManager& db, ExpenseDLL& dll) {
    int curY = DateHelper::getYear();
    int curM = DateHelper::getMonth();
    double budget = 0.0;
    db.getBudget(userId, curY, curM, budget);

    string startD, endD;
    DateHelper::getMonthBounds(curY, curM, startD, endD);
    double spent = dll.getTotalForRange(startD, endD);

    cout << "\n--- MONTHLY BUDGET (" << curY << "-" << curM << ") ---\n";
    cout << "Monthly Limit:   $" << budget << endl;
    cout << "Spent so far:    $" << spent << endl;

    if (budget > 0.0) {
        double remaining = budget - spent;
        if (remaining >= 0.0) {
            cout << "Remaining:       $" << remaining << " (Within Budget)\n";
        } else {
            cout << "OVER BUDGET BY:  $" << (-remaining) << " [ALERT!]\n";
        }
    } else {
        cout << "[No budget set for this month yet]\n";
    }

    cout << "\nSet or change budget? (y/n): ";
    char c = 'n';
    cin >> c;
    if (c == 'y' || c == 'Y') {
        cout << "Enter new monthly budget ($): ";
        double newB = 0.0;
        cin >> newB;
        if (newB >= 0.0) {
            db.setBudget(userId, curY, curM, newB);
            cout << ">> Budget successfully updated!\n";
        }
    }
}

// Clear cin input buffer
void clearBuffer() {
    cin.clear();
    while (cin.get() != '\n') {}
}

// ============================================================================
// 9. MAIN INTERACTIVE PROGRAM (Pure iostream + Data Structures + MySQL)
// ============================================================================
int main() {
    DatabaseManager db;
    if (!db.open() || !db.initTables()) {
        cerr << "Failed to initialize database!\n";
        return 1;
    }

    ExpenseDLL expenses;      // Doubly Linked List for records
    CategoryList categories;  // Singly Linked List for categories
    ExpenseStack undoStack;   // Stack for undoing last added expense

    int currentUserId = 0;
    string currentUsername = "";

    cout << "====================================================\n";
    cout << "      PERSONAL EXPENSE TRACKING SYSTEM (C++)        \n";
    cout << "   [OOP | SLL | DLL | STACK | FILE I/O | MYSQL]    \n";
    cout << "====================================================\n";

    // --- Authentication Loop ---
    while (currentUserId == 0) {
        cout << "\n[1] Sign In (Login)\n";
        cout << "[2] Create New Account (Register)\n";
        cout << "[0] Exit\n";
        cout << "Choose an option: ";

        int authChoice = -1;
        if (!(cin >> authChoice)) {
            clearBuffer();
            continue;
        }

        if (authChoice == 0) {
            cout << "Goodbye!\n";
            return 0;
        }

        if (authChoice == 1) {
            string u, p;
            cout << "Username: ";
            cin >> u;
            cout << "Password: ";
            cin >> p;

            if (db.loginUser(u, p, currentUserId)) {
                currentUsername = u;
                cout << "\n>> Welcome back, " << currentUsername << "! Login successful.\n";
                db.loadUserExpenses(currentUserId, expenses, categories);
            } else {
                cout << "\n[!] Invalid username or password.\n";
            }
        } else if (authChoice == 2) {
            string u, p, p2;
            cout << "Enter new username: ";
            cin >> u;
            cout << "Enter password: ";
            cin >> p;
            cout << "Confirm password: ";
            cin >> p2;

            if (p != p2) {
                cout << "\n[!] Passwords do not match!\n";
                continue;
            }

            string err;
            if (db.registerUser(u, p, currentUserId, err)) {
                currentUsername = u;
                cout << "\n>> Account registered successfully! Logged in as " << currentUsername << ".\n";
                db.loadUserExpenses(currentUserId, expenses, categories);
            } else {
                cout << "\n[!] Registration failed: " << err << "\n";
            }
        }
    }

    // --- Main Dashboard Menu Loop ---
    int choice = -1;
    while (choice != 0) {
        cout << "\n====================================================\n";
        cout << "  DASHBOARD - User: " << currentUsername 
             << " | Loaded in DLL: " << expenses.getCount() << " | Stack Undo Items: " << undoStack.getSize() << "\n";
        cout << "====================================================\n";
        cout << " 1. Add New Expense (Pushes to Stack for Undo)\n";
        cout << " 2. View All Expenses (Forward DLL - Oldest First)\n";
        cout << " 3. View All Expenses (Backward DLL - Newest First)\n";
        cout << " 4. Search Expense by ID (Method Overloading 1)\n";
        cout << " 5. Search Expense by Category (Method Overloading 2)\n";
        cout << " 6. Filter Expenses by Date (Week / Month / Range)\n";
        cout << " 7. Undo Last Added Expense (Stack LIFO Pop)\n";
        cout << " 8. Update Existing Expense\n";
        cout << " 9. Delete Expense by ID\n";
        cout << "10. View Weekly Report (Monday to Sunday Summary)\n";
        cout << "11. Manage Monthly Budget & View Remaining\n";
        cout << "12. View All Categories (Stored in SLL)\n";
        cout << "13. Export Expenses to CSV (fstream File I/O)\n";
        cout << "14. Import Expenses from CSV (fstream File I/O)\n";
        cout << "15. Logout / Switch User\n";
        cout << " 0. Exit Program\n";
        cout << "----------------------------------------------------\n";
        cout << "Select action (0-15): ";

        if (!(cin >> choice)) {
            clearBuffer();
            continue;
        }

        switch (choice) {
            case 1: { // Add Expense
                double amt = 0.0;
                string cat, date, desc;

                cout << "\n--- ADD NEW EXPENSE ---\n";
                cout << "Amount ($): ";
                while (!(cin >> amt) || amt <= 0.0) {
                    cout << "Enter positive amount: ";
                    clearBuffer();
                }
                clearBuffer();

                cout << "Category (e.g. Food, Transport, Rent): ";
                getline(cin, cat);
                if (cat.empty()) cat = "General";

                cout << "Date (YYYY-MM-DD or press Enter for Today [" << DateHelper::getToday() << "]): ";
                getline(cin, date);
                if (date.empty()) date = DateHelper::getToday();
                while (!DateHelper::isValidDate(date)) {
                    cout << "Invalid date! Use YYYY-MM-DD: ";
                    getline(cin, date);
                }

                cout << "Description: ";
                getline(cin, desc);

                Expense newExp(0, amt, cat, date, desc);
                if (db.insertExpense(currentUserId, newExp)) {
                    expenses.addLast(newExp);
                    categories.addCategory(cat);
                    undoStack.push(newExp); // Push to stack!
                    cout << ">> Expense saved! Database ID: " << newExp.getId() << " (Saved in DLL and Stack)\n";
                }
                break;
            }

            case 2: // View Forward
                expenses.displayForward();
                break;

            case 3: // View Backward (DLL power)
                expenses.displayBackward();
                break;

            case 4: { // Search by ID
                cout << "Enter Expense ID: ";
                int searchId = 0;
                if (cin >> searchId) {
                    Expense* found = expenses.searchExpense(searchId);
                    if (found) {
                        cout << "\n>> Record Found:\n";
                        cout << "ID\tDate\t\tCategory\tAmount\t\tDescription\n";
                        found->display();
                    } else {
                        cout << "[!] No expense found with ID " << searchId << "\n";
                    }
                } else {
                    clearBuffer();
                }
                break;
            }

            case 5: { // Search by Category
                cout << "Enter Category: ";
                clearBuffer();
                string searchCat;
                getline(cin, searchCat);
                expenses.searchExpense(searchCat);
                break;
            }

            case 6: { // Filter by Date
                cout << "\n1. This Week (Monday - Sunday)\n";
                cout << "2. This Month\n";
                cout << "3. Custom Range\n";
                cout << "Choose option (1-3): ";
                int fChoice = 0;
                cin >> fChoice;

                string sD, eD;
                if (fChoice == 1) {
                    DateHelper::getWeekBounds(DateHelper::getToday(), sD, eD);
                } else if (fChoice == 2) {
                    DateHelper::getMonthBounds(DateHelper::getYear(), DateHelper::getMonth(), sD, eD);
                } else if (fChoice == 3) {
                    cout << "Start Date (YYYY-MM-DD): ";
                    cin >> sD;
                    cout << "End Date (YYYY-MM-DD): ";
                    cin >> eD;
                } else {
                    break;
                }

                if (DateHelper::isValidDate(sD) && DateHelper::isValidDate(eD) && sD <= eD) {
                    expenses.filterByDate(sD, eD);
                } else {
                    cout << "[!] Invalid date range!\n";
                }
                break;
            }

            case 7: { // Undo Last Added Expense using Stack
                if (undoStack.isEmpty()) {
                    cout << "[!] Nothing to undo. Stack is empty.\n";
                    break;
                }

                Expense lastExp;
                if (undoStack.pop(lastExp)) {
                    cout << "\nUndoing last added expense:\n";
                    lastExp.display();

                    if (db.deleteExpense(currentUserId, lastExp.getId())) {
                        expenses.removeById(lastExp.getId());
                        cout << ">> Successfully undone! Expense #" << lastExp.getId() << " removed.\n";
                    }
                }
                break;
            }

            case 8: { // Update Expense
                cout << "Enter Expense ID to update: ";
                int editId = 0;
                if (!(cin >> editId)) {
                    clearBuffer();
                    break;
                }

                Expense* existing = expenses.searchExpense(editId);
                if (!existing) {
                    cout << "[!] Expense #" << editId << " not found.\n";
                    break;
                }

                cout << "Current:\n";
                existing->display();

                double newA = 0.0;
                string newC, newD, newDesc;
                cout << "New Amount (or 0 to keep $" << existing->getAmount() << "): ";
                cin >> newA;
                if (newA <= 0.0) newA = existing->getAmount();
                clearBuffer();

                cout << "New Category (press Enter to keep \"" << existing->getCategory() << "\"): ";
                getline(cin, newC);
                if (newC.empty()) newC = existing->getCategory();

                cout << "New Date (press Enter to keep " << existing->getDate() << "): ";
                getline(cin, newD);
                if (newD.empty()) newD = existing->getDate();

                cout << "New Description (press Enter to keep \"" << existing->getDescription() << "\"): ";
                getline(cin, newDesc);
                if (newDesc.empty()) newDesc = existing->getDescription();

                Expense updated(editId, newA, newC, newD, newDesc);
                if (db.updateExpense(currentUserId, updated)) {
                    expenses.updateById(updated);
                    categories.addCategory(newC);
                    cout << ">> Expense #" << editId << " updated successfully!\n";
                }
                break;
            }

            case 9: { // Delete Expense
                cout << "Enter Expense ID to delete: ";
                int delId = 0;
                if (!(cin >> delId)) {
                    clearBuffer();
                    break;
                }

                Expense* existing = expenses.searchExpense(delId);
                if (!existing) {
                    cout << "[!] Expense #" << delId << " not found.\n";
                    break;
                }

                existing->display();
                cout << "Are you sure you want to delete this expense? (y/n): ";
                char c = 'n';
                cin >> c;
                if (c == 'y' || c == 'Y') {
                    if (db.deleteExpense(currentUserId, delId)) {
                        expenses.removeById(delId);
                        cout << ">> Expense #" << delId << " permanently deleted.\n";
                    }
                }
                break;
            }

            case 10: { // Weekly Report
                string refDate;
                cout << "Enter reference date (YYYY-MM-DD) or press Enter for current week: ";
                clearBuffer();
                getline(cin, refDate);
                if (refDate.empty()) refDate = DateHelper::getToday();
                showWeeklyReport(expenses, refDate);
                break;
            }

            case 11: // Monthly Budget
                showMonthlyBudget(currentUserId, db, expenses);
                break;

            case 12: // View SLL Categories
                categories.displayAll();
                break;

            case 13: { // Export CSV
                string fname = "expenses.csv";
                if (FileIO::exportToCSV(fname, expenses)) {
                    cout << ">> Successfully exported to " << fname << " using fstream!\n";
                } else {
                    cout << "[!] Export failed.\n";
                }
                break;
            }

            case 14: { // Import CSV
                string fname = "expenses.csv";
                int imported = 0;
                if (FileIO::importFromCSV(fname, currentUserId, db, expenses, categories, imported)) {
                    cout << ">> Successfully imported " << imported << " records from " << fname << "!\n";
                } else {
                    cout << "[!] Import failed. Make sure " << fname << " exists.\n";
                }
                break;
            }

            case 15: // Logout
                expenses.clear();
                categories.clear();
                undoStack.clear();
                currentUserId = 0;
                currentUsername = "";
                cout << "\nLogged out.\n";
                return main();

            case 0:
                cout << "\nGoodbye!\n";
                break;

            default:
                cout << "Invalid choice.\n";
                break;
        }
    }

    db.close();
    return 0;
}
