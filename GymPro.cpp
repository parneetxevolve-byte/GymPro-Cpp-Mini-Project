// GymPro - Gym Membership & Workout Tracker
// Author : Parneet Singh, B.Tech IT 3rd Sem (IT-B), GNDEC Ludhiana
// Course : Object-Oriented Programming using C++ (LCIT103)
// Compile: g++ -Wall GymPro.cpp -o GymPro     Run: ./GymPro

#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
#include <cstdio>
#include <exception>
using namespace std;

const int MAX_MEMBERS = 50;
const int MAX_EXERCISES = 10;
const char MEMBER_FILE[] = "members.txt";
const char WORKOUT_FILE[] = "workout_log.txt";

// ---------- Class 1: our own exception (single inheritance) ----------
class GymException : public exception
{
    char message[100];
public:
    GymException(const char* msg)
    {
        strncpy(message, msg, 99);
        message[99] = '\0';
    }
    const char* what() const throw() { return message; }   // overriding
};

// ---------- Input helpers: throw an exception on wrong input ----------
void checkInput()
{
    if (cin.eof())
        throw GymException("No more input available.");
    if (cin.fail())                          // letters typed for a number
    {
        cin.clear();
        cin.ignore(1000, '\n');
        throw GymException("Invalid input! Please enter a number.");
    }
    cin.ignore(1000, '\n');
}

int readInt(const char* prompt, int low, int high)
{
    int value;
    cout << prompt;
    cin >> value;
    checkInput();
    if (value < low || value > high)
        throw GymException("Number is out of the allowed range.");
    return value;
}

float readFloat(const char* prompt, float low, float high)
{
    float value;
    cout << prompt;
    cin >> value;
    checkInput();
    if (value < low || value > high)
        throw GymException("Value is out of the allowed range.");
    return value;
}

void readText(const char* prompt, char* text, int size)
{
    cout << prompt;
    cin.getline(text, size);
    if (cin.eof())
        throw GymException("No more input available.");
    if (cin.fail())
    {
        cin.clear();
        cin.ignore(1000, '\n');
        throw GymException("Text is too long.");
    }
    if (strlen(text) == 0)
        throw GymException("Text cannot be empty.");
    if (strchr(text, '|') != NULL)           // '|' separates fields in the file
        throw GymException("Character '|' is not allowed.");
}

// ---------- Class 2: one exercise ----------
class Exercise
{
    char name[30];
    int sets, reps;
    float weight;
public:
    Exercise()                               // default constructor
    {
        strcpy(name, "None");
        sets = reps = 0;
        weight = 0;
    }
    Exercise(const char* n, int s, int r, float w)   // parameterized constructor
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
    float getVolume() const { return sets * reps * weight; }
    float getWeight() const { return weight; }
    void display() const
    {
        cout << "   - " << left << setw(20) << name
             << sets << " x " << reps << " @ " << weight << " kg" << endl;
    }
};

