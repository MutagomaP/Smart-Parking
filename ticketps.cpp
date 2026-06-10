
#include <iostream>
#include <fstream>
#include <unordered_map>
#include <vector>
#include <string>
#include <ctime>
#include <cmath>
#include <iomanip>
#include <algorithm>
#include <limits>
#include <cctype>
#include <cstdio>

using namespace std;

//=====================================================
// ENUMS
//=====================================================

enum class VehicleType
{
    Motorcycle = 1,
    Car = 2,
    Truck = 3
};

//=====================================================
// HELPER FUNCTIONS
//=====================================================

string vehicleTypeToString(VehicleType type)
{
    switch (type)
    {
    case VehicleType::Motorcycle:
        return "Motorcycle";
    case VehicleType::Car:
        return "Car";
    case VehicleType::Truck:
        return "Truck";
    default:
        return "Unknown";
    }
}

bool isValidPlateNumber(const string &plate)
{
    // Rwandan format: 3 uppercase letters + 3 digits + 1 uppercase letter (e.g. RAB123C)
    if (plate.length() != 7)
        return false;

    for (int i = 0; i < 3; i++)
    {
        if (!isupper(static_cast<unsigned char>(plate[i])))
            return false;
    }

    for (int i = 3; i < 6; i++)
    {
        if (!isdigit(plate[i]))
            return false;
    }

    if (!isupper(static_cast<unsigned char>(plate[6])))
        return false;

    return true;
}

bool isValidSlotID(const string &slotID)
{
    if (slotID.empty())
        return false;

    for (char c : slotID)
    {
        if (!isdigit(c))
            return false;
    }

    return true;
}

bool isValidName(const string &name)
{
    if (name.empty())
        return false;

    for (char c : name)
    {
        if (!(isalpha(c) || c == ' ' || c == '-'))
            return false;
    }

    return true;
}

string formatTime(time_t timeValue)
{
    char buffer[100];

    tm *timeInfo = localtime(&timeValue);

    strftime(buffer,
             sizeof(buffer),
             "%Y-%m-%d %H:%M:%S",
             timeInfo);

    return string(buffer);
}

VehicleType getVehicleTypeInput()
{
    int choice;

    while (true)
    {
        cout << "\nSelect Vehicle Type\n";
        cout << "1. Motorcycle\n";
        cout << "2. Car\n";
        cout << "3. Truck\n";
        cout << "Choice: ";

        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input.\n";
            continue;
        }

        switch (choice)
        {
        case 1:
            return VehicleType::Motorcycle;
        case 2:
            return VehicleType::Car;
        case 3:
            return VehicleType::Truck;
        default:
            cout << "Invalid choice.\n";
        }
    }
}

//=====================================================
// ABSTRACT BASE CLASS
//=====================================================

class VehicleBase
{
public:
    virtual string getTypeName() const = 0;
    virtual ~VehicleBase() {}
};

class CarType : public VehicleBase
{
public:
    string getTypeName() const override
    {
        return "Car";
    }
};

class TruckType : public VehicleBase
{
public:
    string getTypeName() const override
    {
        return "Truck";
    }
};

class MotorcycleType : public VehicleBase
{
public:
    string getTypeName() const override
    {
        return "Motorcycle";
    }
};

//=====================================================
// PARKING SLOT
//=====================================================

class ParkingSlot
{
private:
    string slotID;
    VehicleType supportedType;
    string zone;
    bool occupied;

public:
    ParkingSlot() {}

    ParkingSlot(string id,
                VehicleType type,
                string zoneName)
    {
        slotID = id;
        supportedType = type;
        zone = zoneName;
        occupied = false;
    }

    string getSlotID() const
    {
        return slotID;
    }

    VehicleType getSupportedType() const
    {
        return supportedType;
    }

    string getZone() const
    {
        return zone;
    }

    bool isOccupied() const
    {
        return occupied;
    }

    void occupy()
    {
        occupied = true;
    }

    void release()
    {
        occupied = false;
    }
};

//=====================================================
// ACTIVE VEHICLE
//=====================================================

class Vehicle
{
private:
    string plateNumber;
    VehicleType type;
    time_t entryTime;
    string allocatedSlot;

public:
    Vehicle() {}

    Vehicle(string plate,
            VehicleType vType,
            time_t entry,
            string slot)
    {
        plateNumber = plate;
        type = vType;
        entryTime = entry;
        allocatedSlot = slot;
    }

    string getPlateNumber() const
    {
        return plateNumber;
    }

