/*
 * =====================================================================
 *  GymPro - Gym Membership & Workout Tracker
 * =====================================================================
 *  Author  : Parneet Singh
 *  Course  : Object-Oriented Programming using C++ (LCIT103)
 *  College : Guru Nanak Dev Engineering College (GNDEC), Ludhiana
 *
 *  A menu-driven console application that manages gym members,
 *  membership plans, personal trainers, workout logs and bills.
 *
 *  Written in standard C++ (C++98 compatible). No STL containers
 *  (no vector, no string) are used, so that pointers, arrays of
 *  objects and new/delete are shown clearly.
 *
 *  Compile :  g++ -Wall GymPro.cpp -o GymPro
 *  Run     :  ./GymPro          (Windows: GymPro.exe)
 * =====================================================================
 */

#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
#include <cstdio>
#include <exception>

using namespace std;

const int MAX_MEMBERS   = 50;   // maximum members the gym can hold
const int MAX_EXERCISES = 10;   // maximum exercises in one workout
const char MEMBER_FILE[]  = "members.txt";
const char WORKOUT_FILE[] = "workout_log.txt";


/* =====================================================================
 *  CLASS 1 : GymException
 *  Our own exception class. It inherits from the standard
 *  "exception" class and overrides what() to return our message.
 * ===================================================================== */
class GymException : public exception
{
private:
    char message[100];

public:
    GymException(const char* msg)
    {
        strncpy(message, msg, 99);
        message[99] = '\0';
    }

    // what() is a virtual function of std::exception - we override it
    const char* what() const throw()
    {
        return message;
    }
};


/* =====================================================================
 *  INPUT HELPERS
 *  These read input from the keyboard and THROW an exception
 *  if the user types something wrong (letters instead of numbers,
 *  or a number out of range).
 * ===================================================================== */
int readInt(const char* prompt, int minValue, int maxValue)
{
    int value;
    cout << prompt;
    cin >> value;

    if (cin.eof())                        // no keyboard input left
        throw GymException("No more input available.");
    if (cin.fail())                       // user typed letters
    {
        cin.clear();                      // reset the error state
        cin.ignore(1000, '\n');           // throw away the bad input
        throw GymException("Invalid input! Please enter a number.");
    }
    cin.ignore(1000, '\n');               // remove the leftover Enter key

    if (value < minValue || value > maxValue)
        throw GymException("Number is out of the allowed range.");

    return value;
}

float readFloat(const char* prompt, float minValue, float maxValue)
{
    float value;
    cout << prompt;
    cin >> value;

    if (cin.eof())
        throw GymException("No more input available.");
    if (cin.fail())
    {
        cin.clear();
        cin.ignore(1000, '\n');
        throw GymException("Invalid input! Please enter a number.");
    }
    cin.ignore(1000, '\n');

    if (value < minValue || value > maxValue)
        throw GymException("Value is out of the allowed range.");

    return value;
}

void readText(const char* prompt, char* buffer, int size)
{
    cout << prompt;
    cin.getline(buffer, size);

    if (cin.eof())
        throw GymException("No more input available.");
    if (cin.fail())                       // text was too long
    {
        cin.clear();
        cin.ignore(1000, '\n');
        throw GymException("Text is too long.");
    }
    if (strlen(buffer) == 0)
        throw GymException("Text cannot be empty.");
    if (strchr(buffer, '|') != NULL)      // '|' is used as separator in file
        throw GymException("Character '|' is not allowed.");
}


/* =====================================================================
 *  CLASS 2 : Exercise
 *  One exercise inside a workout, e.g. "Bench Press 3 x 10 @ 40 kg".
 *  Shows: default constructor, parameterized constructor,
 *         throwing an exception from a constructor.
 * ===================================================================== */
class Exercise
{
private:
    char  name[30];
    int   sets;
    int   reps;
    float weight;          // in kg (0 for body-weight exercises)

public:
    // Default constructor
    Exercise()
    {
        strcpy(name, "None");
        sets = 0;
        reps = 0;
        weight = 0;
    }

    // Parameterized constructor
    Exercise(const char* n, int s, int r, float w)
    {
        if (s <= 0 || r <= 0)
            throw GymException("Sets and reps must be more than zero.");
        if (w < 0)
            throw GymException("Weight cannot be negative.");

        strncpy(name, n, 29);
        name[29] = '\0';
        sets = s;
        reps = r;
        weight = w;
    }

