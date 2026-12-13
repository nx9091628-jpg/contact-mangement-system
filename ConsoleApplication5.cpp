
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <iomanip>
#include <limits>
#include <cctype>
#include <windows.h>
using namespace std;

enum Color
{
    BLUE = 9, GREEN = 10, CYAN = 11, RED = 12,
    MAGENTA = 13, YELLOW = 14, WHITE = 15, GRAY = 8
};
void setColor(int c) { SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), c); }
void clearScreen() { system("cls"); }
void pause()
{
    setColor(GRAY);
    cout << "\n  Press Enter to continue...";
    cin.get();
}


struct Contact
{
    int id;
    string name;
    string phone;      
    Contact* next;
    Contact(int i, const string& n, const string& p)
        : id(i), name(n), phone(p), next(nullptr) 
    {
    }
};

class HashTable {
    static const int SIZE = 101;
    struct Entry
    {
        Contact* contact;
        Entry* next;
        Entry(Contact* c) : contact(c), next(nullptr) {}
    };
    Entry* table[SIZE];

    int hashFn(const string& key) const
    {
        unsigned long h = 0;
        for (char ch : key) h = h * 31 + (unsigned char)ch;
        return (int)(h % SIZE);
    }

public:
    HashTable() { for (int i = 0; i < SIZE; i++) table[i] = nullptr; }
    ~HashTable() 
    {
        for (int i = 0; i < SIZE; i++) 
        {
            Entry* e = table[i];
            while (e) { Entry* t = e; e = e->next; delete t; }
        }
    }
    void insert(Contact* c)
    {
        int idx = hashFn(c->phone);
        Entry* e = new Entry(c);
        e->next = table[idx];
        table[idx] = e;
    }
    Contact* find(const string& phone) const
    {
        for (Entry* e = table[hashFn(phone)]; e; e = e->next)
            if (e->contact->phone == phone) return e->contact;
        return nullptr;
    }
    bool remove(const string& phone)
    {
        int idx = hashFn(phone);
        Entry* cur = table[idx];
        Entry* prev = nullptr;
        while (cur)
        {
            if (cur->contact->phone == phone)
            {
                if (prev) prev->next = cur->next; else table[idx] = cur->next;
                delete cur;
                return true;
            }
            prev = cur; cur = cur->next;
        }
        return false;
    }
};


class ContactManager 
{
    Contact* head;
    Contact* tail;
    HashTable hash;
    int count;
    int nextId;
    const string FILE_NAME = "contacts.txt";

    static string toLower(string s) 
    {
        for (char& c : s) c = (char)tolower((unsigned char)c);
        return s;
    }

    void appendNode(Contact* c)
    {
        if (!head) head = tail = c;
        else { tail->next = c; tail = c; }
        hash.insert(c);
        count++;
    }

public:
    ContactManager() : head(nullptr), tail(nullptr), count(0), nextId(1) { load(); }
    ~ContactManager() 
    {
        while (head) { Contact* t = head; head = head->next; delete t; }
    }

    int size() const { return count; }

    
    void save() const
    {
        ofstream out(FILE_NAME);
        for (Contact* c = head; c; c = c->next)
            out << c->id << '|' << c->name << '|' << c->phone << '\n';
    }
    void load()
    {
        ifstream in(FILE_NAME);
        if (!in) return;
        string line;
        while (getline(in, line)) 
        {
            stringstream ss(line);
            string sid, name, phone;
            getline(ss, sid, '|');
            getline(ss, name, '|');
            getline(ss, phone, '|');
            if (sid.empty() || phone.empty()) continue;
            int id = stoi(sid);
            appendNode(new Contact(id, name, phone));
            if (id >= nextId) nextId = id + 1;
        }
    }

    
    bool add(const string& name, const string& phone) 
    {
        if (hash.find(phone)) return false;          
        appendNode(new Contact(nextId++, name, phone));
        save();
        return true;
    }

    Contact* searchByPhone(const string& phone) const { return hash.find(phone); }

    
    void searchByName(const string& term, Contact* results[], int& n, int maxN) const 
    {
        n = 0;
        string t = toLower(term);
        for (Contact* c = head; c && n < maxN; c = c->next)
            if (toLower(c->name).find(t) != string::npos) results[n++] = c;
    }

    
    int edit(const string& oldPhone, const string& newName, const string& newPhone)
    {
        Contact* c = hash.find(oldPhone);
        if (!c) return 1;
        if (!newPhone.empty() && newPhone != oldPhone) 
        {
            if (hash.find(newPhone)) return 2;
            hash.remove(oldPhone);
            c->phone = newPhone;
            hash.insert(c);
        }
        if (!newName.empty()) c->name = newName;
        save();
        return 0;
    }

