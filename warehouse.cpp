#include <iostream>
#include <string>
using namespace std;

#define MAX_RACKS 10

class Pallet {
    int id;
    float weight;

public:
    Pallet(int i, float w) {
        id = i;
        weight = w;
        cout << "Pallet " << id << " created" << endl;
    }

    ~Pallet() {
        cout << "Pallet " << id << " destroyed" << endl;
    }

    int getId() {
        return id;
    }

    float getWeight() {
        return weight;
    }
};

class Rack {
    int rackNo;
    string type;
    int capacity;
    int count;
    Pallet **pallets;

public:
    Rack(int no, string t, int cap) {
        rackNo = no;
        type = t;
        capacity = cap;
        count = 0;
        pallets = new Pallet *[capacity];
        cout << "Rack " << rackNo << " (" << type << ") created, capacity = " << capacity << endl;
    }

    ~Rack() {
        for (int i = 0; i < count; i++) {
            delete pallets[i];
        }
        delete[] pallets;
        cout << "Rack " << rackNo << " destroyed" << endl;
    }

    int getRackNo() {
        return rackNo;
    }

    bool isFull() {
        return count == capacity;
    }

    void addPallet(Pallet *p) {
        if (count == capacity) {
            throw "Rack overflow! No space left in this rack";
        }
        pallets[count] = p;
        count++;
    }

    int findPallet(int id) {
        for (int i = 0; i < count; i++) {
            if (pallets[i]->getId() == id) {
                return i;
            }
        }
        return -1;
    }

    Pallet *takePallet(int id) {
        int pos = findPallet(id);
        if (pos == -1) {
            throw "Pallet not found in this rack";
        }
        Pallet *p = pallets[pos];
        for (int i = pos; i < count - 1; i++) {
            pallets[i] = pallets[i + 1];
        }
        count--;
        return p;
    }

    void showUtilisation() {
        float percent = (count * 100.0) / capacity;
        cout << "Rack " << rackNo << " (" << type << ") : " << count << "/" << capacity
             << " used, " << percent << "%" << endl;
        cout << "   Pallets: ";
        if (count == 0) {
            cout << "empty";
        }
        for (int i = 0; i < count; i++) {
            cout << pallets[i]->getId() << " ";
        }
        cout << endl;
    }
};

class Warehouse {
    Rack *racks[MAX_RACKS];
    int total;
    int nextRackNo;

public:
    Warehouse() {
        total = 0;
        nextRackNo = 1;
        cout << "Warehouse created" << endl;
    }

    ~Warehouse() {
        for (int i = 0; i < total; i++) {
            delete racks[i];
        }
        cout << "Warehouse destroyed" << endl;
    }

    int findRack(int no) {
        for (int i = 0; i < total; i++) {
            if (racks[i]->getRackNo() == no) {
                return i;
            }
        }
        throw "Rack not found";
    }

    void createRack(int choice) {
        if (total == MAX_RACKS) {
            throw "Warehouse cannot hold more racks";
        }
        if (choice == 1) {
            racks[total] = new Rack(nextRackNo, "Small", 3);
        } else if (choice == 2) {
            racks[total] = new Rack(nextRackNo, "Medium", 5);
        } else if (choice == 3) {
            racks[total] = new Rack(nextRackNo, "Large", 8);
        } else {
            throw "Invalid rack type";
        }
        total++;
        nextRackNo++;
    }

    void addPallet(int rackNo, int id, float weight) {
        int r = findRack(rackNo);
        for (int i = 0; i < total; i++) {
            if (racks[i]->findPallet(id) != -1) {
                throw "A pallet with this id already exists";
            }
        }
        if (racks[r]->isFull()) {
            throw "Rack overflow! No space left in this rack";
        }
        Pallet *p = new Pallet(id, weight);
        racks[r]->addPallet(p);
        cout << "Pallet " << id << " placed in rack " << rackNo << endl;
    }

    void movePallet(int fromNo, int toNo, int id) {
        int from = findRack(fromNo);
        int to = findRack(toNo);
        if (from == to) {
            throw "Source and destination rack are same";
        }
        if (racks[from]->findPallet(id) == -1) {
            throw "Pallet not found in source rack";
        }
        if (racks[to]->isFull()) {
            throw "Rack overflow! Destination rack is full";
        }
        Pallet *p = racks[from]->takePallet(id);
        racks[to]->addPallet(p);
        cout << "Pallet " << id << " moved from rack " << fromNo << " to rack " << toNo << endl;
    }

    void removePallet(int rackNo, int id) {
        int r = findRack(rackNo);
        Pallet *p = racks[r]->takePallet(id);
        delete p;
        cout << "Pallet " << id << " removed from rack " << rackNo << endl;
    }

    void removeRack(int rackNo) {
        int r = findRack(rackNo);
        delete racks[r];
        for (int i = r; i < total - 1; i++) {
            racks[i] = racks[i + 1];
        }
        total--;
    }

    void showUtilisation() {
        if (total == 0) {
            cout << "No racks in the warehouse" << endl;
            return;
        }
        for (int i = 0; i < total; i++) {
            racks[i]->showUtilisation();
        }
    }
};

int main() {
    Warehouse w;
    int choice;

    do {
        cout << "\n===== WAREHOUSE MENU =====" << endl;
        cout << "1. Create rack" << endl;
        cout << "2. Place pallet in rack" << endl;
        cout << "3. Move pallet between racks" << endl;
        cout << "4. Remove pallet" << endl;
        cout << "5. Remove rack" << endl;
        cout << "6. Show rack utilisation" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        try {
            if (choice == 1) {
                int type;
                cout << "Rack type (1-Small(3), 2-Medium(5), 3-Large(8)): ";
                cin >> type;
                w.createRack(type);
            } else if (choice == 2) {
                int rackNo, id;
                float weight;
                cout << "Rack no: ";
                cin >> rackNo;
                cout << "Pallet id: ";
                cin >> id;
                cout << "Weight (kg): ";
                cin >> weight;
                w.addPallet(rackNo, id, weight);
            } else if (choice == 3) {
                int from, to, id;
                cout << "From rack no: ";
                cin >> from;
                cout << "To rack no: ";
                cin >> to;
                cout << "Pallet id: ";
                cin >> id;
                w.movePallet(from, to, id);
            } else if (choice == 4) {
                int rackNo, id;
                cout << "Rack no: ";
                cin >> rackNo;
                cout << "Pallet id: ";
                cin >> id;
                w.removePallet(rackNo, id);
            } else if (choice == 5) {
                int rackNo;
                cout << "Rack no: ";
                cin >> rackNo;
                w.removeRack(rackNo);
            } else if (choice == 6) {
                w.showUtilisation();
            } else if (choice != 0) {
                cout << "Wrong choice" << endl;
            }
        } catch (const char *msg) {
            cout << "Error: " << msg << endl;
        }

    } while (choice != 0);

    cout << "\nExiting, freeing everything..." << endl;
    return 0;
}