// ---------- Class 3: one workout = array of Exercise objects ----------
class Workout
{
    Exercise list[MAX_EXERCISES];
    int count;
    char date[15];
public:
    Workout(const char* d)
    {
        count = 0;
        strncpy(date, d, 14);
        date[14] = '\0';
    }
    Workout& operator+=(const Exercise& e)   // operator overloading
    {
        if (count >= MAX_EXERCISES)
            throw GymException("A workout can have only 10 exercises.");
        list[count++] = e;
        return *this;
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

// ---------- Class 4: Member (abstract base class) ----------
class Member
{
private:
    int totalWorkouts;
    float bestLift, totalVolume;
    static int nextId;

protected:
    int id, age, months;
    char name[40];

    void writeCommon(ostream& out) const
    {
        out << getPlanCode() << '|' << id << '|' << name << '|' << age << '|'
            << months << '|' << totalWorkouts << '|' << bestLift << '|' << totalVolume;
    }

public:
    static int totalMembers;
    static float gstRate;

    Member(int memberId, const char* n, int a, int m)
    {
        if (a < 14 || a > 80)
            throw GymException("Age must be between 14 and 80.");
        if (m < 1 || m > 24)
            throw GymException("Membership must be 1 to 24 months.");
        if (memberId == 0)
            id = nextId++;
        else
        {
            id = memberId;
            if (memberId >= nextId)
                nextId = memberId + 1;
        }
        strncpy(name, n, 39);
        name[39] = '\0';
        age = a;
        months = m;
        totalWorkouts = 0;
        bestLift = totalVolume = 0;
        totalMembers++;
    }
    virtual ~Member() { totalMembers--; }    // virtual destructor

    // pure virtual functions -> Member is an abstract class
    virtual float calculateFee() const = 0;
    virtual const char* getPlanName() const = 0;
    virtual char getPlanCode() const = 0;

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
        out << "|-|0" << endl;
    }

    // function overloading: addWorkout()
    void addWorkout(const Workout& w)
    {
        if (w.getCount() == 0)
            throw GymException("Workout has no exercises.");
        totalWorkouts++;
        totalVolume += w.totalVolume();
        if (w.heaviestLift() > bestLift)
            bestLift = w.heaviestLift();
    }
    void addWorkout(int cardioMinutes)
    {
        if (cardioMinutes <= 0)
            throw GymException("Cardio minutes must be more than zero.");
        totalWorkouts++;
    }

    // function overloading: renew()
    void renew(int extraMonths)
    {
        if (extraMonths <= 0)
            throw GymException("Months to renew must be more than zero.");
        months += extraMonths;
    }
    void renew(int extraMonths, const char* coupon)
    {
        renew(extraMonths);
        if (strcmp(coupon, "NEWYEAR") == 0)
        {
            months += 1;
            cout << "  Coupon applied! 1 free month added." << endl;
        }
        else
            cout << "  Coupon not valid. Renewed without bonus." << endl;
    }

    void setProgress(int w, float best, float volume)
    {
        totalWorkouts = w;
        bestLift = best;
        totalVolume = volume;
    }

    bool operator==(const Member& other) const { return this->id == other.id; }

    int getId() const { return id; }
    const char* getName() const { return name; }
    static int getTotalMembers() { return totalMembers; }

    friend void compareProgress(const Member& a, const Member& b);
    friend ostream& operator<<(ostream& out, const Member& m);
};

int Member::nextId = 101;
int Member::totalMembers = 0;
float Member::gstRate = 0.18f;

// friend function: reads private progress data of two members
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

// friend function + operator overloading: cout << member
ostream& operator<<(ostream& out, const Member& m)
{
    out << "  " << left << setw(6) << m.id << setw(20) << m.name
        << setw(16) << m.getPlanName() << setw(8) << m.months
        << "Rs. " << fixed << setprecision(2) << m.calculateFee();
    out.unsetf(ios::fixed);
    out << setprecision(6);
    return out;
}

// ---------- Classes 5, 6, 7: hierarchical inheritance from Member ----------
class BasicMember : public Member
{
public:
    BasicMember(int id, const char* n, int a, int m) : Member(id, n, a, m) { }
    float calculateFee() const { return 1000.0f * months; }
    const char* getPlanName() const { return "Basic"; }
    char getPlanCode() const { return 'B'; }
};

class StudentMember : public Member
{
public:
    StudentMember(int id, const char* n, int a, int m) : Member(id, n, a, m)
    {
        if (a > 25)
            throw GymException("Student plan is only for age 25 and below.");
    }
    float calculateFee() const { return 1000.0f * months * 0.70f; }   // 30% off
    const char* getPlanName() const { return "Student"; }
    char getPlanCode() const { return 'S'; }
};

class PremiumMember : public Member
{
public:
    PremiumMember(int id, const char* n, int a, int m) : Member(id, n, a, m) { }
    float calculateFee() const { return 1500.0f * months; }
    const char* getPlanName() const { return "Premium"; }
    char getPlanCode() const { return 'P'; }
    void display() const
    {
        Member::display();
        cout << "  Extras   : Steam room, Diet plan" << endl;
    }
};

// ---------- Class 8: personal trainer details ----------
class Coaching
{
protected:
    char trainerName[30];
    int sessions;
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

// ---------- Class 9: multilevel (Member->PremiumMember->PTMember)
//                    + multiple (PremiumMember + Coaching) ----------
class PTMember : public PremiumMember, public Coaching
{
public:
    PTMember(int id, const char* n, int a, int m, const char* trainer, int s)
        : PremiumMember(id, n, a, m), Coaching(trainer, s) { }
    float calculateFee() const { return PremiumMember::calculateFee() + coachingFee(); }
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

// ---------- Class 10: Gym - array of Member pointers + file handling ----------
class Gym
{
    Member* members[MAX_MEMBERS];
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
    ~Gym()
    {
        for (int i = 0; i < count; i++)
            delete members[i];
        cout << "  All member records released from memory." << endl;
    }

