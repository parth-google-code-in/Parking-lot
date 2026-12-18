#include <bits/stdc++.h>
#include <mutex>
using namespace std;

// ==========================================
// 1. ENUMS
// ==========================================

enum class VehicleType {
    CAR, BIKE, TRUCK
};

enum class PaymentMode {
    CASH, UPI, CARD
};

enum class PaymentStatus {
    PENDING, SUCCESS, FAILED
};

enum class PricingType {
    TIME_BASED, EVENT_BASED
};


// ==========================================
// 2. VEHICLE CLASSES
// ==========================================

class Vehicle {
public:
    string number;
    VehicleType type;

    Vehicle(string number, VehicleType type) {
        this->number = number;
        this->type = type;
    }

    virtual ~Vehicle() {}
};

class Car : public Vehicle {
public:
    Car(string number) : Vehicle(number, VehicleType::CAR) {}
};

class Bike : public Vehicle {
public:
    Bike(string number) : Vehicle(number, VehicleType::BIKE) {}
};

class Truck : public Vehicle {
public:
    Truck(string number) : Vehicle(number, VehicleType::TRUCK) {}
};


// ==========================================
// 3. VEHICLE FACTORY
// ==========================================

class VehicleFactory {
public:
    static Vehicle* createVehicle(string number, VehicleType type) {

        if (type == VehicleType::CAR)
            return new Car(number);

        if (type == VehicleType::BIKE)
            return new Bike(number);

        if (type == VehicleType::TRUCK)
            return new Truck(number);

        return nullptr;
    }
};


// ==========================================
// 4. PARKING SPOT
// ==========================================

class ParkingSpot {
private:
    mutex mtx;

    int id;
    VehicleType type;
    bool occupied;
    Vehicle* vehicle;

public:

    ParkingSpot(int id, VehicleType type) {
        this->id = id;
        this->type = type;
        occupied = false;
        vehicle = nullptr;
    }

    // Atomically check and occupy the spot

    bool tryPark(Vehicle* v, VehicleType vehicleType) {

        lock_guard<mutex> lock(mtx);

        if (occupied || type != vehicleType)
            return false;

        vehicle = v;
        occupied = true;

        return true;
    }

    // Release the parking spot

    void removeVehicle() {

        lock_guard<mutex> lock(mtx);

        vehicle = nullptr;
        occupied = false;
    }

    int getId() {
        return id;
    }

    VehicleType getType() {
        return type;
    }

    bool isAvailable() {

        lock_guard<mutex> lock(mtx);

        return !occupied;
    }
};


// ==========================================
// 5. PARKING FLOOR
// ==========================================

class ParkingFloor {
public:
    int floorId;
    vector<ParkingSpot*> spots;

    ParkingFloor(int id) {
        floorId = id;
    }

    void addSpot(ParkingSpot* spot) {
        spots.push_back(spot);
    }

    // Try to reserve an available spot

    ParkingSpot* parkVehicle(Vehicle* vehicle) {

        for (ParkingSpot* spot : spots) {

            if (spot->tryPark(vehicle, vehicle->type)) {
                return spot;
            }
        }

        return nullptr;
    }
};


// ==========================================
// 6. TICKET
// ==========================================

class Ticket {
public:
    string id;
    Vehicle* vehicle;
    ParkingSpot* spot;
    int entryTime;
    PaymentStatus status;

    Ticket(string id, Vehicle* vehicle,
           ParkingSpot* spot, int entryTime) {

        this->id = id;
        this->vehicle = vehicle;
        this->spot = spot;
        this->entryTime = entryTime;

        status = PaymentStatus::PENDING;
    }
};


// ==========================================
// 7. PRICING STRATEGY INTERFACE
// ==========================================

class PricingStrategy {
public:
    virtual double calculateFee(
        VehicleType type,
        int entryTime,
        int exitTime
    ) = 0;

    virtual ~PricingStrategy() {}
};


// ==========================================
// 8. TIME BASED PRICING
// ==========================================

class TimeBasedPricing : public PricingStrategy {
public:

    double calculateFee(
        VehicleType type,
        int entryTime,
        int exitTime
    ) override {

        if (exitTime < entryTime)
            throw invalid_argument("Invalid exit time");

        int hours = (exitTime - entryTime + 59) / 60;

        if (type == VehicleType::CAR)
            return hours * 30;

        if (type == VehicleType::BIKE)
            return hours * 15;

        return hours * 50;
    }
};


