//Sonia's Perfect Module 3 (integrated)
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
using namespace std;

bool usdMode = false;
double exchangeRate = 1.0;

const int MAX_HEAP = 500;
const int MAX_AIRPORTS = 50;

enum relationshipType { LESS, GREATER, EQUAL };

void printTimeHHMM(int hour, int minute)
{
    if (hour < 10) cout << "0";
    cout << hour << ":";
    if (minute < 10) cout << "0";
    cout << minute;
}

class Flight
{
private:
    int flightID;
    string source;
    string destination;
    string airline;

    int departureHour;
    int departureMinute;
    int arrivalHour;
    int arrivalMinute;

    int durationHours;
    int durationMinutes;

    double ticketPrice;
    string status;
    int delayMinutes;

    void readTime(string label, int& h, int& m)
    {
        string timeStr;
        bool valid = false;
        while (!valid)
        {
            cout << "Enter " << label << " Time (HH:MM): ";
            cin >> timeStr;
            if (timeStr.length() == 5 && timeStr[2] == ':')
            {
                string hhStr = timeStr.substr(0, 2);
                string mmStr = timeStr.substr(3, 2);
                if (hhStr.find_first_not_of("0123456789") == string::npos &&
                    mmStr.find_first_not_of("0123456789") == string::npos)
                {
                    h = stoi(hhStr);
                    m = stoi(mmStr);
                    if (h >= 0 && h <= 23 && m >= 0 && m <= 59)
                        valid = true;
                    else
                        cout << "Invalid time range! (Hour 0-23, Minute 0-59)\n";
                }
                else
                    cout << "Invalid format! Use HH:MM (e.g., 09:30).\n";
            }
            else
                cout << "Invalid format! Must be HH:MM\n";
        }
    }

public:
    Flight()
    {
        flightID = 0;
        departureHour = departureMinute = 0;
        arrivalHour = arrivalMinute = 0;
        durationHours = durationMinutes = 0;
        ticketPrice = 0;
        status = "Scheduled";
        delayMinutes = 0;
    }

    relationshipType ComparedTo(const Flight& other) const
    {
        if (flightID < other.flightID) return LESS;
        if (flightID > other.flightID) return GREATER;
        return EQUAL;
    }

    int getPriorityScore() const
    {
        int base;
        if (status == "Emergency") base = 300;
        else if (status == "Delayed") base = 200;
        else base = 100;
        return base + delayMinutes;
    }

    int getDepartureMinutes() const
    {
        return departureHour * 60 + departureMinute;
    }

    bool hasHigherPriority(const Flight& other) const
    {
        int p1 = getPriorityScore();
        int p2 = other.getPriorityScore();
        if (p1 != p2) return p1 > p2;

        int d1 = getDepartureMinutes();
        int d2 = other.getDepartureMinutes();
        if (d1 != d2) return d1 < d2;

        return flightID < other.flightID;
    }

    void CalculateDuration()
    {
        int depTotal = departureHour * 60 + departureMinute;
        int arrTotal = arrivalHour * 60 + arrivalMinute;
        if (arrTotal < depTotal) arrTotal += 1440;
        int total = arrTotal - depTotal;
        durationHours = total / 60;
        durationMinutes = total % 60;
    }

    void initialize()
    {
        cout << "Enter Flight ID: "; cin >> flightID;
        cout << "Enter Source: "; cin >> source;
        cout << "Enter Destination: "; cin >> destination;
        cout << "Enter Airline: "; cin >> airline;
        readTime("Departure", departureHour, departureMinute);
        readTime("Arrival", arrivalHour, arrivalMinute);
        cout << "Enter Ticket Price in PKR: "; cin >> ticketPrice;
        CalculateDuration();
        status = "Scheduled";
        delayMinutes = 0;
    }

    void print() const
    {
        cout << "\nFlight ID: " << flightID;
        cout << "\nSource: " << source;
        cout << "\nDestination: " << destination;
        cout << "\nAirline: " << airline;

        cout << "\nDeparture Time: ";
        printTimeHHMM(departureHour, departureMinute);

        cout << "\nArrival Time: ";
        printTimeHHMM(arrivalHour, arrivalMinute);

        cout << "\nDuration: " << durationHours << " hours "
            << durationMinutes << " minutes";

        if (usdMode)
            cout << "\nTicket Price: USD " << ticketPrice / exchangeRate;
        else
            cout << "\nTicket Price: PKR " << ticketPrice;

        cout << "\nStatus: " << status;
        if (status == "Delayed" || status == "Emergency")
            cout << " (delay " << delayMinutes << " min)";
        cout << "\nPriority Score: " << getPriorityScore() << endl;
    }

    int getFlightID() const { return flightID; }
    string getSource() const { return source; }
    string getDestination() const { return destination; }
    string getAirline() const { return airline; }
    string getStatus() const { return status; }
    double getTicketPrice() const { return ticketPrice; }
    int getDepartureHour() const { return departureHour; }
    int getDepartureMinute() const { return departureMinute; }
    int getArrivalHour() const { return arrivalHour; }
    int getArrivalMinute() const { return arrivalMinute; }
    int getDurationHours() const { return durationHours; }
    int getDurationMinutes() const { return durationMinutes; }
    int getDelayMinutes() const { return delayMinutes; }