    // Volume = total weight lifted in this exercise
    float getVolume() const { return sets * reps * weight; }
    float getWeight() const { return weight; }

    void display() const
    {
        cout << "   - " << left << setw(20) << name
             << sets << " x " << reps << " @ " << weight << " kg" << endl;
    }
};


/* =====================================================================
 *  CLASS 3 : Workout
 *  One workout session = an array of Exercise objects.
 *  Shows: array of objects, operator overloading (+=).
 * ===================================================================== */
class Workout
{
private:
    Exercise list[MAX_EXERCISES];   // array of objects
    int  count;
    char date[15];

public:
    Workout(const char* d)
    {
        count = 0;
        strncpy(date, d, 14);
        date[14] = '\0';
    }

    // OPERATOR OVERLOADING: workout += exercise  adds an exercise
    Workout& operator+=(const Exercise& e)
    {
        if (count >= MAX_EXERCISES)
            throw GymException("A workout can have only 10 exercises.");
        list[count] = e;
        count++;
        return *this;              // 'this' points to the current object
    }

    float totalVolume() const
    {
        float total = 0;
        for (int i = 0; i < count; i++)
            total += list[i].getVolume();
        return total;
    }

    float heaviestLift() const
    {
        float best = 0;
        for (int i = 0; i < count; i++)
            if (list[i].getWeight() > best)
                best = list[i].getWeight();
        return best;
    }

    int getCount() const { return count; }
    const char* getDate() const { return date; }

    void display() const
    {
        cout << "  Workout on " << date << " (" << count << " exercises)" << endl;
        for (int i = 0; i < count; i++)
            list[i].display();
        cout << "  Total volume: " << totalVolume() << " kg" << endl;
    }
};


/* =====================================================================
 *  CLASS 4 : Member   (ABSTRACT BASE CLASS)
 *  Every member of the gym. It has PURE VIRTUAL functions, so we
 *  can never create a plain "Member" object - only its children.
 *
 *  Shows: private / protected / public, static members,
 *         pure virtual + virtual functions, virtual destructor,
 *         function overloading, operator overloading,
 *         friend functions.
 * ===================================================================== */
class Member
{
private:
    // PRIVATE: only Member's own functions (and friends) can use these
    int   totalWorkouts;
    float bestLift;
    float totalVolume;

    static int nextId;          // STATIC: shared by all members

protected:
    // PROTECTED: Member and its child classes can use these
    int  id;
    char name[40];
    int  age;
    int  months;                // months of membership left

    // writes the common part of a record to the file
    void writeCommon(ostream& out) const
    {
        out << getPlanCode() << '|' << id << '|' << name << '|' << age << '|'
            << months << '|' << totalWorkouts << '|' << bestLift << '|'
            << totalVolume;
    }

public:
    static int   totalMembers;  // STATIC data member: count of live members
    static float gstRate;       // STATIC data member: same tax for everyone

    // Parameterized constructor (memberId = 0 means "give a new id")
    Member(int memberId, const char* n, int a, int m)
    {
        // check the data first - throw if it is wrong
        if (a < 14 || a > 80)
            throw GymException("Age must be between 14 and 80.");
        if (m < 1 || m > 24)
            throw GymException("Membership must be 1 to 24 months.");

        if (memberId == 0)
            id = nextId++;
        else
        {
            id = memberId;
            if (memberId >= nextId)          // keep ids unique after loading
                nextId = memberId + 1;
        }
        strncpy(name, n, 39);
        name[39] = '\0';
        age = a;
        months = m;
        totalWorkouts = 0;
        bestLift = 0;
        totalVolume = 0;
        totalMembers++;
    }

    // VIRTUAL DESTRUCTOR: makes sure the child destructor also runs
    // when we "delete" a child object through a Member* pointer
    virtual ~Member()
    {
        totalMembers--;
    }

    // ----- PURE VIRTUAL FUNCTIONS (make this class abstract) -----
    virtual float calculateFee() const = 0;
    virtual const char* getPlanName() const = 0;
    virtual char getPlanCode() const = 0;

    // ----- VIRTUAL FUNCTIONS (children may override) -----
    virtual void display() const
    {
        cout << "  ID       : " << id << endl
             << "  Name     : " << name << endl
             << "  Age      : " << age << endl
             << "  Plan     : " << getPlanName() << endl
             << "  Months   : " << months << endl
             << "  Workouts : " << totalWorkouts
             << " | Best lift: " << bestLift << " kg"
             << " | Total volume: " << totalVolume << " kg" << endl;
    }