    VehicleType getType() const
    {
        return type;
    }

    time_t getEntryTime() const
    {
        return entryTime;
    }

    string getSlotID() const
    {
        return allocatedSlot;
    }
};

//=====================================================
// TRANSACTION
//=====================================================

class Transaction
{
public:
    string plateNumber;
    VehicleType vehicleType;
    string slotID;
    time_t entryTime;
    time_t exitTime;
    int billedHours;
    double fee;
};

//=====================================================
// PARKING MANAGER
//=====================================================

class ParkingManager
{
private:
    static const string SAVE_FILE;

    unordered_map<string, ParkingSlot> slots;
    unordered_map<string, Vehicle> activeVehicles;
    vector<Transaction> history;

    unordered_map<int, double> tariffs;
    bool autoSaveEnabled;

    bool zoneExistsForVehicleType(const string &zone, VehicleType type) const
    {
        for (const auto &slot : slots)
        {
            if (slot.second.getZone() == zone &&
                slot.second.getSupportedType() == type)
            {
                return true;
            }
        }

        return false;
    }

    void autoSaveIfEnabled()
    {
        if (autoSaveEnabled)
            saveData();
    }

    time_t parseCustomEntryTime() const
    {
        string dateTimeStr;

        cout << "Enter entry time (YYYY-MM-DD HH:MM:SS): ";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(cin, dateTimeStr);

        tm timeParts = {};
        int parsed = sscanf(dateTimeStr.c_str(),
                            "%d-%d-%d %d:%d:%d",
                            &timeParts.tm_year,
                            &timeParts.tm_mon,
                            &timeParts.tm_mday,
                            &timeParts.tm_hour,
                            &timeParts.tm_min,
                            &timeParts.tm_sec);

        if (parsed != 6)
            return -1;

        timeParts.tm_year -= 1900;
        timeParts.tm_mon -= 1;

        time_t entryTime = mktime(&timeParts);

        if (entryTime == -1)
            return -1;

        if (entryTime > time(nullptr))
        {
            cout << "Entry time cannot be in the future.\n";
            return -1;
        }

        return entryTime;
    }

public:
    ParkingManager()
    {
        tariffs[(int)VehicleType::Motorcycle] = 500;
        tariffs[(int)VehicleType::Car] = 1000;
        tariffs[(int)VehicleType::Truck] = 2000;
        autoSaveEnabled = false;

        if (loadData())
            cout << "Previous session data loaded.\n";
    }

    bool saveData() const
    {
        ofstream out(SAVE_FILE);

        if (!out)
        {
            cout << "Failed to save data.\n";
            return false;
        }

        out << autoSaveEnabled << "\n";

        out << tariffs.size() << "\n";
        for (const auto &tariff : tariffs)
        {
            out << tariff.first << " " << tariff.second << "\n";
        }

        out << slots.size() << "\n";
        for (const auto &slot : slots)
        {
            out << slot.second.getSlotID() << " "
                << (int)slot.second.getSupportedType() << " "
                << slot.second.getZone() << " "
                << slot.second.isOccupied() << "\n";
        }

        out << activeVehicles.size() << "\n";
        for (const auto &vehicle : activeVehicles)
        {
            out << vehicle.second.getPlateNumber() << " "
                << (int)vehicle.second.getType() << " "
                << vehicle.second.getEntryTime() << " "
                << vehicle.second.getSlotID() << "\n";
        }

        out << history.size() << "\n";
        for (const auto &transaction : history)
        {
            out << transaction.plateNumber << " "
                << (int)transaction.vehicleType << " "
                << transaction.slotID << " "
                << transaction.entryTime << " "
                << transaction.exitTime << " "
                << transaction.billedHours << " "
                << transaction.fee << "\n";
        }

        return true;
    }