    void setStatus(string st)
    {
        status = st;
        if (status != "Delayed" && status != "Emergency") delayMinutes = 0;
    }
    void setDelayMinutes(int d) { delayMinutes = d; }

    void setStatusAndDelay(string st, int delay)
    {
        status = st;
        if (st == "Scheduled") delayMinutes = 0;
        else delayMinutes = delay;
    }

    void setFlightData(int id, string src, string dest,
        string air, int dh, int dm,
        int ah, int am, double price,
        string st, int delay)
    {
        flightID = id;
        source = src;
        destination = dest;
        airline = air;
        departureHour = dh;
        departureMinute = dm;
        arrivalHour = ah;
        arrivalMinute = am;
        ticketPrice = price;
        status = st;
        delayMinutes = (st == "Scheduled") ? 0 : delay;
        CalculateDuration();
    }
};

struct Node
{
    Flight info;
    Node* left;
    Node* right;
    Node* parent;
};

class BST
{
private:
    Node* root;

    Node* Search(Node* x, int key) const
    {
        if (x == NULL || x->info.getFlightID() == key)
            return x;
        if (key < x->info.getFlightID())
            return Search(x->left, key);
        return Search(x->right, key);
    }

    void Inorder(Node* x) const
    {
        if (x != NULL)
        {
            Inorder(x->left);
            x->info.print();
            Inorder(x->right);
        }
    }

    Node* Minimum(Node* x) const
    {
        while (x->left != NULL) x = x->left;
        return x;
    }

    void Transplant(Node* u, Node* v)
    {
        if (u->parent == NULL) root = v;
        else if (u == u->parent->left) u->parent->left = v;
        else u->parent->right = v;
        if (v != NULL) v->parent = u->parent;
    }

    void WriteTime(ofstream& fout, int hour, int minute) const
    {
        if (hour < 10) fout << "0";
        fout << hour << ":";
        if (minute < 10) fout << "0";
        fout << minute;
    }

    void SaveRecords(Node* x, ofstream& fout) const
    {
        if (x != NULL)
        {
            SaveRecords(x->left, fout);
            fout << x->info.getFlightID() << ","
                << x->info.getSource() << ","
                << x->info.getDestination() << ","
                << x->info.getAirline() << ",";
            WriteTime(fout, x->info.getDepartureHour(), x->info.getDepartureMinute());
            fout << ",";
            WriteTime(fout, x->info.getArrivalHour(), x->info.getArrivalMinute());
            fout << ",";
            fout << x->info.getDurationHours() << ":";
            if (x->info.getDurationMinutes() < 10) fout << "0";
            fout << x->info.getDurationMinutes() << "/";
            double duration = x->info.getDurationHours() + x->info.getDurationMinutes() / 60.0;
            fout << duration << ","
                << x->info.getTicketPrice() << ","
                << x->info.getStatus() << ","
                << x->info.getDelayMinutes() << endl;
            SaveRecords(x->right, fout);
        }
    }

    void Destroy(Node* x)
    {
        if (x != NULL)
        {
            Destroy(x->left);
            Destroy(x->right);
            delete x;
        }
    }

public:
    BST() { root = NULL; }
    ~BST() { Destroy(root); }

    bool Insert(Node* z)
    {
        Node* y = NULL;
        Node* x = root;
        while (x != NULL)
        {
            y = x;
            if (z->info.ComparedTo(x->info) == LESS)
                x = x->left;
            else if (z->info.ComparedTo(x->info) == GREATER)
                x = x->right;
            else
            {
                cout << "Duplicate Flight ID! Not inserted.\n";
                delete z;
                return false;
            }
        }
        z->parent = y;
        if (y == NULL) root = z;
        else if (z->info.ComparedTo(y->info) == LESS) y->left = z;
        else y->right = z;
        z->left = NULL;
        z->right = NULL;
        return true;
    }

    void AddFlight()
    {
        Flight f;
        f.initialize();
        Node* z = new Node;
        z->info = f;
        if (Insert(z))
        {
            cout << "\nFlight added successfully!\n";
            cout << "Calculated duration: "
                << f.getDurationHours() << " hours "
                << f.getDurationMinutes() << " minutes\n";
        }
    }

    void SearchFlight(int key) const
    {
        Node* result = Search(root, key);
        if (result == NULL)
            cout << "Flight not found!\n";
        else
            result->info.print();
    }

    void Delete(int key)
    {
        Node* z = Search(root, key);
        if (z == NULL) { cout << "Flight not found!\n"; return; }
        if (z->left == NULL) Transplant(z, z->right);
        else if (z->right == NULL) Transplant(z, z->left);
        else
        {
            Node* y = Minimum(z->right);
            if (y->parent != z)
            {
                Transplant(y, y->right);
                y->right = z->right;
                y->right->parent = y;
            }
            Transplant(z, y);
            y->left = z->left;
            y->left->parent = y;
        }
        delete z;
        cout << "Flight deleted from BST successfully!\n";
    }