    virtual void saveRecord(ostream& out) const
    {
        writeCommon(out);
        out << "|-|0" << endl;       // no trainer, 0 sessions
    }

    // ----- FUNCTION OVERLOADING: two versions of addWorkout() -----
    // Version 1: a full strength workout
    void addWorkout(const Workout& w)
    {
        if (w.getCount() == 0)
            throw GymException("Workout has no exercises.");
        totalWorkouts++;
        totalVolume += w.totalVolume();
        if (w.heaviestLift() > bestLift)
            bestLift = w.heaviestLift();
    }

    // Version 2: only cardio minutes (no weights)
    void addWorkout(int cardioMinutes)
    {
        if (cardioMinutes <= 0)
            throw GymException("Cardio minutes must be more than zero.");
        totalWorkouts++;
    }

    // ----- FUNCTION OVERLOADING: two versions of renew() -----
    void renew(int extraMonths)
    {
        if (extraMonths <= 0)
            throw GymException("Months to renew must be more than zero.");
        months += extraMonths;
    }

    void renew(int extraMonths, const char* coupon)
    {
        renew(extraMonths);                  // reuse version 1
        if (strcmp(coupon, "NEWYEAR") == 0)
        {
            months += 1;                     // coupon gives 1 free month
            cout << "  Coupon applied! 1 free month added." << endl;
        }
        else
            cout << "  Coupon not valid. Renewed without bonus." << endl;
    }

    // used only while loading saved data from the file
    void setProgress(int w, float best, float volume)
    {
        totalWorkouts = w;
        bestLift = best;
        totalVolume = volume;
    }

    // ----- OPERATOR OVERLOADING: compare two members by id -----
    bool operator==(const Member& other) const
    {
        return this->id == other.id;
    }

    int getId() const { return id; }
    const char* getName() const { return name; }

    // ----- STATIC MEMBER FUNCTION: can be called without an object -----
    static int getTotalMembers() { return totalMembers; }

    // ----- FRIEND FUNCTIONS: not members, but can read private data -----
    friend void compareProgress(const Member& a, const Member& b);
    friend ostream& operator<<(ostream& out, const Member& m);
};

// Static data members must be defined once outside the class
int   Member::nextId = 101;
int   Member::totalMembers = 0;
float Member::gstRate = 0.18f;          // 18% GST


// FRIEND FUNCTION 1: compares the PRIVATE progress data of two members
void compareProgress(const Member& a, const Member& b)
{
    cout << "\n  " << left << setw(16) << "Progress"
         << setw(16) << a.name << setw(16) << b.name << endl;
    cout << "  ------------------------------------------------" << endl;
    cout << "  " << setw(16) << "Workouts"
         << setw(16) << a.totalWorkouts << setw(16) << b.totalWorkouts << endl;
    cout << "  " << setw(16) << "Best lift (kg)"
         << setw(16) << a.bestLift << setw(16) << b.bestLift << endl;
    cout << "  " << setw(16) << "Volume (kg)"
         << setw(16) << a.totalVolume << setw(16) << b.totalVolume << endl;

    if (a.totalVolume > b.totalVolume)
        cout << "\n  " << a.name << " is ahead in total volume!" << endl;
    else if (b.totalVolume > a.totalVolume)
        cout << "\n  " << b.name << " is ahead in total volume!" << endl;
    else
        cout << "\n  Both members are equal in total volume." << endl;
}

// FRIEND FUNCTION 2: OPERATOR OVERLOADING of <<  (cout << member)
ostream& operator<<(ostream& out, const Member& m)
{
    out << "  " << left << setw(6) << m.id << setw(20) << m.name
        << setw(16) << m.getPlanName() << setw(8) << m.months
        << "Rs. " << fixed << setprecision(2) << m.calculateFee();
    out.unsetf(ios::fixed);
    out << setprecision(6);
    return out;
}


/* =====================================================================
 *  CLASS 5 : BasicMember   (Member -> BasicMember)
 *  CLASS 6 : StudentMember (Member -> StudentMember)
 *  Together with PremiumMember these show HIERARCHICAL inheritance
 *  (many children from one parent).
 * ===================================================================== */