    bool loadData()
    {
        ifstream in(SAVE_FILE);

        if (!in)
            return false;

        in >> autoSaveEnabled;

        int tariffCount;
        in >> tariffCount;

        for (int i = 0; i < tariffCount; i++)
        {
            int typeKey;
            double price;
            in >> typeKey >> price;
            tariffs[typeKey] = price;
        }

        int slotCount;
        in >> slotCount;

        slots.clear();

        for (int i = 0; i < slotCount; i++)
        {
            string slotID;
            int typeValue;
            string zone;
            bool occupied;

            in >> slotID >> typeValue >> zone >> occupied;

            slots[slotID] = ParkingSlot(slotID,
                                        (VehicleType)typeValue,
                                        zone);

            if (occupied)
                slots[slotID].occupy();
        }

        int vehicleCount;
        in >> vehicleCount;

        activeVehicles.clear();

        for (int i = 0; i < vehicleCount; i++)
        {
            string plate;
            int typeValue;
            time_t entryTime;
            string slotID;

            in >> plate >> typeValue >> entryTime >> slotID;

            activeVehicles[plate] = Vehicle(plate,
                                            (VehicleType)typeValue,
                                            entryTime,
                                            slotID);
        }

        int historyCount;
        in >> historyCount;

        history.clear();

        for (int i = 0; i < historyCount; i++)
        {
            Transaction transaction;

            int typeValue;

            in >> transaction.plateNumber
               >> typeValue
               >> transaction.slotID
               >> transaction.entryTime
               >> transaction.exitTime
               >> transaction.billedHours
               >> transaction.fee;

            transaction.vehicleType = (VehicleType)typeValue;

            history.push_back(transaction);
        }

        return true;
    }

    void toggleAutoSave()
    {
        autoSaveEnabled = !autoSaveEnabled;

        cout << "Autosave is now "
             << (autoSaveEnabled ? "ON" : "OFF")
             << ".\n";

        if (autoSaveEnabled)
        {
            if (saveData())
                cout << "Data saved.\n";
        }
    }

    bool isAutoSaveEnabled() const
    {
        return autoSaveEnabled;
    }

    //=========================================
    // TASK 1
    //=========================================

    void configureSlot()
    {
        string slotID;
        string zone;

        cout << "\nEnter Slot ID: ";
        cin >> slotID;

        if (!isValidSlotID(slotID))
        {
            cout << "Invalid slot ID. Use numbers only.\n";
            return;
        }

        if (slots.find(slotID) != slots.end())
        {
            cout << "Slot ID already exists.\n";
            return;
        }

        VehicleType type = getVehicleTypeInput();

        cout << "Enter Zone: ";
        cin >> zone;

        if (zoneExistsForVehicleType(zone, type))
        {
            cout << "Zone \"" << zone
                 << "\" already exists for "
                 << vehicleTypeToString(type)
                 << " vehicles.\n";
            return;
        }

        slots[slotID] = ParkingSlot(slotID,
                                    type,
                                    zone);

        cout << "Parking slot added successfully.\n";
        autoSaveIfEnabled();
    }

    //=========================================
    // FIND SLOT
    //=========================================

    string findAvailableSlot(VehicleType type)
    {
        for (auto &slot : slots)
        {
            if (slot.second.getSupportedType() == type &&
                !slot.second.isOccupied())
            {
                return slot.first;
            }
        }

        return "";
    }

    //=========================================
    // TASK 2
    //=========================================

    void registerVehicleEntry()
    {
        string plate;

        cout << "\nPlate Number (capital letters only): ";
        cin >> plate;

        if (!isValidPlateNumber(plate))
        {
            cout << "Invalid plate number. Use capital letters only in Rwandan format (e.g. RAB123C).\n";
            return;
        }

        if (activeVehicles.find(plate) != activeVehicles.end())
        {
            cout << "Vehicle already parked.\n";
            return;
        }

        VehicleType type = getVehicleTypeInput();

        int entryMode;

        cout << "\nEntry Mode\n";
        cout << "1. Standard (automatic slot, current time)\n";
        cout << "2. Custom (choose slot and/or entry time)\n";
        cout << "Choice: ";

        if (!(cin >> entryMode) || (entryMode != 1 && entryMode != 2))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid entry mode.\n";
            return;
        }

        string slotID;
        time_t entryTime = time(nullptr);

        if (entryMode == 1)
        {
            slotID = findAvailableSlot(type);

            if (slotID.empty())
            {
                cout << "No suitable parking slot available.\n";
                return;
            }
        }
        else
        {
            int customChoice;

            cout << "\nCustom Entry Options\n";
            cout << "1. Choose slot (current time)\n";
            cout << "2. Automatic slot (custom entry time)\n";
            cout << "3. Choose slot and custom entry time\n";
            cout << "Choice: ";

            if (!(cin >> customChoice) ||
                customChoice < 1 || customChoice > 3)
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid custom entry option.\n";
                return;
            }