    void DisplayFlights() const
    {
        if (root == NULL) { cout << "No flights available!\n"; return; }
        Inorder(root);
    }

    Flight* GetFlight(int key)
    {
        Node* n = Search(root, key);
        if (n == NULL) return NULL;
        return &(n->info);
    }

    bool Exists(int key) const
    {
        return Search(root, key) != NULL;
    }

    void CalculateETA(int key)
    {
        Node* x = Search(root, key);
        if (x == NULL) { cout << "Flight not found!\n"; return; }

        int departure = x->info.getDepartureHour() * 60 + x->info.getDepartureMinute();
        int duration = x->info.getDurationHours() * 60 + x->info.getDurationMinutes();
        int eta = (departure + duration) % 1440;
        int etaHour = eta / 60;
        int etaMinute = eta % 60;

        cout << "\nFlight Duration: " << x->info.getDurationHours() << " hours "
            << x->info.getDurationMinutes() << " minutes";
        cout << "\nExpected Time of Arrival: ";
        printTimeHHMM(etaHour, etaMinute);
        cout << endl;

        if (x->info.getStatus() == "Cancelled")
        {
            cout << "Flight is Cancelled.\n";
            return;
        }

        string timeStr;
        int actualHour = 0, actualMinute = 0;
        bool validTime = false;
        while (!validTime)
        {
            cout << "Enter Actual Arrival Time (HH:MM): ";
            cin >> timeStr;
            if (timeStr.length() == 5 && timeStr[2] == ':')
            {
                string hhStr = timeStr.substr(0, 2);
                string mmStr = timeStr.substr(3, 2);
                if (hhStr.find_first_not_of("0123456789") == string::npos &&
                    mmStr.find_first_not_of("0123456789") == string::npos)
                {
                    actualHour = stoi(hhStr);
                    actualMinute = stoi(mmStr);
                    if (actualHour >= 0 && actualHour <= 23 && actualMinute >= 0 && actualMinute <= 59)
                        validTime = true;
                    else
                        cout << "Invalid time range!\n";
                }
                else
                    cout << "Invalid format! Numbers only.\n";
            }
            else
                cout << "Invalid format! (HH:MM)\n";
        }

        int actual = actualHour * 60 + actualMinute;
        int difference = actual - eta;
        if (difference < -720) difference += 1440;
        else if (difference > 720) difference -= 1440;

        if (difference < 0)
        {
            x->info.setStatus("Early");
            x->info.setDelayMinutes(-difference);
            cout << "Flight arrived " << -difference << " minutes early.\n";
        }
        else if (difference == 0)
        {
            x->info.setStatus("OnTime");
            cout << "Flight arrived exactly on time.\n";
        }
        else
        {
            x->info.setStatus("Delayed");
            x->info.setDelayMinutes(difference);
            cout << "Flight is delayed by ";
            printTimeHHMM(difference / 60, difference % 60);
            cout << " (HH:MM)\n";
        }
        cout << "Updated Flight Status: " << x->info.getStatus() << endl;
    }

    void ChangeCurrency()
    {
        int choice;
        cout << "\n1. PKR\n2. USD\nChoose currency: ";
        cin >> choice;
        if (choice == 1)
        {
            usdMode = false;
            cout << "All ticket prices will now be displayed in PKR.\n";
        }
        else if (choice == 2)
        {
            cout << "Enter current PKR value of 1 USD: ";
            cin >> exchangeRate;
            if (exchangeRate <= 0)
            {
                cout << "Invalid exchange rate!\n";
                exchangeRate = 1;
                usdMode = false;
                return;
            }
            usdMode = true;
            cout << "All ticket prices will now be displayed in USD.\n";
        }
        else
            cout << "Invalid choice!\n";
    }

    void SaveFlights() const
    {
        ofstream fout("flights.txt");
        if (!fout) { cout << "File could not be opened!\n"; return; }
        SaveRecords(root, fout);
        fout.close();
        cout << "Flights saved successfully!\n";
    }

    void LoadFlights()
    {
        ifstream fin("flights.txt");
        if (!fin) { cout << "No saved flight file found. Starting empty.\n"; return; }

        string line;
        int loaded = 0;
        while (getline(fin, line))
        {
            if (line.empty()) continue;

            for (int i = 0; i < line.length(); i++) {
                if (line[i] == ',') line[i] = ' ';
            }

            stringstream ss(line);
            int id, dh, dm, ah, am, delay;
            double price;
            string src, dest, air, depTime, arrTime, duration, st;

            if (ss >> id >> src >> dest >> air >> depTime >> arrTime >> duration >> price >> st >> delay)
            {
                dh = stoi(depTime.substr(0, 2));
                dm = stoi(depTime.substr(3, 2));
                ah = stoi(arrTime.substr(0, 2));
                am = stoi(arrTime.substr(3, 2));

                Flight f;
                f.setFlightData(id, src, dest, air, dh, dm, ah, am, price, st, delay);
                Node* z = new Node;
                z->info = f;
                if (Insert(z)) loaded++;
            }
        }
        fin.close();
        cout << "Flights loaded successfully! (" << loaded << " records)\n";
    }
};