class BasicMember : public Member
{
public:
    BasicMember(int memberId, const char* n, int a, int m)
        : Member(memberId, n, a, m) { }     // call parent constructor

    // FUNCTION OVERRIDING of the pure virtual functions
    float calculateFee() const { return 1000.0f * months; }
    const char* getPlanName() const { return "Basic"; }
    char getPlanCode() const { return 'B'; }
};

class StudentMember : public Member
{
public:
    StudentMember(int memberId, const char* n, int a, int m)
        : Member(memberId, n, a, m)
    {
        if (a > 25)
            throw GymException("Student plan is only for age 25 and below.");
    }

    float calculateFee() const { return 1000.0f * months * 0.70f; }   // 30% off
    const char* getPlanName() const { return "Student"; }
    char getPlanCode() const { return 'S'; }
};


/* =====================================================================
 *  CLASS 7 : PremiumMember (Member -> PremiumMember)
 *  Premium gets steam room + diet plan, so it costs 1.5 times.
 * ===================================================================== */
class PremiumMember : public Member
{
public:
    PremiumMember(int memberId, const char* n, int a, int m)
        : Member(memberId, n, a, m) { }

    float calculateFee() const { return 1500.0f * months; }
    const char* getPlanName() const { return "Premium"; }
    char getPlanCode() const { return 'P'; }

    // overriding display(): call the parent version, then add more
    void display() const
    {
        Member::display();
        cout << "  Extras   : Steam room, Diet plan" << endl;
    }
};


/* =====================================================================
 *  CLASS 8 : Coaching
 *  Personal trainer details. Not a member by itself - it is a
 *  second parent class for PTMember (MULTIPLE inheritance).
 * ===================================================================== */
class Coaching
{
protected:
    char  trainerName[30];
    int   sessions;
    float ratePerSession;

public:
    Coaching(const char* trainer, int s)
    {
        if (s < 1 || s > 30)
            throw GymException("Trainer sessions must be 1 to 30.");
        strncpy(trainerName, trainer, 29);
        trainerName[29] = '\0';
        sessions = s;
        ratePerSession = 300.0f;
    }

    float coachingFee() const { return sessions * ratePerSession; }

    void showCoaching() const
    {
        cout << "  Trainer  : " << trainerName << " (" << sessions
             << " sessions x Rs. " << ratePerSession << ")" << endl;
    }
};


/* =====================================================================
 *  CLASS 9 : PTMember  (Personal Training Member)
 *
 *  MULTILEVEL inheritance : Member -> PremiumMember -> PTMember
 *  MULTIPLE   inheritance : PTMember gets PremiumMember AND Coaching
 * ===================================================================== */
class PTMember : public PremiumMember, public Coaching
{
public:
    PTMember(int memberId, const char* n, int a, int m,
             const char* trainer, int s)
        : PremiumMember(memberId, n, a, m), Coaching(trainer, s) { }

    // fee = premium fee + trainer fee
    float calculateFee() const
    {
        return PremiumMember::calculateFee() + coachingFee();
    }
    const char* getPlanName() const { return "Premium + PT"; }
    char getPlanCode() const { return 'T'; }

    void display() const
    {
        PremiumMember::display();
        showCoaching();
    }

    void saveRecord(ostream& out) const
    {
        writeCommon(out);
        out << '|' << trainerName << '|' << sessions << endl;
    }
};


/* =====================================================================
 *  CLASS 10 : Gym
 *  Manages all members using an ARRAY OF POINTERS (Member*).
 *  Each member is created with "new" and removed with "delete".
 *  Also handles all FILE HANDLING.
 * ===================================================================== */
class Gym
{
private:
    Member* members[MAX_MEMBERS];   // array of pointers to objects
    int count;
    char gymName[40];

public:
    Gym(const char* n)
    {
        strncpy(gymName, n, 39);
        gymName[39] = '\0';
        count = 0;
        loadFromFile();
    }

    // DESTRUCTOR: free all the memory we took with "new"
    ~Gym()
    {
        for (int i = 0; i < count; i++)
            delete members[i];      // virtual destructor runs correctly
        cout << "  All member records released from memory." << endl;
    }

    const char* getName() const { return gymName; }

    void addMember(Member* m)
    {
        if (count >= MAX_MEMBERS)
        {
            delete m;
            throw GymException("Gym is full. Cannot add more members.");
        }
        members[count] = m;
        count++;
    }