            if (customChoice == 1 || customChoice == 3)
            {
                cout << "Enter Slot ID: ";
                cin >> slotID;

                if (!isValidSlotID(slotID))
                {
                    cout << "Invalid slot ID.\n";
                    return;
                }

                auto slotIt = slots.find(slotID);

                if (slotIt == slots.end())
                {
                    cout << "Slot not found.\n";
                    return;
                }

                if (slotIt->second.getSupportedType() != type)
                {
                    cout << "Slot does not support this vehicle type.\n";
                    return;
                }

                if (slotIt->second.isOccupied())
                {
                    cout << "Slot is already occupied.\n";
                    return;
                }
            }
            else
            {
                slotID = findAvailableSlot(type);

                if (slotID.empty())
                {
                    cout << "No suitable parking slot available.\n";
                    return;
                }
            }

            if (customChoice == 2 || customChoice == 3)
            {
                entryTime = parseCustomEntryTime();

                if (entryTime == -1)
                {
                    cout << "Invalid entry time.\n";
                    return;
                }
            }
        }

        activeVehicles[plate] =
            Vehicle(plate,
                    type,
                    entryTime,
                    slotID);

        slots[slotID].occupy();

        cout << "\nVehicle parked successfully.\n";
        cout << "Allocated Slot: " << slotID << endl;
        cout << "Zone: " << slots[slotID].getZone() << endl;
        cout << "Entry Time: "
             << formatTime(entryTime)
             << endl;

        autoSaveIfEnabled();
    }

    //=========================================
    // TASK 3
    //=========================================

    void updateTariffs()
    {
        VehicleType type = getVehicleTypeInput();

        double newPrice;

        cout << "New hourly tariff: ";

        if (!(cin >> newPrice))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid amount.\n";
            return;
        }

        if (newPrice <= 0)
        {
            cout << "Tariff must be positive.\n";
            return;
        }

        tariffs[(int)type] = newPrice;

        cout << "Tariff updated successfully.\n";
        autoSaveIfEnabled();
    }

    //=========================================
    // TASK 4
    //=========================================

    void vehicleExit()
    {
        string plate;

        cout << "\nPlate Number (capital letters only): ";
        cin >> plate;

        if (!isValidPlateNumber(plate))
        {
            cout << "Invalid plate number. Use capital letters only in Rwandan format (e.g. RAB123C).\n";
            return;
        }

        auto vehicleIt =
            activeVehicles.find(plate);

        if (vehicleIt == activeVehicles.end())
        {
            cout << "Vehicle not found.\n";
            return;
        }

        Vehicle vehicle =
            vehicleIt->second;

        time_t exitTime =
            time(nullptr);

        double seconds =
            difftime(exitTime,
                     vehicle.getEntryTime());

        if (seconds < 0)
        {
            cout << "Time calculation error.\n";
            return;
        }

        int hours =
            (int)ceil(seconds / 3600.0);

        if (hours == 0)
            hours = 1;

        double fee =
            hours *
            tariffs[(int)vehicle.getType()];

        slots[vehicle.getSlotID()].release();

        Transaction transaction;

        transaction.plateNumber =
            vehicle.getPlateNumber();

        transaction.vehicleType =
            vehicle.getType();

        transaction.slotID =
            vehicle.getSlotID();

        transaction.entryTime =
            vehicle.getEntryTime();

        transaction.exitTime =
            exitTime;

        transaction.billedHours =
            hours;

        transaction.fee =
            fee;

        history.push_back(transaction);

        activeVehicles.erase(vehicleIt);

        cout << "\n========= RECEIPT =========\n";
        cout << "Plate: "
             << transaction.plateNumber
             << endl;

        cout << "Type: "
             << vehicleTypeToString(
                    transaction.vehicleType)
             << endl;

        cout << "Slot: "
             << transaction.slotID
             << endl;

        cout << "Hours Charged: "
             << transaction.billedHours
             << endl;

        cout << "Fee: "
             << transaction.fee
             << " RWF\n";

        cout << "===========================\n";
        autoSaveIfEnabled();
    }

    //=========================================
    // REPORTS
    //=========================================

    void showAllSlotsStatus()
    {
        cout << "\nALL PARKING SLOTS\n";

        if (slots.empty())
        {
            cout << "No parking slots configured.\n";
            return;
        }

        for (const auto &slot : slots)
        {
            cout << slot.second.getSlotID()
                 << " | "
                 << vehicleTypeToString(
                        slot.second.getSupportedType())
                 << " | Zone "
                 << slot.second.getZone()
                 << " | "
                 << (slot.second.isOccupied()
                         ? "Occupied"
                         : "Available")
                 << endl;
        }
    }

    void showAvailableSlots()
    {
        cout << "\nAVAILABLE SLOTS\n";

        bool found = false;

        for (auto &slot : slots)
        {
            if (!slot.second.isOccupied())
            {
                found = true;

                cout << slot.second.getSlotID()
                     << " | "
                     << vehicleTypeToString(
                            slot.second.getSupportedType())
                     << " | Zone "
                     << slot.second.getZone()
                     << endl;
            }
        }

        if (!found)
            cout << "No available slots.\n";
    }

    void showParkedVehicles()
    {
        cout << "\nCURRENTLY PARKED VEHICLES\n";

        if (activeVehicles.empty())
        {
            cout << "No parked vehicles.\n";
            return;
        }

        for (auto &v : activeVehicles)
        {
            cout << v.second.getPlateNumber()
                 << " | "
                 << vehicleTypeToString(
                        v.second.getType())
                 << " | Slot "
                 << v.second.getSlotID()
                 << endl;
        }
    }

    void showHistory()
    {
        cout << "\nPARKING HISTORY\n";

        if (history.empty())
        {
            cout << "No transactions found.\n";
            return;
        }

        for (const auto &t : history)
        {
            cout << "\nPlate: "
                 << t.plateNumber
                 << endl;

            cout << "Type: "
                 << vehicleTypeToString(
                        t.vehicleType)
                 << endl;

            cout << "Slot: "
                 << t.slotID
                 << endl;

            cout << "Entry: "
                 << formatTime(t.entryTime)
                 << endl;

            cout << "Exit: "
                 << formatTime(t.exitTime)
                 << endl;

            cout << "Hours: "
                 << t.billedHours
                 << endl;

            cout << "Fee: "
                 << t.fee
                 << " RWF\n";
        }
    }

    void showDailyRevenue()
    {
        double total = 0;

        for (const auto &t : history)
        {
            total += t.fee;
        }

        cout << "\nDaily Revenue: "
             << total
             << " RWF\n";
    }

    void showTariffs()
    {
        cout << "\nCurrent Tariffs\n";

        cout << "Motorcycle: "
             << tariffs[(int)VehicleType::Motorcycle]
             << " RWF/hour\n";

        cout << "Car: "
             << tariffs[(int)VehicleType::Car]
             << " RWF/hour\n";

        cout << "Truck: "
             << tariffs[(int)VehicleType::Truck]
             << " RWF/hour\n";
    }
};