// ==========================================
// 9. EVENT BASED PRICING
// ==========================================

class EventBasedPricing : public PricingStrategy {
public:

    double calculateFee(
        VehicleType type,
        int entryTime,
        int exitTime
    ) override {

        if (exitTime < entryTime)
            throw invalid_argument("Invalid exit time");

        int duration = exitTime - entryTime;

        int hours = (duration + 59) / 60;

        double rate;

        if (type == VehicleType::CAR)
            rate = 50;
        else if (type == VehicleType::BIKE)
            rate = 30;
        else
            rate = 70;

        return hours * rate;
    }
};


// ==========================================
// 10. PRICING STRATEGY FACTORY
// ==========================================

class PricingStrategyFactory {
public:

    static PricingStrategy* getStrategy(PricingType type) {

        if (type == PricingType::TIME_BASED)
            return new TimeBasedPricing();

        return new EventBasedPricing();
    }
};


// ==========================================
// 11. PAYMENT STRATEGY INTERFACE
// ==========================================

class PaymentStrategy {
public:
    virtual bool pay(double amount) = 0;

    virtual ~PaymentStrategy() {}
};


// ==========================================
// 12. PAYMENT IMPLEMENTATIONS
// ==========================================

class CashPayment : public PaymentStrategy {
public:
    bool pay(double amount) override {

        cout << "Cash payment: Rs. " << amount << endl;

        return true;
    }
};

class UpiPayment : public PaymentStrategy {
public:
    bool pay(double amount) override {

        cout << "UPI payment: Rs. " << amount << endl;

        return true;
    }
};

class CardPayment : public PaymentStrategy {
public:
    bool pay(double amount) override {

        cout << "Card payment: Rs. " << amount << endl;

        return true;
    }
};


// ==========================================
// 13. PAYMENT STRATEGY FACTORY
// ==========================================

class PaymentStrategyFactory {
public:

    static PaymentStrategy* getStrategy(PaymentMode mode) {

        if (mode == PaymentMode::CASH)
            return new CashPayment();

        if (mode == PaymentMode::UPI)
            return new UpiPayment();

        return new CardPayment();
    }
};


// ==========================================
// 14. PAYMENT PROCESSOR
// ==========================================

class PaymentProcessor {
public:

    bool processPayment(
        Ticket* ticket,
        double amount,
        PaymentStrategy* strategy
    ) {

        cout << "Processing payment..." << endl;

        bool success = strategy->pay(amount);

        if (success)
            ticket->status = PaymentStatus::SUCCESS;
        else
            ticket->status = PaymentStatus::FAILED;

        return success;
    }
};


// ==========================================
// 15. PARKING LOT - SINGLETON
// ==========================================

class ParkingLot {
private:

    static ParkingLot* instance;

    // Protect shared ParkingLot data
    mutex lotMutex;

    vector<ParkingFloor*> floors;

    unordered_map<string, Ticket*> activeTickets;

    int ticketCounter = 1;

    ParkingLot() {

        // Creating two floors

        for (int i = 1; i <= 2; i++) {

            ParkingFloor* floor = new ParkingFloor(i);

            // Each floor has 2 bike spots

            floor->addSpot(
                new ParkingSpot(1, VehicleType::BIKE)
            );

            floor->addSpot(
                new ParkingSpot(2, VehicleType::BIKE)
            );

            // Each floor has 2 car spots

            floor->addSpot(
                new ParkingSpot(3, VehicleType::CAR)
            );

            floor->addSpot(
                new ParkingSpot(4, VehicleType::CAR)
            );

            // Each floor has 1 truck spot

            floor->addSpot(
                new ParkingSpot(5, VehicleType::TRUCK)
            );

            floors.push_back(floor);
        }
    }

public:

    // Thread-safe Singleton initialization

    static ParkingLot* getInstance() {

        static ParkingLot instance;

        return &instance;
    }

    // Vehicle entry

    Ticket* parkVehicle(Vehicle* vehicle, int entryTime) {

        lock_guard<mutex> lock(lotMutex);

        ParkingSpot* spot = nullptr;

        // Find and reserve an available spot

        for (ParkingFloor* floor : floors) {

            spot = floor->parkVehicle(vehicle);

            if (spot != nullptr)
                break;
        }

        if (spot == nullptr) {

            cout << "No parking spot available!" << endl;

            return nullptr;
        }

        // Generate unique ticket ID

        string ticketId = "T" + to_string(ticketCounter++);

        Ticket* ticket = new Ticket(
            ticketId,
            vehicle,
            spot,
            entryTime
        );

        // Store active ticket

        activeTickets[ticketId] = ticket;

        cout << "Vehicle parked successfully!" << endl;
        cout << "Ticket ID: " << ticketId << endl;
        cout << "Spot ID: " << spot->getId() << endl;

        return ticket;
    }