    bool remove(const string& phone)
    {
        Contact* cur = head;
        Contact* prev = nullptr;
        while (cur)
        {
            if (cur->phone == phone) 
            {
                if (prev) prev->next = cur->next; else head = cur->next;
                if (cur == tail) tail = prev;
                hash.remove(phone);
                delete cur;
                count--;
                save();
                return true;
            }
            prev = cur; cur = cur->next;
        }
        return false;
    }

   
    static void printHeader() {
        setColor(CYAN);
        cout << "  +------+--------------------------+------------------+\n";
        cout << "  | ID   | Name                     | Phone            |\n";
        cout << "  +------+--------------------------+------------------+\n";
    }
    static void printRow(const Contact* c) 
    {
        setColor(WHITE);
        string n = c->name.size() > 24 ? c->name.substr(0, 21) + "..." : c->name;
        cout << "  | " << left << setw(4) << c->id
            << " | " << setw(24) << n
            << " | " << setw(16) << c->phone << " |\n";
    }
    static void printFooter() 
    {
        setColor(CYAN);
        cout << "  +------+--------------------------+------------------+\n";
    }
    void displayAll() const
    {
        if (!head) 
        {
            setColor(YELLOW);
            cout << "  No contacts yet.\n";
            return;
        }
        printHeader();
        for (Contact* c = head; c; c = c->next) printRow(c);
        printFooter();
        setColor(GREEN);
        cout << "  Total contacts: " << count << "\n";
    }
};


void banner(const string& title) 
{
    clearScreen();
    setColor( RED );
    cout << "  **************************************************\n";
    setColor(WHITE  );
    cout << "        " << title << "\n";
    setColor( RED );
    cout << "  **************************************************\n\n";
}

string readLine(const string& prompt, int color = WHITE) 
{
    setColor(CYAN);
    cout << "  " << prompt;
    setColor(color);
    string s;
    getline(cin, s);
    
    size_t a = s.find_first_not_of(" \t"), b = s.find_last_not_of(" \t");
    s = (a == string::npos) ? "" : s.substr(a, b - a + 1);
    for (char& c : s) if (c == '|') c = ' ';   // '|' is our file separator
    return s;
}

bool validPhone(const string& p) 
{
    if (p.size() < 7 || p.size() > 15) return false;
    for (size_t i = 0; i < p.size(); i++)
    {
        if (isdigit((unsigned char)p[i])) continue;
        if (i == 0 && p[i] == '+') continue;
        return false;
    }
    return true;
}

void msgOk(const string& m) { setColor(GREEN);  cout << "\n  [OK] " << m << "\n"; }
void msgErr(const string& m) { setColor(RED);    cout << "\n  [ERROR] " << m << "\n"; }
void msgInfo(const string& m) { setColor(YELLOW); cout << "\n  " << m << "\n"; }

// ---------------- Screens ----------------
void welcomeScreen()
{
    clearScreen();
    setColor(GREEN);
    cout << "\n\n";
    cout << "     ##   ##  #######  ##       ####    ####   ###   ###  ####### \n";
    setColor(GREEN);
    cout << "     ##   ##  ##       ##      ##  ##  ##  ##  #### ####  ##     \n";
    setColor(GREEN);
    cout << "     ## # ##  #####    ##      ##      ##  ##  ## ### ##  #####  \n";
    setColor(GREEN);
    cout << "     #######  ##       ##      ##  ##  ##  ##  ##     ##  ##     \n";
    setColor(GREEN);
    cout << "      ## ##   #######  ######   ####    ####   ##     ##  #######\n\n";
    setColor(GREEN);
    cout << "            ***  Welcome to the Contact Management System **  \n";
    setColor(GREEN);
    cout << "                     ( --> Data saved to file <--) \n";
    pause();
}

void addScreen(ContactManager& cm)
{
    banner("ADD NEW CONTACT");
    string name = readLine("Name  : ");
    if (name.empty()) { msgErr("Name cannot be empty."); pause(); return; }
    string phone = readLine("Phone : ");
    if (!validPhone(phone)) 
    {
        msgErr("Invalid phone (7-15 digits, optional leading +).");
        pause(); return;
    }
    if (cm.add(name, phone))
    {
        msgOk("Contact added successfully ");
        setColor(GREEN);
        cout << "  Data is saved\n";
    }
    else
    {
        msgErr("Duplicate! A contact with this phone number already exists.");
    }
    pause();
}