class MaxHeap
{
private:
    Flight heap[MAX_HEAP];
    int heapSize;

    void swapFlights(Flight& a, Flight& b)
    {
        Flight temp = a; a = b; b = temp;
    }

    int heapifyUp(int index)
    {
        while (index > 0)
        {
            int parent = (index - 1) / 2;
            if (heap[index].hasHigherPriority(heap[parent]))
            {
                swapFlights(heap[index], heap[parent]);
                index = parent;
            }
            else break;
        }
        return index;
    }

    void heapifyDown(int index)
    {
        while (true)
        {
            int left = 2 * index + 1;
            int right = 2 * index + 2;
            int highest = index;
            if (left < heapSize && heap[left].hasHigherPriority(heap[highest]))
                highest = left;
            if (right < heapSize && heap[right].hasHigherPriority(heap[highest]))
                highest = right;
            if (highest != index)
            {
                swapFlights(heap[index], heap[highest]);
                index = highest;
            }
            else break;
        }
    }

public:
    MaxHeap() { heapSize = 0; }
    bool isEmpty() const { return heapSize == 0; }
    int getSize() const { return heapSize; }

    Flight getMax() const { return heap[0]; }
    Flight getFlightAt(int index) const { return heap[index]; }

    int findFlightIndex(int id) const
    {
        for (int i = 0; i < heapSize; i++)
            if (heap[i].getFlightID() == id) return i;
        return -1;
    }

    bool insert(const Flight& f)
    {
        if (heapSize >= MAX_HEAP) return false;
        heap[heapSize] = f;
        heapifyUp(heapSize);
        heapSize++;
        return true;
    }

    Flight removeMax()
    {
        Flight maxFlight = heap[0];
        heap[0] = heap[heapSize - 1];
        heapSize--;
        if (heapSize > 0) heapifyDown(0);
        return maxFlight;
    }

    bool removeFlight(int id)
    {
        int index = findFlightIndex(id);
        if (index == -1) return false;

        heap[index] = heap[heapSize - 1];
        heapSize--;

        if (index < heapSize)
        {
            int newIndex = heapifyUp(index);
            heapifyDown(newIndex);
        }
        return true;
    }

    bool updateFlight(int id, string status, int delay)
    {
        int index = findFlightIndex(id);
        if (index == -1) return false;
        heap[index].setStatusAndDelay(status, delay);
        int newIndex = heapifyUp(index);
        heapifyDown(newIndex);
        return true;
    }

    void displayBoard() const
    {
        if (heapSize == 0)
        {
            cout << "\nNo flights available.\n";
            return;
        }

        Flight temp[MAX_HEAP];
        int tempSize = heapSize;
        for (int i = 0; i < heapSize; i++)
            temp[i] = heap[i];

        cout << "\n===== DEPARTURE BOARD (Priority Order) =====\n";
        int position = 1;
        while (tempSize > 0)
        {
            Flight f = temp[0];
            temp[0] = temp[tempSize - 1];
            tempSize--;

            int index = 0;
            while (true)
            {
                int left = 2 * index + 1;
                int right = 2 * index + 2;
                int highest = index;
                if (left < tempSize && temp[left].hasHigherPriority(temp[highest]))
                    highest = left;
                if (right < tempSize && temp[right].hasHigherPriority(temp[highest]))
                    highest = right;
                if (highest != index)
                {
                    Flight swapTemp = temp[index];
                    temp[index] = temp[highest];
                    temp[highest] = swapTemp;
                    index = highest;
                }
                else break;
            }

            cout << "\nPosition " << position << ":\n";
            f.print();
            position++;
        }
    }

    void saveToFile(const string& filename) const
    {
        ofstream fout(filename);
        if (!fout) { cout << "Unable to save flight data.\n"; return; }
        for (int i = 0; i < heapSize; i++)
        {
            fout << heap[i].getFlightID() << ","
                << heap[i].getSource() << ","
                << heap[i].getDestination() << ","
                << heap[i].getAirline() << ",";
            int dh = heap[i].getDepartureHour(), dm = heap[i].getDepartureMinute();
            if (dh < 10) fout << "0"; fout << dh << ":";
            if (dm < 10) fout << "0"; fout << dm << ",";
            int ah = heap[i].getArrivalHour(), am = heap[i].getArrivalMinute();
            if (ah < 10) fout << "0"; fout << ah << ":";
            if (am < 10) fout << "0"; fout << am << ",";
            int durH = heap[i].getDurationHours(), durM = heap[i].getDurationMinutes();
            if (durH < 10) fout << "0"; fout << durH << ":";
            if (durM < 10) fout << "0"; fout << durM << ",";
            fout << heap[i].getTicketPrice() << ","
                << heap[i].getStatus() << ","
                << heap[i].getDelayMinutes() << ","
                << heap[i].getPriorityScore() << endl;
        }
        fout.close();
        cout << "Departure queue saved successfully.\n";
    }