const string ParkingManager::SAVE_FILE = "parking_data.dat";

//=====================================================
// MAIN
//=====================================================

int main()
{
    ParkingManager manager;

    int choice;

    do
    {
        cout << "\n=====================================\n";
        cout << " SMART PARKING MANAGEMENT SYSTEM\n";
        cout << "=====================================\n";
        cout << "1. Configure Parking Slot\n";
        cout << "2. Register Vehicle Entry\n";
        cout << "3. Vehicle Exit\n";
        cout << "4. Update Parking Tariffs\n";
        cout << "5. View Available Slots\n";
        cout << "6. View All Slots (Available/Occupied)\n";
        cout << "7. View Parked Vehicles\n";
        cout << "8. View Vehicle History\n";
        cout << "9. View Daily Revenue\n";
        cout << "10. View Tariffs\n";
        cout << "11. Toggle Autosave\n";
        cout << "0. Exit\n";
        cout << "Autosave: "
             << (manager.isAutoSaveEnabled() ? "ON" : "OFF")
             << "\n";
        cout << "Choice: ";

        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(
                numeric_limits<streamsize>::max(),
                '\n');

            cout << "Invalid input.\n";
            continue;
        }

        switch (choice)
        {
        case 1:
            manager.configureSlot();
            break;

        case 2:
            manager.registerVehicleEntry();
            break;

        case 3:
            manager.vehicleExit();
            break;

        case 4:
            manager.updateTariffs();
            break;

        case 5:
            manager.showAvailableSlots();
            break;

        case 6:
            manager.showAllSlotsStatus();
            break;

        case 7:
            manager.showParkedVehicles();
            break;

        case 8:
            manager.showHistory();
            break;

        case 9:
            manager.showDailyRevenue();
            break;

        case 10:
            manager.showTariffs();
            break;

        case 11:
            manager.toggleAutoSave();
            break;

        case 0:
            if (manager.isAutoSaveEnabled())
                manager.saveData();
            cout << "Program terminated.\n";
            break;

        default:
            cout << "Invalid menu choice.\n";
        }

    } while (choice != 0);

    return 0;
}