    // Vehicle exit

    bool unparkVehicle(
        string ticketId,
        int exitTime,
        PricingType pricingType,
        PaymentMode paymentMode
    ) {

        // Protect ticket lookup, payment status and removal
        lock_guard<mutex> lock(lotMutex);

        // Step 1: Find ticket

        auto it = activeTickets.find(ticketId);

        if (it == activeTickets.end()) {

            cout << "Invalid ticket!" << endl;

            return false;
        }

        Ticket* ticket = it->second;

        // Prevent processing an already successful ticket

        if (ticket->status == PaymentStatus::SUCCESS) {

            cout << "Ticket already processed!" << endl;

            return false;
        }

        // Step 2: Get pricing strategy

        unique_ptr<PricingStrategy> pricing(
            PricingStrategyFactory::getStrategy(pricingType)
        );

        // Step 3: Calculate fee

        double amount;

        try {

            amount = pricing->calculateFee(
                ticket->vehicle->type,
                ticket->entryTime,
                exitTime
            );

        }
        catch (const exception& e) {

            cout << e.what() << endl;

            return false;
        }

        cout << "Parking fee: Rs. " << amount << endl;

        // Step 4: Get payment strategy

        unique_ptr<PaymentStrategy> payment(
            PaymentStrategyFactory::getStrategy(paymentMode)
        );

        // Step 5: Process payment

        PaymentProcessor processor;

        bool success = processor.processPayment(
            ticket,
            amount,
            payment.get()
        );

        // Step 6: Release spot only after successful payment

        if (success) {

            ticket->spot->removeVehicle();

            activeTickets.erase(ticketId);

            cout << "Vehicle exited successfully!" << endl;

            return true;
        }

        cout << "Payment failed! Please retry." << endl;

        return false;
    }
};


// ==========================================
// 16. ABSTRACT GATE
// ==========================================

class Gate {
public:
    string id;

    Gate(string id) {
        this->id = id;
    }

    virtual ~Gate() {}
};


// ==========================================
// 17. ENTRY GATE
// ==========================================

class EntryGate : public Gate {
public:

    EntryGate(string id) : Gate(id) {}

    Ticket* enter(Vehicle* vehicle, int entryTime) {

        cout << "\nEntry Gate: " << id << endl;

        return ParkingLot::getInstance()
            ->parkVehicle(vehicle, entryTime);
    }
};


// ==========================================
// 18. EXIT GATE
// ==========================================

class ExitGate : public Gate {
public:

    ExitGate(string id) : Gate(id) {}

    bool exit(
        string ticketId,
        int exitTime,
        PricingType pricing,
        PaymentMode payment
    ) {

        cout << "\nExit Gate: " << id << endl;

        return ParkingLot::getInstance()
            ->unparkVehicle(
                ticketId,
                exitTime,
                pricing,
                payment
            );
    }
};


// ==========================================
// 19. MAIN - CLIENT
// ==========================================

int main() {

    // Get parking lot instance

    ParkingLot* parkingLot = ParkingLot::getInstance();

    // Create gates

    EntryGate entryGate("ENTRY-1");
    ExitGate exitGate("EXIT-1");

    // Create vehicle using factory

    Vehicle* car = VehicleFactory::createVehicle(
        "HR26AB1234",
        VehicleType::CAR
    );

    // Vehicle enters at 9 AM = 540 minutes

    Ticket* ticket = entryGate.enter(car, 540);

    if (ticket == nullptr)
        return 0;

    cout << "\n--- Vehicle Parking Details ---" << endl;

    cout << "Vehicle: " << ticket->vehicle->number << endl;
    cout << "Ticket: " << ticket->id << endl;
    cout << "Spot: " << ticket->spot->getId() << endl;

    // Vehicle exits at 12 PM = 720 minutes

    cout << "\n--- Vehicle Exit ---" << endl;

    exitGate.exit(
        ticket->id,
        720,
        PricingType::TIME_BASED,
        PaymentMode::UPI
    );

    return 0;
}


// ==========================================
// SINGLETON INSTANCE
// ==========================================

// Not required anymore because getInstance()
// uses a thread-safe local static object.