    void loadFromFile(const string& filename, BST& db)
    {
        ifstream fin(filename);
        if (!fin) { cout << "No departure queue file found.\n"; return; }

        heapSize = 0;
        string line;
        int loaded = 0;

        while (getline(fin, line))
        {
            if (line.empty()) continue;

            for (int i = 0; i < line.length(); i++) {
                if (line[i] == ',') line[i] = ' ';
            }

            stringstream ss(line);
            int id, dh, dm, ah, am, delay;
            double price;
            string src, dest, air, depTime, arrTime, duration, st, extraPriority;

            if (ss >> id >> src >> dest >> air >> depTime >> arrTime >> duration >> price >> st >> delay)
            {
                if (!db.Exists(id))
                {
                    cout << "  [SKIPPED] Flight " << id << " is in Heap file but not in BST.\n";
                    continue;
                }

                if (findFlightIndex(id) != -1) continue;

                dh = stoi(depTime.substr(0, 2));
                dm = stoi(depTime.substr(3, 2));
                ah = stoi(arrTime.substr(0, 2));
                am = stoi(arrTime.substr(3, 2));

                Flight f;
                f.setFlightData(id, src, dest, air, dh, dm, ah, am, price, st, delay);
                insert(f);
                loaded++;
            }
        }
        fin.close();
        cout << "Departure queue loaded successfully! (" << loaded << " records)\n";
    }
};

class Graph
{
private:
    string airports[MAX_AIRPORTS];
    int numAirports;

    struct Edge
    {
        int flightID;
        int destIndex;
        Edge* next;
    };
    Edge* head[MAX_AIRPORTS];

    int getAirportIndex(const string& name) const
    {
        for (int i = 0; i < numAirports; i++)
            if (airports[i] == name) return i;
        return -1;
    }

    int addAirport(const string& name)
    {
        int idx = getAirportIndex(name);
        if (idx != -1) return idx;
        if (numAirports >= MAX_AIRPORTS) return -1;
        airports[numAirports] = name;
        head[numAirports] = NULL;
        return numAirports++;
    }

    void dfsRecursive(int u, int destIdx, int depth, bool visited[], int path[], int pathFlights[],
        int& routeCount, double& lowestFare, string& lowestRoute, BST& db)
    {
        if (u == destIdx)
        {
            routeCount++;
            double fare = 0;
            string routeStr = "";
            for (int i = 0; i <= depth; i++)
            {
                routeStr += airports[path[i]];
                if (i < depth)
                {
                    routeStr += " --(" + to_string(pathFlights[i + 1]) + ")--> ";
                    Flight* f = db.GetFlight(pathFlights[i + 1]);
                    if (f != NULL) fare += f->getTicketPrice();
                }
            }
            cout << "Route " << routeCount << ": " << routeStr << "\n";
            cout << "  Legs: " << depth << ", Fare: PKR " << fare << endl;

            if (fare < lowestFare)
            {
                lowestFare = fare;
                lowestRoute = routeStr;
            }
            return;
        }

        if (depth >= 4) return;

        Edge* curr = head[u];
        while (curr != NULL)
        {
            int v = curr->destIndex;
            if (!visited[v])
            {
                visited[v] = true;
                path[depth + 1] = v;
                pathFlights[depth + 1] = curr->flightID;
                dfsRecursive(v, destIdx, depth + 1, visited, path, pathFlights, routeCount, lowestFare, lowestRoute, db);
                visited[v] = false;
            }
            curr = curr->next;
        }
    }

public:
    Graph()
    {
        numAirports = 0;
        for (int i = 0; i < MAX_AIRPORTS; i++) head[i] = NULL;
    }

    ~Graph() { clear(); }

    void clear()
    {
        for (int i = 0; i < numAirports; i++)
        {
            Edge* curr = head[i];
            while (curr != NULL)
            {
                Edge* temp = curr;
                curr = curr->next;
                delete temp;
            }
            head[i] = NULL;
        }
        numAirports = 0;
    }

    void addEdge(int flightID, const string& source, const string& dest)
    {
        int srcIdx = addAirport(source);
        int destIdx = addAirport(dest);
        if (srcIdx == -1 || destIdx == -1) return;

        Edge* newEdge = new Edge;
        newEdge->flightID = flightID;
        newEdge->destIndex = destIdx;
        newEdge->next = NULL;

        Edge* curr = head[srcIdx];
        Edge* prev = NULL;
        while (curr != NULL && curr->flightID < flightID)
        {
            prev = curr;
            curr = curr->next;
        }
        if (prev == NULL)
        {
            newEdge->next = head[srcIdx];
            head[srcIdx] = newEdge;
        }
        else
        {
            newEdge->next = curr;
            prev->next = newEdge;
        }
    }