    // returns pointer to the member, or throws if not found
    Member* findMember(int id)
    {
        for (int i = 0; i < count; i++)
            if (members[i]->getId() == id)
                return members[i];
        throw GymException("No member found with this ID.");
    }

    void removeMember(int id)
    {
        Member* m = findMember(id);        // throws if not found
        for (int i = 0; i < count; i++)
        {
            if (members[i] == m)
            {
                cout << "  Removed: " << m->getName() << endl;
                delete members[i];         // free the memory
                for (int j = i; j < count - 1; j++)
                    members[j] = members[j + 1];   // shift left
                count--;
                return;
            }
        }
    }

    void showAll() const
    {
        if (count == 0)
        {
            cout << "  No members yet." << endl;
            return;
        }
        cout << "  " << left << setw(6) << "ID" << setw(20) << "Name"
             << setw(16) << "Plan" << setw(8) << "Months" << "Fee" << endl;
        cout << "  ------------------------------------------------------------" << endl;
        for (int i = 0; i < count; i++)
            cout << *members[i] << endl;   // overloaded << operator
    }

    // RUN-TIME POLYMORPHISM: calculateFee() of the correct child runs
    // even though we only have Member* pointers
    void showStatistics() const
    {
        float revenue = 0;
        int basic = 0, student = 0, premium = 0, pt = 0;

        for (int i = 0; i < count; i++)
        {
            revenue += members[i]->calculateFee();
            switch (members[i]->getPlanCode())
            {
                case 'B': basic++;   break;
                case 'S': student++; break;
                case 'P': premium++; break;
                case 'T': pt++;      break;
            }
        }
        cout << "  Total members (static count): " << Member::getTotalMembers() << endl;
        cout << "  Basic: " << basic << " | Student: " << student
             << " | Premium: " << premium << " | Premium + PT: " << pt << endl;
        cout << "  Expected revenue (before GST): Rs. "
             << fixed << setprecision(2) << revenue << endl;
        cout.unsetf(ios::fixed);
        cout << setprecision(6);
    }

    // FILE HANDLING: write the bill of one member to a text file
    void generateBill(int id)
    {
        Member* m = findMember(id);
        float fee   = m->calculateFee();
        float gst   = fee * Member::gstRate;
        float total = fee + gst;

        char fileName[30];
        snprintf(fileName, sizeof(fileName), "bill_%d.txt", id);
        ofstream fout(fileName);
        if (!fout)
            throw GymException("Could not create the bill file.");

        fout << fixed << setprecision(2);
        fout << "========== " << gymName << " ==========" << endl;
        fout << "Member ID : " << m->getId() << endl;
        fout << "Name      : " << m->getName() << endl;
        fout << "Plan      : " << m->getPlanName() << endl;
        fout << "Fee       : Rs. " << fee << endl;
        fout << "GST (18%) : Rs. " << gst << endl;
        fout << "Total     : Rs. " << total << endl;
        fout << "=====================================" << endl;
        fout.close();

        // read the same file back and print it (file READING)
        ifstream fin(fileName);
        char line[100];
        cout << endl;
        while (fin.getline(line, 100))
            cout << "  " << line << endl;
        fin.close();
        cout << "  (Bill saved to " << fileName << ")" << endl;
    }

    // FILE HANDLING: append one workout to the log file
    void logWorkoutToFile(const Member* m, const Workout& w)
    {
        ofstream fout(WORKOUT_FILE, ios::app);     // app = add at end
        if (!fout)
            throw GymException("Could not open the workout log file.");
        fout << m->getId() << '|' << m->getName() << '|' << w.getDate() << '|'
             << w.getCount() << " exercises|" << w.totalVolume() << " kg" << endl;
        fout.close();
    }

    // FILE HANDLING: read the workout log of one member
    void showWorkoutHistory(int id)
    {
        findMember(id);                            // throws if not found
        ifstream fin(WORKOUT_FILE);
        if (!fin)
        {
            cout << "  No workouts have been logged yet." << endl;
            return;
        }
        char line[200];
        int  found = 0;
        while (fin.getline(line, 200))
        {
            int recordId = 0;
            sscanf(line, "%d", &recordId);         // first number = member id
            if (recordId == id)
            {
                cout << "  " << line << endl;
                found++;
            }
        }
        fin.close();
        if (found == 0)
            cout << "  No workouts logged for this member." << endl;
    }