void searchScreen(ContactManager& cm) 
{
    banner("SEARCH CONTACT");
    setColor(WHITE);
    cout << "  1) Search by phone \n";
    cout << "  2) Search by name \n\n";
    string ch = readLine("Choice: ");
    if (ch == "1") 
    {
        string phone = readLine("Phone: ");
        Contact* c = cm.searchByPhone(phone);
        cout << "\n";
        if (c) { ContactManager::printHeader(); ContactManager::printRow(c); ContactManager::printFooter(); }
        else msgErr("Contact not found.");
    }
    else if (ch == "2")
    {
        string term = readLine("Name (or part of it): ");
        Contact* res[100]; int n;
        cm.searchByName(term, res, n, 100);
        cout << "\n";
        if (n == 0) msgErr("No matching contacts.");
        else 
        {
            ContactManager::printHeader();
            for (int i = 0; i < n; i++) ContactManager::printRow(res[i]);
            ContactManager::printFooter();
            setColor(GREEN); cout << "  Found: " << n << "\n";
        }
    }
    else msgErr("Invalid choice.");
    pause();
}

void editScreen(ContactManager& cm)
{
    banner("EDIT CONTACT");
    string phone = readLine("Phone of the contact to edit: ");
    Contact* c = cm.searchByPhone(phone);
    if (!c){ msgErr("Contact not found."); pause(); return; }
    cout << "\n";
    ContactManager::printHeader(); ContactManager::printRow(c); ContactManager::printFooter();
    msgInfo("Leave a field empty to keep the current value.\n");
    string newName = readLine("New name  : ");
    string newPhone = readLine("New phone : ");
    if (!newPhone.empty() && !validPhone(newPhone))
    {
        msgErr("Invalid phone number."); pause(); return;
    }
    int r = cm.edit(phone, newName, newPhone);
    if (r == 0) { msgOk("Contact updated."); setColor(GREEN); cout << "  Data is saved\n"; }
    else if (r == 2) msgErr("Duplicate! That phone number belongs to another contact.");
    else msgErr("Contact not found.");
    pause();
}

void deleteScreen(ContactManager& cm) 
{
    banner("DELETE CONTACT");
    string phone = readLine("Phone of the contact to delete: ");
    Contact* c = cm.searchByPhone(phone);
    if (!c) { msgErr("Contact not found."); pause(); return; }
    cout << "\n";
    ContactManager::printHeader(); ContactManager::printRow(c); ContactManager::printFooter();
    string sure = readLine("\n  Are you sure? (y/n): ", YELLOW);
    if (sure == "y" || sure == "Y")
    {
        cm.remove(phone);
        msgOk("Contact deleted.");
        setColor(GREEN); cout << "  Data is saved\n";
    }
    else msgInfo("Cancelled.");
    pause();
}

void listScreen(ContactManager& cm) 
{
    banner("ALL CONTACTS (FULL RECORD)");
    cm.displayAll();
    pause();
}

int main()
{
    ContactManager cm;
    welcomeScreen();

    while (true)
    {
        banner("CONTACT MANAGEMENT SYSTEM");
        setColor(BLUE );   cout << "   [1]  Add contact\n";
        setColor(BLUE);    cout << "   [2]  Search contact\n";
        setColor(BLUE);  cout << "   [3]  Edit contact\n";
        setColor(BLUE);     cout << "   [4]  Delete contact\n";
        setColor(BLUE); cout << "   [5]  Show all contacts\n";
        setColor(BLUE);    cout << "   [0]  Exit\n\n";
        setColor(BLUE);   cout << "   Contacts stored: " << cm.size() << "\n\n";

        string ch = readLine("Choose an option: ");
        if (ch == "1") addScreen(cm);
        else if (ch == "2") searchScreen(cm);
        else if (ch == "3") editScreen(cm);
        else if (ch == "4") deleteScreen(cm);
        else if (ch == "5") listScreen(cm);
        else if (ch == "0")
        {
            cm.save();
            banner("GOODBYE");
            setColor(GREEN);
            cout << "  Data is saved. See you soon!\n\n";
            setColor(WHITE);
            break;
        }
        else { msgErr("Invalid option."); pause(); }
    }
    return 0;
}