    bool removeEdge(int flightID)
    {
        for (int i = 0; i < numAirports; i++)
        {
            Edge* curr = head[i];
            Edge* prev = NULL;
            while (curr != NULL)
            {
                if (curr->flightID == flightID)
                {
                    if (prev == NULL) head[i] = curr->next;
                    else prev->next = curr->next;
                    delete curr;
                    return true;
                }
                prev = curr;
                curr = curr->next;
            }
        }
        return false;
    }

    void displayNetwork()
    {
        if (numAirports == 0) { cout << "No flights in the network.\n"; return; }
        for (int i = 0; i < numAirports; i++)
        {
            cout << airports[i] << ":\n";
            Edge* curr = head[i];
            if (curr == NULL) cout << "  (No outgoing flights)\n";
            while (curr != NULL)
            {
                cout << "  Flight " << curr->flightID << " -> " << airports[curr->destIndex] << endl;
                curr = curr->next;
            }
        }
    }

    void bfsReachable(const string& sourceName)
    {
        int srcIdx = getAirportIndex(sourceName);
        if (srcIdx == -1) { cout << "Airport not found!\n"; return; }

        bool visited[MAX_AIRPORTS] = { false };
        int queue[MAX_AIRPORTS];
        int front = 0, rear = 0;

        queue[rear++] = srcIdx;
        visited[srcIdx] = true;

        while (front < rear)
        {
            int u = queue[front++];
            Edge* curr = head[u];
            while (curr != NULL)
            {
                if (!visited[curr->destIndex])
                {
                    visited[curr->destIndex] = true;
                    queue[rear++] = curr->destIndex;
                }
                curr = curr->next;
            }
        }

        cout << "Reachable airports from " << sourceName << ": ";
        bool first = true;
        for (int i = 0; i < numAirports; i++)
        {
            if (visited[i] && i != srcIdx)
            {
                if (!first) cout << ", ";
                cout << airports[i];
                first = false;
            }
        }
        cout << endl;
    }

    void bfsFewestLegs(const string& sourceName, const string& destName, BST& db)
    {
        int srcIdx = getAirportIndex(sourceName);
        int destIdx = getAirportIndex(destName);
        if (srcIdx == -1 || destIdx == -1) { cout << "Airport not found!\n"; return; }

        int parent[MAX_AIRPORTS];
        int d[MAX_AIRPORTS];
        int flightUsed[MAX_AIRPORTS];

        for (int i = 0; i < numAirports; i++)
        {
            parent[i] = -1;
            d[i] = -1;
            flightUsed[i] = -1;
        }

        int queue[MAX_AIRPORTS];
        int front = 0, rear = 0;

        queue[rear++] = srcIdx;
        d[srcIdx] = 0;

        while (front < rear)
        {
            int u = queue[front++];
            if (u == destIdx) break;

            Edge* curr = head[u];
            while (curr != NULL)
            {
                int v = curr->destIndex;
                if (d[v] == -1)
                {
                    d[v] = d[u] + 1;
                    parent[v] = u;
                    flightUsed[v] = curr->flightID;
                    queue[rear++] = v;
                }
                curr = curr->next;
            }
        }

        if (d[destIdx] == -1)
        {
            cout << "No route from " << sourceName << " to " << destName << endl;
            return;
        }

        int path[MAX_AIRPORTS];
        int pathFlights[MAX_AIRPORTS];
        int pathLen = 0;
        int curr = destIdx;
        while (curr != -1)
        {
            path[pathLen] = curr;
            pathFlights[pathLen] = flightUsed[curr];
            pathLen++;
            curr = parent[curr];
        }

        for (int i = 0; i < pathLen / 2; i++)
        {
            int temp = path[i];
            path[i] = path[pathLen - 1 - i];
            path[pathLen - 1 - i] = temp;

            temp = pathFlights[i];
            pathFlights[i] = pathFlights[pathLen - 1 - i];
            pathFlights[pathLen - 1 - i] = temp;
        }

        cout << "Fewest-leg route (" << d[destIdx] << " leg" << (d[destIdx] > 1 ? "s" : "") << "):\n";
        double totalFare = 0;
        for (int i = 0; i < pathLen; i++)
        {
            cout << airports[path[i]];
            if (i < pathLen - 1)
            {
                cout << " --(Flight " << pathFlights[i + 1] << ")--> ";
                Flight* f = db.GetFlight(pathFlights[i + 1]);
                if (f != NULL) totalFare += f->getTicketPrice();
            }
        }
        cout << "\nTotal Fare: PKR " << totalFare << endl;
    }