    // FILE HANDLING: write all members to members.txt
    void saveToFile() const
    {
        ofstream fout(MEMBER_FILE);
        if (!fout)
            throw GymException("Could not open the members file for writing.");
        for (int i = 0; i < count; i++)
            members[i]->saveRecord(fout);          // virtual: right version runs
        fout.close();
        cout << "  " << count << " records saved to " << MEMBER_FILE << endl;
    }

    // FILE HANDLING: read all members back from members.txt
    void loadFromFile()
    {
        ifstream fin(MEMBER_FILE);
        if (!fin)
            return;                                // first run: no file yet

        char line[200];
        int loaded = 0;
        while (fin.getline(line, 200))
        {
            char  code, name[40], trainer[30];
            int   id, age, months, workouts, sessions;
            float best, volume;

            // split the line at each '|'
            int fields = sscanf(line, "%c|%d|%39[^|]|%d|%d|%d|%f|%f|%29[^|]|%d",
                                &code, &id, name, &age, &months,
                                &workouts, &best, &volume, trainer, &sessions);
            if (fields != 10)
                continue;                          // skip a broken line

            try
            {
                Member* m = NULL;                  // POINTER TO OBJECT
                if (code == 'B')      m = new BasicMember(id, name, age, months);
                else if (code == 'S') m = new StudentMember(id, name, age, months);
                else if (code == 'P') m = new PremiumMember(id, name, age, months);
                else if (code == 'T') m = new PTMember(id, name, age, months, trainer, sessions);

                if (m != NULL)
                {
                    m->setProgress(workouts, best, volume);
                    addMember(m);
                    loaded++;
                }
            }
            catch (GymException& e)
            {
                cout << "  Skipped a bad record: " << e.what() << endl;
            }
        }
        fin.close();
        if (loaded > 0)
            cout << "  " << loaded << " member records loaded from " << MEMBER_FILE << endl;
    }
};


/* =====================================================================
 *  MENU FUNCTIONS  (each one handles one menu option)
 * ===================================================================== */
void registerMember(Gym* gym)
{
    char name[40];
    readText("  Enter name: ", name, 40);
    int age    = readInt("  Enter age (14-80): ", 14, 80);
    cout << "  Plans: 1. Basic (Rs.1000/month)  2. Student (30% off, age <= 25)" << endl
         << "         3. Premium (Rs.1500/month) 4. Premium + Personal Trainer" << endl;
    int plan   = readInt("  Choose plan (1-4): ", 1, 4);
    if (plan == 2 && age > 25)
        throw GymException("Student plan is only for age 25 and below.");
    int months = readInt("  Months (1-24): ", 1, 24);

    Member* m = NULL;                     // base class pointer
    if (plan == 1)
        m = new BasicMember(0, name, age, months);       // DYNAMIC MEMORY
    else if (plan == 2)
        m = new StudentMember(0, name, age, months);
    else if (plan == 3)
        m = new PremiumMember(0, name, age, months);
    else
    {
        char trainer[30];
        readText("  Trainer name: ", trainer, 30);
        int sessions = readInt("  Trainer sessions (1-30): ", 1, 30);
        m = new PTMember(0, name, age, months, trainer, sessions);
    }

    gym->addMember(m);
    cout << "\n  Member registered! ID = " << m->getId() << endl;
    cout << "  Fee for " << months << " month(s): Rs. " << m->calculateFee() << endl;
}

void logWorkout(Gym* gym)
{
    int id = readInt("  Enter member ID: ", 1, 99999);
    Member* m = gym->findMember(id);
    cout << "  Logging workout for " << m->getName() << endl;
    cout << "  1. Strength workout   2. Cardio only" << endl;
    int type = readInt("  Choose (1-2): ", 1, 2);

    if (type == 2)
    {
        int minutes = readInt("  Cardio minutes (1-300): ", 1, 300);
        m->addWorkout(minutes);                  // overloaded version 2
        cout << "  Cardio session of " << minutes << " minutes logged." << endl;
        return;
    }

    char date[15];
    readText("  Date (DD-MM-YYYY): ", date, 15);
    Workout w(date);
    int n = readInt("  How many exercises (1-10)? ", 1, 10);

    for (int i = 1; i <= n; i++)
    {
        char exName[30];
        cout << "  Exercise " << i << endl;
        readText("    Name: ", exName, 30);
        int sets     = readInt("    Sets: ", 1, 20);
        int reps     = readInt("    Reps: ", 1, 100);
        float weight = readFloat("    Weight in kg (0 for body weight): ", 0, 500);
        w += Exercise(exName, sets, reps, weight);   // overloaded += operator
    }

    m->addWorkout(w);                            // overloaded version 1
    gym->logWorkoutToFile(m, w);
    cout << endl;
    w.display();
    cout << "  Workout saved to " << WORKOUT_FILE << endl;
}