    void addMember(Member* m)
    {
        if (count >= MAX_MEMBERS)
        {
            delete m;
            throw GymException("Gym is full. Cannot add more members.");
        }
        members[count++] = m;
    }

    Member* findMember(int id)
    {
        for (int i = 0; i < count; i++)
            if (members[i]->getId() == id)
                return members[i];
        throw GymException("No member found with this ID.");
    }

    void removeMember(int id)
    {
        Member* m = findMember(id);
        for (int i = 0; i < count; i++)
            if (members[i] == m)
            {
                cout << "  Removed: " << m->getName() << endl;
                delete members[i];
                for (int j = i; j < count - 1; j++)
                    members[j] = members[j + 1];
                count--;
                return;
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
            cout << *members[i] << endl;
    }

    // run-time polymorphism: the right calculateFee() runs for each member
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

    void generateBill(int id)
    {
        Member* m = findMember(id);
        float fee = m->calculateFee();
        float gst = fee * Member::gstRate;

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
        fout << "Total     : Rs. " << fee + gst << endl;
        fout << "=====================================" << endl;
        fout.close();

        ifstream fin(fileName);                // read the bill back
        char line[100];
        cout << endl;
        while (fin.getline(line, 100))
            cout << "  " << line << endl;
        fin.close();
        cout << "  (Bill saved to " << fileName << ")" << endl;
    }

    void logWorkoutToFile(const Member* m, const Workout& w)
    {
        ofstream fout(WORKOUT_FILE, ios::app); // append mode
        if (!fout)
            throw GymException("Could not open the workout log file.");
        fout << m->getId() << '|' << m->getName() << '|' << w.getDate() << '|'
             << w.getCount() << " exercises|" << w.totalVolume() << " kg" << endl;
    }

    void showWorkoutHistory(int id)
    {
        findMember(id);
        ifstream fin(WORKOUT_FILE);
        if (!fin)
        {
            cout << "  No workouts have been logged yet." << endl;
            return;
        }
        char line[200];
        int found = 0;
        while (fin.getline(line, 200))
        {
            int recordId = 0;
            sscanf(line, "%d", &recordId);
            if (recordId == id)
            {
                cout << "  " << line << endl;
                found++;
            }
        }
        if (found == 0)
            cout << "  No workouts logged for this member." << endl;
    }

    void saveToFile() const
    {
        ofstream fout(MEMBER_FILE);
        if (!fout)
            throw GymException("Could not open the members file for writing.");
        for (int i = 0; i < count; i++)
            members[i]->saveRecord(fout);
        cout << "  " << count << " records saved to " << MEMBER_FILE << endl;
    }

    void loadFromFile()
    {
        ifstream fin(MEMBER_FILE);
        if (!fin)
            return;                            // first run: no file yet
        char line[200];
        int loaded = 0;
        while (fin.getline(line, 200))
        {
            char code, name[40], trainer[30];
            int id, age, months, workouts, sessions;
            float best, volume;
            int fields = sscanf(line, "%c|%d|%39[^|]|%d|%d|%d|%f|%f|%29[^|]|%d",
                                &code, &id, name, &age, &months,
                                &workouts, &best, &volume, trainer, &sessions);
            if (fields != 10)
                continue;
            try
            {
                Member* m = NULL;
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
        if (loaded > 0)
            cout << "  " << loaded << " member records loaded from " << MEMBER_FILE << endl;
    }
};

// ---------- Menu operations ----------
void registerMember(Gym* gym)
{
    char name[40];
    readText("  Enter name: ", name, 40);
    int age = readInt("  Enter age (14-80): ", 14, 80);
    cout << "  Plans: 1. Basic (Rs.1000/month)  2. Student (30% off, age <= 25)" << endl
         << "         3. Premium (Rs.1500/month) 4. Premium + Personal Trainer" << endl;
    int plan = readInt("  Choose plan (1-4): ", 1, 4);
    if (plan == 2 && age > 25)
        throw GymException("Student plan is only for age 25 and below.");
    int months = readInt("  Months (1-24): ", 1, 24);

    Member* m;                                 // base class pointer
    if (plan == 1)      m = new BasicMember(0, name, age, months);
    else if (plan == 2) m = new StudentMember(0, name, age, months);
    else if (plan == 3) m = new PremiumMember(0, name, age, months);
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
    Member* m = gym->findMember(readInt("  Enter member ID: ", 1, 99999));
    cout << "  Logging workout for " << m->getName() << endl;
    cout << "  1. Strength workout   2. Cardio only" << endl;
    if (readInt("  Choose (1-2): ", 1, 2) == 2)
    {
        int minutes = readInt("  Cardio minutes (1-300): ", 1, 300);
        m->addWorkout(minutes);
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
        int sets = readInt("    Sets: ", 1, 20);
        int reps = readInt("    Reps: ", 1, 100);
        float weight = readFloat("    Weight in kg (0 for body weight): ", 0, 500);
        w += Exercise(exName, sets, reps, weight);
    }
    m->addWorkout(w);
    gym->logWorkoutToFile(m, w);
    cout << endl;
    w.display();
    cout << "  Workout saved to " << WORKOUT_FILE << endl;
}

void renewMembership(Gym* gym)
{
    Member* m = gym->findMember(readInt("  Enter member ID: ", 1, 99999));
    int extra = readInt("  Months to add (1-12): ", 1, 12);
    if (readInt("  Have a coupon code? (1 = Yes, 2 = No): ", 1, 2) == 1)
    {
        char coupon[20];
        readText("  Enter coupon: ", coupon, 20);
        m->renew(extra, coupon);
    }
    else
        m->renew(extra);
    cout << "  Membership renewed for " << m->getName() << endl;
}

void compareMembers(Gym* gym)
{
    Member* a = gym->findMember(readInt("  Enter first member ID: ", 1, 99999));
    Member* b = gym->findMember(readInt("  Enter second member ID: ", 1, 99999));
    if (*a == *b)
        throw GymException("Please choose two different members.");
    compareProgress(*a, *b);
}

int main()
{
    cout << "\n=============================================" << endl;
    cout << "     GymPro - Gym Membership & Workout Tracker" << endl;
    cout << "=============================================" << endl;

    Gym* gym = new Gym("Iron Temple Fitness");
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

        try
        {
            choice = readInt("  Enter your choice: ", 0, 11);
            cout << endl;
            switch (choice)
            {
                case 1:  registerMember(gym); break;
                case 2:  gym->showAll(); break;
                case 3:  gym->findMember(readInt("  Enter member ID: ", 1, 99999))->display(); break;
                case 4:  logWorkout(gym); break;
                case 5:  gym->showWorkoutHistory(readInt("  Enter member ID: ", 1, 99999)); break;
                case 6:  renewMembership(gym); break;
                case 7:  gym->generateBill(readInt("  Enter member ID: ", 1, 99999)); break;
                case 8:  compareMembers(gym); break;
                case 9:  gym->removeMember(readInt("  Enter member ID to remove: ", 1, 99999)); break;
                case 10: gym->showStatistics(); break;
                case 11:
                case 0:  gym->saveToFile(); break;
            }
        }
        catch (GymException& e)
        {
            cout << "  Error: " << e.what() << endl;
            choice = -1;
            if (cin.eof())                     // input closed: save and stop
            {
                cout << "  Run the program in a terminal to type input." << endl;
                gym->saveToFile();
                choice = 0;
            }
        }
        catch (...)
        {
            cout << "  An unknown error occurred." << endl;
            choice = -1;
        }
    }

    delete gym;
    cout << "  Goodbye! Keep training." << endl;
    return 0;
}