    void dfsAllRoutes(const string& sourceName, const string& destName, BST& db)
    {
        int srcIdx = getAirportIndex(sourceName);
        int destIdx = getAirportIndex(destName);
        if (srcIdx == -1 || destIdx == -1) { cout << "Airport not found!\n"; return; }

        bool visited[MAX_AIRPORTS] = { false };
        int path[MAX_AIRPORTS];
        int pathFlights[MAX_AIRPORTS];
        int routeCount = 0;
        double lowestFare = 1e9;
        string lowestRoute = "";

        visited[srcIdx] = true;
        path[0] = srcIdx;

        cout << "\nAll routes from " << sourceName << " to " << destName << ":\n";
        dfsRecursive(srcIdx, destIdx, 0, visited, path, pathFlights, routeCount, lowestFare, lowestRoute, db);

        if (routeCount == 0)
        {
            cout << "No route found.\n";
        }
        else
        {
            cout << "\nTotal routes found: " << routeCount << endl;
            cout << "Lowest fare route: " << lowestRoute << " (PKR " << lowestFare << ")" << endl;
        }
    }
};

int main()
{
    BST flightDB;
    MaxHeap departureQueue;
    Graph graph;

    flightDB.LoadFlights();
    departureQueue.loadFromFile("priority_flights.txt", flightDB);

    for (int i = 0; i < departureQueue.getSize(); i++)
    {
        Flight f = departureQueue.getFlightAt(i);
        if (flightDB.Exists(f.getFlightID()))
        {
            graph.addEdge(f.getFlightID(), f.getSource(), f.getDestination());
        }
    }

    int choice;
    int id;

    do
    {
        cout << "\n FLIGHT MANAGEMENT SYSTEM \n";
        cout << " Flight Database (BST) \n";
        cout << "1.  Add New Flight to Database\n";
        cout << "2.  Search Flight by ID\n";
        cout << "3.  Delete Flight by ID\n";
        cout << "4.  Display All Flights\n";
        cout << "5.  Calculate Flight Duration and ETA\n";
        cout << "6.  Save Flights to File\n";
        cout << "7.  Load Flights from File\n";
        cout << "8.  Change Currency (PKR / USD)\n";
        cout << " Runway Command (Max-Heap) \n";
        cout << "9.  Register Flight in Departure Queue\n";
        cout << "10. View Next Flight for Takeoff\n";
        cout << "11. Clear Flight for Takeoff\n";
        cout << "12. Declare Emergency\n";
        cout << "13. Report Flight Delay\n";
        cout << "14. Display Departure Board\n";
        cout << "15. Save Departure Queue\n";
        cout << "16. Load Departure Queue\n";
        cout << " Airport Network (Graph) \n";
        cout << "17. Display Airport Network\n";
        cout << "18. Reachable Airports (BFS)\n";
        cout << "19. Fewest-Leg Route (BFS)\n";
        cout << "20. All Routes (DFS)\n";
        cout << "0.  Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            flightDB.AddFlight();
            flightDB.SaveFlights();
            break;

        case 2:
            cout << "Enter Flight ID: "; cin >> id;
            flightDB.SearchFlight(id);
            break;

        case 3:
            cout << "Enter Flight ID: "; cin >> id;
            flightDB.Delete(id);
            flightDB.SaveFlights();

            if (departureQueue.removeFlight(id))
            {
                departureQueue.saveToFile("priority_flights.txt");
                cout << "Flight also removed from Departure Queue (Heap).\n";
            }
            if (graph.removeEdge(id))
            {
                cout << "Flight also removed from Airport Network (Graph).\n";
            }
            break;

        case 4:
            flightDB.DisplayFlights();
            break;

        case 5:
            cout << "Enter Flight ID: "; cin >> id;
            flightDB.CalculateETA(id);
            flightDB.SaveFlights();
            break;

        case 6:
            flightDB.SaveFlights();
            break;

        case 7:
            flightDB.LoadFlights();
            break;

        case 8:
            flightDB.ChangeCurrency();
            break;

        case 9:
        {
            cout << "Enter Flight ID to register in departure queue: ";
            cin >> id;

            Flight* bstFlight = flightDB.GetFlight(id);
            if (bstFlight == NULL)
            {
                cout << "Flight not found in database. Add it first (option 1).\n";
                break;
            }
            if (departureQueue.findFlightIndex(id) != -1)
            {
                cout << "Flight is already in the departure queue.\n";
                break;
            }

            int statusChoice;
            cout << "\nSelect Status:\n1. Scheduled\n2. Delayed\nEnter choice: ";
            cin >> statusChoice;

            string newStatus;
            int delay = 0;
            if (statusChoice == 1)
            {
                newStatus = "Scheduled";
                delay = 0;
            }
            else if (statusChoice == 2)
            {
                newStatus = "Delayed";
                cout << "Enter delay minutes (1-99): ";
                cin >> delay;
                if (delay < 1 || delay > 99)
                {
                    cout << "Invalid delay. Must be 1-99.\n";
                    break;
                }
            }
            else
            {
                cout << "Invalid status choice.\n";
                break;
            }

            bstFlight->setStatusAndDelay(newStatus, delay);

            Flight heapFlight = *bstFlight;
            if (departureQueue.insert(heapFlight))
            {
                graph.addEdge(id, bstFlight->getSource(), bstFlight->getDestination());
                cout << "Flight registered in departure queue successfully.\n";
                flightDB.SaveFlights();
                departureQueue.saveToFile("priority_flights.txt");
            }
            else
                cout << "Failed to register (queue full).\n";
            break;
        }

        case 10:
            if (departureQueue.isEmpty())
                cout << "\nNo flights waiting.\n";
            else
            {
                cout << "\nNext Flight for Takeoff\n";
                departureQueue.getMax().print();
            }
            break;

        case 11:
        {
            cout << "Enter Flight ID to clear for takeoff: ";
            cin >> id;

            if (departureQueue.findFlightIndex(id) == -1)
            {
                cout << "\nFlight not found in departure queue.\n";
                break;
            }

            Flight* bstFlight = flightDB.GetFlight(id);
            if (bstFlight != NULL)
            {
                cout << "\nFlight cleared for takeoff!\n";
                bstFlight->print();
                cout << "Note: Flight record remains in the database (BST).\n";
            }

            departureQueue.removeFlight(id);
            graph.removeEdge(id);

            departureQueue.saveToFile("priority_flights.txt");
            break;
        }

        case 12:
        {
            cout << "Enter Flight ID: "; cin >> id;

            if (departureQueue.findFlightIndex(id) == -1)
            {
                cout << "Flight not found in departure queue.\n";
                break;
            }
            Flight* bstFlight = flightDB.GetFlight(id);
            if (bstFlight == NULL)
            {
                cout << "Flight not found in database.\n";
                break;
            }
            if (bstFlight->getStatus() == "Emergency")
            {
                cout << "Flight is already an Emergency.\n";
                break;
            }

            int delay = bstFlight->getDelayMinutes();
            departureQueue.updateFlight(id, "Emergency", delay);
            bstFlight->setStatusAndDelay("Emergency", delay);
            cout << "Emergency declared successfully!\n";
            cout << "New Priority Score: " << bstFlight->getPriorityScore() << endl;

            flightDB.SaveFlights();
            departureQueue.saveToFile("priority_flights.txt");
            break;
        }

        case 13:
        {
            cout << "Enter Flight ID: "; cin >> id;

            if (departureQueue.findFlightIndex(id) == -1)
            {
                cout << "Flight not found in departure queue.\n";
                break;
            }
            Flight* bstFlight = flightDB.GetFlight(id);
            if (bstFlight == NULL)
            {
                cout << "Flight not found in database.\n";
                break;
            }

            int additional;
            cout << "Enter additional delay minutes (at least 1): ";
            cin >> additional;

            if (additional < 1)
            {
                cout << "Delay must be at least 1 minute.\n";
                break;
            }

            int currentDelay = bstFlight->getDelayMinutes();
            if (currentDelay + additional > 99)
            {
                cout << "Error: Total delay cannot exceed 99 minutes.\n";
                break;
            }

            string newStatus = bstFlight->getStatus();
            if (newStatus != "Emergency" && newStatus == "Scheduled")
                newStatus = "Delayed";

            int newDelay = currentDelay + additional;

            departureQueue.updateFlight(id, newStatus, newDelay);
            bstFlight->setStatusAndDelay(newStatus, newDelay);

            cout << "Flight delay updated successfully!\n";
            cout << "New Status: " << newStatus << endl;
            cout << "Total Delay: " << newDelay << " minutes\n";
            cout << "New Priority Score: " << bstFlight->getPriorityScore() << endl;

            flightDB.SaveFlights();
            departureQueue.saveToFile("priority_flights.txt");
            break;
        }

        case 14:
            departureQueue.displayBoard();
            break;

        case 15:
            departureQueue.saveToFile("priority_flights.txt");
            break;

        case 16:
            departureQueue.loadFromFile("priority_flights.txt", flightDB);
            graph.clear();
            for (int i = 0; i < departureQueue.getSize(); i++)
            {
                Flight f = departureQueue.getFlightAt(i);
                if (flightDB.Exists(f.getFlightID()))
                    graph.addEdge(f.getFlightID(), f.getSource(), f.getDestination());
            }
            break;

        case 17:
            graph.displayNetwork();
            break;

        case 18:
        {
            string src;
            cout << "Enter source airport: ";
            cin >> src;
            graph.bfsReachable(src);
            break;
        }

        case 19:
        {
            string src, dest;
            cout << "Enter source airport: "; cin >> src;
            cout << "Enter destination airport: "; cin >> dest;
            graph.bfsFewestLegs(src, dest, flightDB);
            break;
        }

        case 20:
        {
            string src, dest;
            cout << "Enter source airport: "; cin >> src;
            cout << "Enter destination airport: "; cin >> dest;
            graph.dfsAllRoutes(src, dest, flightDB);
            break;
        }

        case 0:
            flightDB.SaveFlights();
            departureQueue.saveToFile("priority_flights.txt");
            cout << "Exiting...\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 0);

    return 0;
}