void renewMembership(Gym* gym)
{
    int id = readInt("  Enter member ID: ", 1, 99999);
    Member* m = gym->findMember(id);
    int extra = readInt("  Months to add (1-12): ", 1, 12);
    cout << "  Have a coupon code? (1 = Yes, 2 = No): ";
    int choice = readInt("", 1, 2);

    if (choice == 1)
    {
        char coupon[20];
        readText("  Enter coupon: ", coupon, 20);
        m->renew(extra, coupon);                 // overloaded version 2
    }
    else
        m->renew(extra);                         // overloaded version 1

    cout << "  Membership renewed for " << m->getName() << endl;
}

void compareMembers(Gym* gym)
{
    int id1 = readInt("  Enter first member ID: ", 1, 99999);
    int id2 = readInt("  Enter second member ID: ", 1, 99999);
    Member* a = gym->findMember(id1);
    Member* b = gym->findMember(id2);

    if (*a == *b)                                // overloaded == operator
        throw GymException("Please choose two different members.");

    compareProgress(*a, *b);                     // friend function
}


/* =====================================================================
 *  MAIN FUNCTION
 * ===================================================================== */
int main()
{
    cout << "\n=============================================" << endl;
    cout << "     GymPro - Gym Membership & Workout Tracker" << endl;
    cout << "=============================================" << endl;

    Gym* gym = new Gym("Iron Temple Fitness");   // pointer to object + new
    int choice = -1;

    while (choice != 0)
    {
        cout << "\n------------- MAIN MENU -------------" << endl;
        cout << "  1. Register new member" << endl;
        cout << "  2. View all members" << endl;
        cout << "  3. Search member by ID" << endl;
        cout << "  4. Log a workout" << endl;
        cout << "  5. View workout history" << endl;
        cout << "  6. Renew membership" << endl;
        cout << "  7. Generate bill" << endl;
        cout << "  8. Compare progress of two members" << endl;
        cout << "  9. Remove member" << endl;
        cout << " 10. Gym statistics" << endl;
        cout << " 11. Save records to file" << endl;
        cout << "  0. Save and exit" << endl;
        cout << "-------------------------------------" << endl;

        // EXCEPTION HANDLING: any error inside this block is caught below,
        // so the program never crashes - it just shows the message
        try
        {
            choice = readInt("  Enter your choice: ", 0, 11);
            cout << endl;

            switch (choice)
            {
                case 1: registerMember(gym); break;
                case 2: gym->showAll(); break;
                case 3:
                {
                    int id = readInt("  Enter member ID: ", 1, 99999);
                    Member* m = gym->findMember(id);
                    m->display();            // virtual: right display() runs
                    break;
                }
                case 4: logWorkout(gym); break;
                case 5:
                {
                    int id = readInt("  Enter member ID: ", 1, 99999);
                    gym->showWorkoutHistory(id);
                    break;
                }
                case 6: renewMembership(gym); break;
                case 7:
                {
                    int id = readInt("  Enter member ID: ", 1, 99999);
                    gym->generateBill(id);
                    break;
                }
                case 8: compareMembers(gym); break;
                case 9:
                {
                    int id = readInt("  Enter member ID to remove: ", 1, 99999);
                    gym->removeMember(id);
                    break;
                }
                case 10: gym->showStatistics(); break;
                case 11: gym->saveToFile(); break;
                case 0:  gym->saveToFile(); break;
            }
        }
        catch (GymException& e)              // our own errors
        {
            cout << "  Error: " << e.what() << endl;
            choice = -1;                     // stay in the menu

            if (cin.eof())                   // input stream closed: stop safely
            {
                cout << "  Run the program in a terminal to type input." << endl;
                gym->saveToFile();
                choice = 0;
            }
        }
        catch (...)                          // any other unexpected error
        {
            cout << "  An unknown error occurred." << endl;
            choice = -1;
        }
    }

    delete gym;                              // free memory taken with new
    cout << "  Goodbye! Keep training." << endl;
    return 0;
}
