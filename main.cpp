#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <limits>
#include <filesystem>
#include <stdexcept>
using namespace std;

struct FarmerData {
    string name;
    int age;
    string addressof;
    string phone;
    string village;
    int ID;
};

struct BuyerData {
    string name;
    int age;
    string addressof;
    string phone;
    string buyertype;
    int ID;
};

struct Inventory{
    int lotID;
    int productID;
    int harvestedQty;
    int availableQty;
    int reservedQty;
    int soldQty;
};

struct productData{
    int productID;
    int farmerID;
    string productname;
    char grade;
    double price;
    string harvestdate;
    int quantity;
};

struct orderData{
    int orderID;
    int buyerID;
    int lotID;
    int quantity;
    string orderStatus;
};

struct InvoiceData{
    int invoiceID;
    int orderID;
    int buyerID;
    double subtotal;
    double totalAmount;
    string invoiceDate;
    string invoiceStatus;  // Unpaid, Partially Paid, Paid
};

struct PaymentData{
    int paymentID;
    int invoiceID;
    double amountPaid;
    string paymentDate;
    string paymentMethod;  // Cash, UPI, Bank Transfer
};

void writeString(ofstream& file, const string& str) {
    size_t len = str.size();
    file.write(reinterpret_cast<const char*>(&len), sizeof(len));
    if (len > 0) {
        file.write(str.data(), len);
    }
}

bool readString(ifstream& file, string& str) {
    size_t len = 0;
    if (!file.read(reinterpret_cast<char*>(&len), sizeof(len))) {
        return false;
    }
    if (len > 1000000) {
        return false;
    }
    str.resize(len);
    if (len > 0) {
        if (!file.read(&str[0], len)) {
            return false;
        }
    }
    return true;
}

int readIntInput() {
    int value;
    if (!(cin >> value)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        throw invalid_argument("Invalid input! Please enter a number.");
    }
    int nextChar = cin.peek();
    if (nextChar != '\n' && nextChar != EOF && nextChar != ' ' && nextChar != '\t' && nextChar != '\r') {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        throw invalid_argument("Invalid input! Please enter a number.");
    }
    return value;
}

double readDoubleInput() {
    double value;
    if (!(cin >> value)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        throw invalid_argument("Invalid input! Please enter a valid number.");
    }
    int nextChar = cin.peek();
    if (nextChar != '\n' && nextChar != EOF && nextChar != ' ' && nextChar != '\t' && nextChar != '\r') {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        throw invalid_argument("Invalid input! Please enter a valid number.");
    }
    return value;
}

int readIntPrompt(const string& prompt) {
    while (true) {
        cout << prompt;
        try {
            return readIntInput();
        } catch (const exception& e) {
            cout << "Error: " << e.what() << '\n';
        }
    }
}

double readDoublePrompt(const string& prompt) {
    while (true) {
        cout << prompt;
        try {
            return readDoubleInput();
        } catch (const exception& e) {
            cout << "Error: " << e.what() << '\n';
        }
    }
}

int readMenuOption() {
    return readIntInput();
}

bool isBlank(const string& str){
    bool onlySpaces = true;
    for (char ch : str) {
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
            onlySpaces = false;
            break;
        }
    }
    if(str.empty() || onlySpaces){
        cout << "Error: Field cannot be empty. \n";
        return true;
    }
    return false;
}

bool isValidGrade(char grade){
    if(grade != 'A' && grade != 'B' && grade != 'C'){
        cout << "Error: Invalid grade. Must be A, B, or C.\n";
        return false;
    }
    return true;
}

bool isValidUnit(const string& unit){
    if(unit != "kg" && unit != "lb" && unit != "g"){
        cout << "Error: Invalid unit. Must be kg, lb, or g.\n";
        return false;
    }
    return true;
}

bool isValidPrice(double price){
    if(price <= 0){
        cout << "Error: Price must be greater than 0.\n";
        return false;
    }
    return true;
}

bool isValidDate(const string& date){
    if(date.length() != 10 || date[4] != '-' || date[7] != '-'){
        cout << "Error: Invalid date format. Use YYYY-MM-DD.\n";
        return false;
    }
    return true;
}

bool isValidAge(int age){
    if(age <= 0){
        cout << "Error: Age must be greater than 0.\n";
        return false;
    }
    return true;
}

class Farmer {
    vector<FarmerData> farmers;

public:
    void saveToFile() {
        ofstream file("farmers.txt");

        if (!file.is_open()) {
            cout << "ERROR: Could not open farmers.txt\n";
            return;
        }

        for (const FarmerData& farmer : farmers) {
            file << farmer.ID << '\n'
                 << farmer.name << '\n'
                 << farmer.age << '\n'
                 << farmer.addressof << '\n'
                 << farmer.phone << '\n'
                 << farmer.village << '\n';
        }

        file.close();
        cout << "Farmer data saved to: " << filesystem::absolute("farmers.txt").string() << '\n';
    }

    void loadFromFile() {
        ifstream file("farmers.txt");

        if (!file.is_open()) {
            cout << "No existing farmers.txt found. It will be created when you add a farmer.\n";
            return;
        }

        FarmerData farmer;
        while (file >> farmer.ID) {
            file.ignore(numeric_limits<streamsize>::max(), '\n');

            if (!getline(file, farmer.name)) break;
            if (!(file >> farmer.age)) break;

            file.ignore(numeric_limits<streamsize>::max(), '\n');

            if (!getline(file, farmer.addressof)) break;
            if (!getline(file, farmer.phone)) break;
            if (!getline(file, farmer.village)) break;

            if (!checkFarmerExists(farmer.ID)) {
                farmers.push_back(farmer);
            }
        }

        file.close();
        cout << "Loaded " << farmers.size() << " farmer record(s) from farmers.txt\n";
    }

    void saveBinary() {
        ofstream file("farmers.dat", ios::binary);

        if (!file.is_open()) {
            cout << "ERROR: Could not open farmers.dat\n";
            return;
        }

        size_t count = farmers.size();
        file.write(reinterpret_cast<const char*>(&count), sizeof(count));

        for (const FarmerData& farmer : farmers) {
            file.write(reinterpret_cast<const char*>(&farmer.ID), sizeof(farmer.ID));
            writeString(file, farmer.name);
            file.write(reinterpret_cast<const char*>(&farmer.age), sizeof(farmer.age));
            writeString(file, farmer.addressof);
            writeString(file, farmer.phone);
            writeString(file, farmer.village);
        }

        file.close();
    }

    bool loadBinary() {
        ifstream file("farmers.dat", ios::binary);

        if (!file.is_open()) {
            return false;
        }

        size_t count = 0;
        if (!file.read(reinterpret_cast<char*>(&count), sizeof(count)) || count > 100000) {
            file.close();
            return false;
        }

        vector<FarmerData> loaded;
        for (size_t i = 0; i < count; i++) {
            FarmerData farmer{};
            if (!file.read(reinterpret_cast<char*>(&farmer.ID), sizeof(farmer.ID))) return false;
            if (!readString(file, farmer.name)) return false;
            if (!file.read(reinterpret_cast<char*>(&farmer.age), sizeof(farmer.age))) return false;
            if (!readString(file, farmer.addressof)) return false;
            if (!readString(file, farmer.phone)) return false;
            if (!readString(file, farmer.village)) return false;

            bool duplicate = false;
            for (const FarmerData& existing : loaded) {
                if (existing.ID == farmer.ID) {
                    duplicate = true;
                    break;
                }
            }
            if (!duplicate) {
                loaded.push_back(farmer);
            }
        }

        farmers = loaded;
        file.close();
        cout << "Loaded " << farmers.size() << " farmer record(s) from farmers.dat\n";
        return true;
    }

    void addfarmer() {
        FarmerData f;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter farmer details:\n";

        do {
            cout << "Name: ";
            getline(cin, f.name);
        } while (isBlank(f.name));

        do {
            f.age = readIntPrompt("Age: ");
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        } while (!isValidAge(f.age));

        do {
            cout << "Address: ";
            getline(cin, f.addressof);
        } while (isBlank(f.addressof));

        do {
            cout << "Phone: ";
            getline(cin, f.phone);
        } while (isBlank(f.phone));

        do {
            cout << "Village: ";
            getline(cin, f.village);
        } while (isBlank(f.village));

        do{
            f.ID = readIntPrompt("ID: ");
            
            if (f.ID <= 0) {
                cout << "Error: ID must be positive.\n";
                continue;
            }

            if (checkFarmerExists(f.ID)){
                cout << "Error: Farmer already exists\n";
                continue;
            }

            break;
        }while (true);

        farmers.push_back(f);
        saveToFile();
        saveBinary();
        cout << "Farmer added successfully!\n";
    }

    void searchFarmer() {
        int id = readIntPrompt("Enter farmer ID: ");

        for (const FarmerData& current : farmers) {
            if (current.ID == id) {
                cout << "Farmer found!\n";
                cout << "Name: " << current.name << '\n';
                cout << "Age: " << current.age << '\n';
                cout << "Address: " << current.addressof << '\n';
                cout << "Phone: " << current.phone << '\n';
                cout << "Village: " << current.village << '\n';
                return;
            }
        }

        cout << "Farmer with ID " << id << " not found.\n";
    }

    void modifyFarmer() {
        int searchID = readIntPrompt("Enter farmer ID to update: ");

        for (FarmerData& current : farmers) {
            if (current.ID == searchID) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                do {
                    cout << "New name: ";
                    getline(cin, current.name);
                } while (isBlank(current.name));

                do {
                    current.age = readIntPrompt("New age: ");
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                } while (!isValidAge(current.age));

                do {
                    cout << "New phone: ";
                    getline(cin, current.phone);
                } while (isBlank(current.phone));

                do {
                    cout << "New address: ";
                    getline(cin, current.addressof);
                } while (isBlank(current.addressof));

                do {
                    cout << "New village: ";
                    getline(cin, current.village);
                } while (isBlank(current.village));

                saveToFile();
                saveBinary();
                cout << "Farmer details updated!\n";
                return;
            }
        }

        cout << "Farmer not found.\n";
    }

    void displayFarmer() {
        if (farmers.empty()) {
            cout << "No farmers available.\n";
            return;
        }

        for (const FarmerData& current : farmers) {
            cout << "\nFarmer ID: " << current.ID << '\n';
            cout << "Name: " << current.name << '\n';
            cout << "Age: " << current.age << '\n';
            cout << "Phone: " << current.phone << '\n';
            cout << "Address: " << current.addressof << '\n';
            cout << "Village: " << current.village << '\n';
        }
    }

    bool checkFarmerDetails() {
        int checkID = readIntPrompt("Enter the farmer ID which should be checked: ");

        for (size_t i = 0; i < farmers.size(); i++) {
            if (farmers[i].ID == checkID) {
                return true;
            }
        }

        return false;
    }

    bool validateFarmerReference(int farmerID) {
        for (const FarmerData& current : farmers) {
            if (current.ID == farmerID) {
                return true;
            }
        }
        return false;
    }

    bool checkFarmerExists(int id) const {
        for (const FarmerData& farmer : farmers) {
            if (farmer.ID == id) {
                return true;
            }
        }
        return false;
    }

    const vector<FarmerData>& getFarmers() const {
        return farmers;
    }
};

class Buyer {
    vector<BuyerData> buyers;

public:
    void saveToFile() {
        ofstream file("buyers.txt");

        if (!file.is_open()) {
            cout << "ERROR: Could not open buyers.txt\n";
            return;
        }

        for (const BuyerData& buyer : buyers) {
            file << buyer.ID << '\n'
                 << buyer.name << '\n'
                 << buyer.age << '\n'
                 << buyer.addressof << '\n'
                 << buyer.phone << '\n'
                 << buyer.buyertype << '\n';
        }

        file.close();
        cout << "Buyer data saved to: " << filesystem::absolute("buyers.txt").string() << '\n';
    }

    void loadFromFile() {
        ifstream file("buyers.txt");

        if (!file.is_open()) {
            cout << "No existing buyers.txt found. It will be created when you add a buyer.\n";
            return;
        }

        BuyerData buyer;
        while (file >> buyer.ID) {
            file.ignore(numeric_limits<streamsize>::max(), '\n');

            if (!getline(file, buyer.name)) break;
            if (!(file >> buyer.age)) break;

            file.ignore(numeric_limits<streamsize>::max(), '\n');

            if (!getline(file, buyer.addressof)) break;
            if (!getline(file, buyer.phone)) break;
            if (!getline(file, buyer.buyertype)) break;

            if (!checkBuyerExists(buyer.ID)) {
                buyers.push_back(buyer);
            }
        }

        file.close();
        cout << "Loaded " << buyers.size() << " buyer record(s) from buyers.txt\n";
    }

    void saveBinary() {
        ofstream file("buyers.dat", ios::binary);

        if (!file.is_open()) {
            cout << "ERROR: Could not open buyers.dat\n";
            return;
        }

        size_t count = buyers.size();
        file.write(reinterpret_cast<const char*>(&count), sizeof(count));

        for (const BuyerData& buyer : buyers) {
            file.write(reinterpret_cast<const char*>(&buyer.ID), sizeof(buyer.ID));
            writeString(file, buyer.name);
            file.write(reinterpret_cast<const char*>(&buyer.age), sizeof(buyer.age));
            writeString(file, buyer.addressof);
            writeString(file, buyer.phone);
            writeString(file, buyer.buyertype);
        }

        file.close();
    }

    bool loadBinary() {
        ifstream file("buyers.dat", ios::binary);

        if (!file.is_open()) {
            return false;
        }

        size_t count = 0;
        if (!file.read(reinterpret_cast<char*>(&count), sizeof(count)) || count > 100000) {
            file.close();
            return false;
        }

        vector<BuyerData> loaded;
        for (size_t i = 0; i < count; i++) {
            BuyerData buyer{};
            if (!file.read(reinterpret_cast<char*>(&buyer.ID), sizeof(buyer.ID))) return false;
            if (!readString(file, buyer.name)) return false;
            if (!file.read(reinterpret_cast<char*>(&buyer.age), sizeof(buyer.age))) return false;
            if (!readString(file, buyer.addressof)) return false;
            if (!readString(file, buyer.phone)) return false;
            if (!readString(file, buyer.buyertype)) return false;

            bool duplicate = false;
            for (const BuyerData& existing : loaded) {
                if (existing.ID == buyer.ID) {
                    duplicate = true;
                    break;
                }
            }
            if (!duplicate) {
                loaded.push_back(buyer);
            }
        }

        buyers = loaded;
        file.close();
        cout << "Loaded " << buyers.size() << " buyer record(s) from buyers.dat\n";
        return true;
    }

    void addbuyer() {
        BuyerData b;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter buyer details:\n";

        do {
            cout << "Name: ";
            getline(cin, b.name);
        } while (isBlank(b.name));

        do {
            b.age = readIntPrompt("Age: ");
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        } while (!isValidAge(b.age));

        do {
            cout << "Address: ";
            getline(cin, b.addressof);
        } while (isBlank(b.addressof));

        do {
            cout << "Phone: ";
            getline(cin, b.phone);
        } while (isBlank(b.phone));

        do {
            cout << "Buyer type: ";
            getline(cin, b.buyertype);
        } while (isBlank(b.buyertype));

        do {
            b.ID = readIntPrompt("ID: ");

            if(b.ID <= 0){
                cout << "Error: ID must be positive.\n";
                continue;
            }

            if(checkBuyerExists(b.ID)){
                cout <<  "Error : buyer already exists\n";
                continue;
            }

            break;

        }while(true);

        buyers.push_back(b);
        saveToFile();
        saveBinary();
        cout << "Buyer added successfully!\n";
    }

    void searchbuyer() {
        int id = readIntPrompt("Enter buyer ID: ");

        for (const BuyerData& current : buyers) {
            if (current.ID == id) {
                cout << "Buyer found!\n";
                cout << "Name: " << current.name << '\n';
                cout << "Age: " << current.age << '\n';
                cout << "Address: " << current.addressof << '\n';
                cout << "Phone: " << current.phone << '\n';
                cout << "Buyer type: " << current.buyertype << '\n';
                return;
            }
        }

        cout << "Buyer with ID " << id << " not found.\n";
    }

    void modifybuyer() {
        int searchID = readIntPrompt("Enter buyer ID to update: ");

        for (BuyerData& current : buyers) {
            if (current.ID == searchID) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                do {
                    cout << "New name: ";
                    getline(cin, current.name);
                } while (isBlank(current.name));

                do {
                    current.age = readIntPrompt("New age: ");
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                } while (!isValidAge(current.age));

                do {
                    cout << "New phone: ";
                    getline(cin, current.phone);
                } while (isBlank(current.phone));

                do {
                    cout << "New address: ";
                    getline(cin, current.addressof);
                } while (isBlank(current.addressof));

                do {
                    cout << "New buyer type: ";
                    getline(cin, current.buyertype);
                } while (isBlank(current.buyertype));

                saveToFile();
                saveBinary();
                cout << "Buyer details updated!\n";
                return;
            }
        }

        cout << "Buyer not found.\n";
    }

    void displayBuyer() {
        if (buyers.empty()) {
            cout << "No buyers available.\n";
            return;
        }

        for (const BuyerData& current : buyers) {
            cout << "\nBuyer ID: " << current.ID << '\n';
            cout << "Name: " << current.name << '\n';
            cout << "Age: " << current.age << '\n';
            cout << "Phone: " << current.phone << '\n';
            cout << "Address: " << current.addressof << '\n';
            cout << "Buyer type: " << current.buyertype << '\n';
        }
    }

    bool checkBuyerDetails() {
        int checkID = readIntPrompt("Enter the buyer ID which should be checked: ");

        for (size_t i = 0; i < buyers.size(); i++) {
            if (buyers[i].ID == checkID) {
                return true;
            }
        }

        return false;
    }

    bool hasBuyerID(int buyerID) const
    {
        for (const BuyerData& buyer : buyers)
        {
            if (buyer.ID == buyerID)
                return true;
        }

        return false;
    }

    bool checkBuyerExists(int ID) const{
        for(const BuyerData& buyer : buyers){
            if(buyer.ID == ID){
                return true;
            }   
        }
        return false;
    }
     
    const vector<BuyerData>& getBuyers() const
    {
        return buyers;
    }
};

class ProductManager {
    vector<productData> products;

public:

    void saveToFile() {
        ofstream file("products.txt");

        if (!file.is_open()) {
            cout << "ERROR: Could not open products.txt\n";
            return;
        }

        for (const productData& product : products) {
            file << product.productID << '\n'
                 << product.farmerID << '\n'
                 << product.productname << '\n'
                 << product.grade << '\n'
                 << product.price << '\n'
                 << product.harvestdate << '\n'
                 << product.quantity << '\n';
        }

        file.close();
        cout << "Product data saved to: " << filesystem::absolute("products.txt").string() << '\n';
    }

    void loadFromFile() {
        ifstream file("products.txt");

        if (!file.is_open()) {
            cout << "No existing products.txt found. It will be created when you add a product.\n";
            return;
        }

        productData product;
        while (file >> product.productID) {
            file.ignore(numeric_limits<streamsize>::max(), '\n');

            if (!(file >> product.farmerID)) break;
            file.ignore(numeric_limits<streamsize>::max(), '\n');

            if (!getline(file, product.productname)) break;
            if (!(file >> product.grade)) break;
            if (!(file >> product.price)) break;
            file.ignore(numeric_limits<streamsize>::max(), '\n');

            if (!getline(file, product.harvestdate)) break;
            if (!(file >> product.quantity)) break;
            file.ignore(numeric_limits<streamsize>::max(), '\n');

            if (!hasProductID(product.productID)) {
                products.push_back(product);
            }
        }

        file.close();
        cout << "Loaded " << products.size() << " product record(s) from products.txt\n";
    }

    void saveBinary() {
        ofstream file("products.dat", ios::binary);

        if (!file.is_open()) {
            cout << "ERROR: Could not open products.dat\n";
            return;
        }

        size_t count = products.size();
        file.write(reinterpret_cast<const char*>(&count), sizeof(count));

        for (const productData& product : products) {
            file.write(reinterpret_cast<const char*>(&product.productID), sizeof(product.productID));
            file.write(reinterpret_cast<const char*>(&product.farmerID), sizeof(product.farmerID));
            writeString(file, product.productname);
            file.write(reinterpret_cast<const char*>(&product.grade), sizeof(product.grade));
            file.write(reinterpret_cast<const char*>(&product.price), sizeof(product.price));
            writeString(file, product.harvestdate);
            file.write(reinterpret_cast<const char*>(&product.quantity), sizeof(product.quantity));
        }

        file.close();
    }

    bool loadBinary() {
        ifstream file("products.dat", ios::binary);

        if (!file.is_open()) {
            return false;
        }

        size_t count = 0;
        if (!file.read(reinterpret_cast<char*>(&count), sizeof(count)) || count > 100000) {
            file.close();
            return false;
        }

        vector<productData> loaded;
        for (size_t i = 0; i < count; i++) {
            productData product{};
            if (!file.read(reinterpret_cast<char*>(&product.productID), sizeof(product.productID))) return false;
            if (!file.read(reinterpret_cast<char*>(&product.farmerID), sizeof(product.farmerID))) return false;
            if (!readString(file, product.productname)) return false;
            if (!file.read(reinterpret_cast<char*>(&product.grade), sizeof(product.grade))) return false;
            if (!file.read(reinterpret_cast<char*>(&product.price), sizeof(product.price))) return false;
            if (!readString(file, product.harvestdate)) return false;
            if (!file.read(reinterpret_cast<char*>(&product.quantity), sizeof(product.quantity))) return false;

            bool duplicate = false;
            for (const productData& existing : loaded) {
                if (existing.productID == product.productID) {
                    duplicate = true;
                    break;
                }
            }
            if (!duplicate) {
                loaded.push_back(product);
            }
        }

        products = loaded;
        file.close();
        cout << "Loaded " << products.size() << " product record(s) from products.dat\n";
        return true;
    }

    bool validateFarmerReference(Farmer& f, int farmerID)
    {
        return f.validateFarmerReference(farmerID);
    }

    bool hasProductID(int productID) const
    {
        for (const productData& product : products) {
            if (product.productID == productID) return true;
        }
        return false;
    }

    double getProductPrice(int productID) const
    {
        for (const productData& product : products)
        {
            if (product.productID == productID)
                return product.price;
        }
        return 0.0;
    }

    const vector<productData>& getProducts() const
    {
        return products;
    }

    bool validateQuantity(int quantity)
    {
        if(quantity >= 1 && quantity <= 1000)
        {
            return true;
        }

        cout << "Error: Quantity must be between 1 and 1000.\n";
        return false;
    }

    void addproduct(Farmer& f)
    {
        cout << "Enter product details:" << endl;
        productData p;

        do{
            p.productID = readIntPrompt("Product ID: ");

            if (p.productID <= 0)
            {
                cout << "Error: Product ID must be positive.\n";
                continue;
            }

            if (hasProductID(p.productID))
            {
                cout << "Error: Product ID already exists.\n";
                continue;
            }

            break;
        } while (true);

        p.farmerID = readIntPrompt("Farmer ID: ");

        if(!validateFarmerReference(f, p.farmerID))
        {
            cout << "Error: Farmer ID does not exist. Product rejected.\n";
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        do
        {
            cout << "Product Name: ";
            getline(cin, p.productname);
        } while(isBlank(p.productname));

        do
        {
            cout << "Grade: ";
            cin >> p.grade;
        } while(!isValidGrade(p.grade));

        do
        {
            p.price = readDoublePrompt("Price: ");
        } while(!isValidPrice(p.price));

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        do
        {
            cout << "Harvest Date: ";
            getline(cin, p.harvestdate);
        } while(isBlank(p.harvestdate) || !isValidDate(p.harvestdate));

        do
        {
            p.quantity = readIntPrompt("Quantity: ");
        } while(!validateQuantity(p.quantity));

        if(p.productID <= 0)
        {
            cout << "Error: Invalid product details.\n";
            return;
        }

        products.push_back(p);

        saveToFile();
        saveBinary();
        cout << "Product added successfully!\n";
    }

    void displayproduct()
    {
        cout << "-----------------Display Product Details------------------\n";

        if(products.empty())
        {
            cout << "No products available.\n";
            return;
        }

        for(const productData& current : products)
        {
            cout << "Product ID : " << current.productID << endl;
            cout << "Farmer ID : " << current.farmerID << endl;
            cout << "Product Name : " << current.productname << endl;
            cout << "Product Grade : " << current.grade << endl;
            cout << "Product Price : " << current.price << endl;
            cout << "Product Harvest Date : " << current.harvestdate << endl;
            cout << "Product Quantity : " << current.quantity << endl;
            cout << "---------------------------------------------------------\n";
        }
    }

    void modifyproduct()
    {
        int modifyID = readIntPrompt("Enter the product ID which should be modified : ");

        for(size_t i = 0; i < products.size(); i++)
        {
            if(products[i].productID == modifyID)
            {
                cout << "Product found !\n";
                cout << "Enter new product details:\n";

                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                do
                {
                    cout << "Product Name : ";
                    getline(cin, products[i].productname);
                } while(isBlank(products[i].productname));

                do
                {
                    cout << "Product Grade : ";
                    cin >> products[i].grade;
                } while(!isValidGrade(products[i].grade));

                do
                {
                    products[i].price = readDoublePrompt("Product Price : ");
                } while(!isValidPrice(products[i].price));

                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                do
                {
                    cout << "Product Harvest Date : ";
                    getline(cin, products[i].harvestdate);
                } while(isBlank(products[i].harvestdate) || !isValidDate(products[i].harvestdate));

                do
                {
                    products[i].quantity = readIntPrompt("Product Quantity : ");
                } while(!validateQuantity(products[i].quantity));

                saveToFile();
                saveBinary();
                cout << "Product updated successfully!\n";
                return;
            }
        }
        
        cout << "Product not found.\n";
    }

    void sortproduct()
    {
        int choice;

        cout << "\n1. Sort by Product Name\n";
        cout << "2. Sort by Price\n";
        cout << "3. Sort by Quantity\n";
        choice = readIntPrompt("Enter your choice: ");

        if(choice < 1 || choice > 3)
        {
            cout << "Invalid sorting choice.\n";
            return;
        }

        if(products.size() < 2)
        {
            cout << "Not enough products to sort.\n";
            return;
        }

        for(size_t i = 0; i + 1 < products.size(); i++)
        {
            for(size_t j = 0; j + i + 1 < products.size(); j++)
            {
                bool swapNeeded = false;

                if(choice == 1 &&
                   products[j].productname > products[j+1].productname)
                {
                    swapNeeded = true;
                }

                else if(choice == 2 &&
                        products[j].price > products[j+1].price)
                {
                    swapNeeded = true;
                }

                else if(choice == 3 &&
                        products[j].quantity > products[j+1].quantity)
                {
                    swapNeeded = true;
                }

                if(swapNeeded)
                {
                    swap(products[j], products[j+1]);
                }
            }
        }
        saveToFile();
        saveBinary();
        cout << "Products sorted successfully!\n";
        displayproduct();
    }

    void searchproduct() const
    {
        int searchID = readIntPrompt("Enter the product ID which should be searched : ");

        for (const productData& current : products)
        {
            if (current.productID == searchID)
            {
                cout << "Product found!\n";
                cout << "Product ID : " << current.productID << endl;
                cout << "Farmer ID : " << current.farmerID << endl;
                cout << "Product Name : " << current.productname << endl;
                cout << "Product Grade : " << current.grade << endl;
                cout << "Product Price : " << current.price << endl;
                cout << "Product Harvest Date : " << current.harvestdate << endl;
                cout << "Product Quantity : " << current.quantity << endl;
                return;
            }
        }

        cout << "Product with ID " << searchID << " not found.\n";
    }
};

class InventoryManager{
    public:

        vector<Inventory> inventory;

        void saveInventory()
        {
            ofstream fout("inventory.txt");
            if (!fout.is_open()) {
                    cout << "ERROR: Could not open inventory.txt\n";
                    return;
                }

            for(size_t i = 0; i < inventory.size(); i++)
            {
                fout << inventory[i].lotID << " "
                    << inventory[i].productID << " "
                    << inventory[i].harvestedQty << " "
                    << inventory[i].availableQty << " "
                    << inventory[i].reservedQty << " "
                    << inventory[i].soldQty << endl;
            }

            fout.close();
        }

        void loadInventory()
        {
            ifstream fin("inventory.txt");
            if (!fin.is_open())
            {
                cout << "No existing inventory.txt found. It will be created when you add a lot.\n";
                return;
            }
            Inventory temp{};
            while ( fin >> temp.lotID >> temp.productID >> temp.harvestedQty >> temp.availableQty >> temp.reservedQty >> temp.soldQty )
            {
                if (!hasLot(temp.lotID))
                {
                    inventory.push_back(temp);
                }
            }

            fin.close();
        }

        void saveBinary()
        {
            ofstream file("inventory.dat", ios::binary);

            if (!file.is_open())
            {
                cout << "ERROR: Could not open inventory.dat\n";
                return;
            }

            size_t count = inventory.size();
            file.write(reinterpret_cast<const char*>(&count), sizeof(count));

            for (const Inventory& inv : inventory)
            {
                file.write(reinterpret_cast<const char*>(&inv.lotID), sizeof(inv.lotID));
                file.write(reinterpret_cast<const char*>(&inv.productID), sizeof(inv.productID));
                file.write(reinterpret_cast<const char*>(&inv.harvestedQty), sizeof(inv.harvestedQty));
                file.write(reinterpret_cast<const char*>(&inv.availableQty), sizeof(inv.availableQty));
                file.write(reinterpret_cast<const char*>(&inv.reservedQty), sizeof(inv.reservedQty));
                file.write(reinterpret_cast<const char*>(&inv.soldQty), sizeof(inv.soldQty));
            }

            file.close();
        }

        bool loadBinary()
        {
            ifstream file("inventory.dat", ios::binary);

            if (!file.is_open())
            {
                return false;
            }

            size_t count = 0;
            if (!file.read(reinterpret_cast<char*>(&count), sizeof(count)) || count > 100000)
            {
                file.close();
                return false;
            }

            vector<Inventory> loaded;
            for (size_t i = 0; i < count; i++)
            {
                Inventory inv{};
                if (!file.read(reinterpret_cast<char*>(&inv.lotID), sizeof(inv.lotID))) return false;
                if (!file.read(reinterpret_cast<char*>(&inv.productID), sizeof(inv.productID))) return false;
                if (!file.read(reinterpret_cast<char*>(&inv.harvestedQty), sizeof(inv.harvestedQty))) return false;
                if (!file.read(reinterpret_cast<char*>(&inv.availableQty), sizeof(inv.availableQty))) return false;
                if (!file.read(reinterpret_cast<char*>(&inv.reservedQty), sizeof(inv.reservedQty))) return false;
                if (!file.read(reinterpret_cast<char*>(&inv.soldQty), sizeof(inv.soldQty))) return false;

                bool duplicate = false;
                for (const Inventory& existing : loaded)
                {
                    if (existing.lotID == inv.lotID)
                    {
                        duplicate = true;
                        break;
                    }
                }
                if (!duplicate)
                {
                    loaded.push_back(inv);
                }
            }

            inventory = loaded;
            file.close();
            cout << "Loaded " << inventory.size() << " inventory record(s) from inventory.dat\n";
            return true;
        }
        
        void addLot(ProductManager& products)
        {
            Inventory inv{};
            inv.lotID = readIntPrompt("Enter the lot ID: ");
            if (inv.lotID <= 0) {
                cout << "Invalid lot ID. Must be positive.\n";
                return;
            }
            for (const Inventory& current : inventory) {
                if (current.lotID == inv.lotID) {
                    cout << "Duplicate lot ID found!\n";
                    return;
                }
            }

            inv.productID = readIntPrompt("Enter the product ID: ");
            if (!products.hasProductID(inv.productID)) {
                cout << "Error: Product ID does not exist. Lot rejected.\n";
                return;
            }

            inv.harvestedQty = readIntPrompt("Enter the harvested quantity: ");
            if (inv.harvestedQty <= 0) {
                cout << "Invalid harvested quantity!\n";
                return;
            }
            inv.availableQty = inv.harvestedQty;
            inv.reservedQty = 0;
            inv.soldQty = 0;
            inventory.push_back(inv);
            saveInventory();
            saveBinary();
            cout << "Lot added successfully!\n";
        }

        void search ()

        {
            int searchID = readIntPrompt("Enter the lot ID which should be searched :") ;
            for( size_t i=0 ; i<inventory.size() ; i++)
            {
                if( inventory[i].lotID == searchID )
                {
                    cout<<" Lot found !"<<endl ;
                    cout<<"Lot ID : "<<inventory[i].lotID<<endl ;
                    cout<<"Produce ID : "<<inventory[i].productID<<endl ;
                    cout<<"Harvested Quantity : "<<inventory[i].harvestedQty<<endl ;
                    cout<<"Available Quantity : "<<inventory[i].availableQty<<endl ;
                    cout<<"Reserved Quantity : "<<inventory[i].reservedQty<<endl ;
                    cout<<"Sold Quantity : "<<inventory[i].soldQty<<endl ;
                    return ;
                }
            }
            cout<<" Lot with ID "<<searchID<<" not found !"<<endl ;

        }

        void modifyInventory()

        {
            int searchID = readIntPrompt("Enter the lot ID which should be modified :") ;
            for( size_t i=0 ; i<inventory.size() ; i++)
            {
                if( inventory[i].lotID == searchID )
                {
                    cout<<" Lot found !"<<endl ;
                    int newHarvestedQty = readIntPrompt("Enter new harvested quantity :") ;
                    if( newHarvestedQty <= 0 || newHarvestedQty < inventory[i].reservedQty + inventory[i].soldQty )
                    {
                        cout<<" Invalid harvested quantity !"<<endl ;
                        return ;
                    }
                    inventory[i].harvestedQty = newHarvestedQty ;
                    inventory[i].availableQty = inventory[i].harvestedQty - inventory[i].reservedQty - inventory[i].soldQty ;
                    saveInventory() ;
                    saveBinary() ;
                    cout<<" Inventory updated successfully !"<<endl ;
                    return ;
                }
            }
            cout<<" Lot with ID "<<searchID<<" not found !"<<endl ;

        }

        void checkAvailability()
        {
            int searchID = readIntPrompt("Enter the lot ID :");
            int requiredQty;
            for( size_t i=0 ; i<inventory.size() ; i++)
            {
                if( inventory[i].lotID == searchID )
                {
                    cout<<" Lot found !"<<endl ;
                    requiredQty = readIntPrompt("Enter the requried Quantity :");
                    if(requiredQty <= 0)
                    {
                        cout << "Invalid required quantity!" << endl;
                        return;
                    }
                    if( requiredQty <= inventory[i].availableQty )
                    {
                        cout<<" Required quantity is available !"<<endl ;
                    }
                    else
                    {
                        cout<<" Required quantity is not available !"<<endl ;
                    }
                    
                }
            }
            
        }

        void reserveQuantity()
        {
            int searchID = readIntPrompt("Enter the lot ID :");
            int requiredQty;
            for( size_t i=0 ; i<inventory.size() ; i++)
            {
                if( inventory[i].lotID == searchID )
                {
                    cout<<" Lot found !"<<endl ;
                    requiredQty = readIntPrompt("Enter the requried Quantity :");
                    if(requiredQty <= 0)
                    {
                        cout << "Invalid required quantity!" << endl;
                        return;
                    }
                    if( requiredQty <= inventory[i].availableQty )
                    {
                        inventory[i].reservedQty += requiredQty ;
                        inventory[i].availableQty -= requiredQty ;
                        saveInventory() ;
                        saveBinary() ;
                        cout<<" Required quantity is reserved successfully !"<<endl ;
                    }
                    else
                    {
                        cout<<" Required quantity is not available !"<<endl ;
                    }
                    
                }
            }
            
        }

        void releaseStock ()
        {
            int searchID = readIntPrompt("Enter the lot ID :");
            int requiredQty;
            for( size_t i=0 ; i<inventory.size() ; i++ )
            {
                if( inventory[i].lotID == searchID )
                {
                    cout<<" lot Found ! "<<endl ;
                    requiredQty = readIntPrompt(" Enter the Quantity to be realeased :");
                    if (requiredQty <= 0)
                    {
                        cout << "Invalid required quantity!" << endl;
                        return;
                    }
                    if( requiredQty <= inventory[i].reservedQty)
                    {
                        inventory[i].reservedQty -= requiredQty ;
                        inventory[i].availableQty += requiredQty ;
                        saveInventory() ;
                        saveBinary() ;
                        cout<<" Required quantity is released successfully !"<<endl ;
                    }
                    else
                    {
                        cout<<" Required quantity is not available in reserved stock !"<<endl ;
                    }
                }
            }
        }
        
        void sellStock ()
        {
            int searchID = readIntPrompt("Enter the lot ID :");
            int requiredQty;
            for( size_t i=0 ; i<inventory.size() ; i++ )
            {
                if( inventory[i].lotID == searchID )
                {
                    cout<<" lot Found ! "<<endl ;
                    requiredQty = readIntPrompt(" Enter the Quantity to be sold :");
                    if (requiredQty <= 0)
                    {
                        cout << "Invalid required quantity!" << endl;
                        return;
                    }
                    if( requiredQty <= inventory[i].reservedQty)
                    {
                        inventory[i].reservedQty -= requiredQty ;
                        inventory[i].soldQty += requiredQty ;
                        saveInventory() ;
                        saveBinary() ;
                        cout<<" Required quantity is sold successfully !"<<endl ;
                    }
                    else
                    {
                        cout<<" Required quantity is not available in reserved stock !"<<endl ;
                    }
                }
            }
        }
        
        void displayInventory()
        {
            if (inventory.empty()) {
                cout << "No inventory lots available.\n";
                return;
            }
            for (const Inventory& item : inventory) {
                cout << "\nLot ID: " << item.lotID
                     << "\nProduct ID: " << item.productID
                     << "\nHarvested: " << item.harvestedQty
                     << "\nAvailable: " << item.availableQty
                     << "\nReserved: " << item.reservedQty
                     << "\nSold: " << item.soldQty << "\n";
            }
        }

        void lowStockReport()
        {
            cout<<"-----------------Low Stock Report------------------\n";
            int count = 0;
            for( size_t i=0 ; i<inventory.size() ; i++)
            {
                if( inventory[i].availableQty < 10 )
                {
                    cout<<"Lot ID : "<<inventory[i].lotID<<endl ;
                    cout<<"Produce ID : "<<inventory[i].productID<<endl ;
                    cout<<"Harvested Quantity : "<<inventory[i].harvestedQty<<endl ;
                    cout<<"Available Quantity : "<<inventory[i].availableQty<<endl ;
                    cout<<"Reserved Quantity : "<<inventory[i].reservedQty<<endl ;
                    cout<<"Sold Quantity : "<<inventory[i].soldQty<<endl ;
                    cout<<"---------------------------------------------------------\n";
                    count++;
                }
            }
            if (count == 0)
            {
                cout<<"No low-stock inventory lots found.\n";
            }
        }

        bool hasLot(int lotID) const
        {
            for (const Inventory& item : inventory)
            {
                if (item.lotID == lotID)
                    return true;
            }

            return false;
        }

        bool reserveQuantity(int lotID, int quantity)
        {
            if (quantity <= 0)
                return false;

            for (Inventory& item : inventory)
            {
                if (item.lotID == lotID)
                {
                    if (item.availableQty < quantity)
                        return false;

                    item.availableQty -= quantity;
                    item.reservedQty += quantity;
                    saveInventory();
                    saveBinary();
                    return true;
                }
            }

            return false;
        }

        bool releaseStock(int lotID, int quantity)
        {
            if (quantity <= 0)
                return false;

            for (Inventory& item : inventory)
            {
                if (item.lotID == lotID)
                {
                    if (item.reservedQty < quantity)
                        return false;

                    item.reservedQty -= quantity;
                    item.availableQty += quantity;
                    saveInventory();
                    saveBinary();
                    return true;
                }
            }

            return false;
        }

        bool sellStock(int lotID, int quantity)
        {
            if (quantity <= 0)
                return false;

            for (Inventory& item : inventory)
            {
                if (item.lotID == lotID)
                {
                    if (item.reservedQty < quantity)
                        return false;

                    item.reservedQty -= quantity;
                    item.soldQty += quantity;
                    saveInventory();
                    saveBinary();
                    return true;
                }
            }

            return false;
        }

        int getProductID(int lotID) const
        {
            for (const Inventory& item : inventory)
            {
                if (item.lotID == lotID)
                    return item.productID;
            }
            return -1;
        }
};

class OrderManager{
    vector<orderData> orders;

public:

    void saveToFile()
    {
        ofstream file("orders.txt");

        if (!file.is_open())
        {
            cout << "ERROR: Could not open orders.txt\n";
            return;
        }

        for (const orderData& order : orders)
        {
            file << order.orderID << '\n'
                 << order.buyerID << '\n'
                 << order.lotID << '\n'
                 << order.quantity << '\n'
                 << order.orderStatus << '\n';
        }

        file.close();
    }

    void loadFromFile()
    {
        ifstream file("orders.txt");

        if (!file.is_open())
        {
            cout << "No existing orders.txt found.\n";
            return;
        }

        orderData order;

        while (file >> order.orderID)
        {
            file.ignore(numeric_limits<streamsize>::max(), '\n');

            if (!(file >> order.buyerID))
                break;

            file.ignore(numeric_limits<streamsize>::max(), '\n');

            if (!(file >> order.lotID))
                break;

            file.ignore(numeric_limits<streamsize>::max(), '\n');

            if (!(file >> order.quantity))
                break;

            file.ignore(numeric_limits<streamsize>::max(), '\n');

            if (!getline(file, order.orderStatus))
                break;

            if (!hasOrderID(order.orderID))
            {
                orders.push_back(order);
            }
        }

        file.close();

        cout << "Loaded " << orders.size()
             << " order record(s).\n";
    }

    void saveBinary()
    {
        ofstream file("orders.dat", ios::binary);

        if (!file.is_open())
        {
            cout << "ERROR: Could not open orders.dat\n";
            return;
        }

        size_t count = orders.size();
        file.write(reinterpret_cast<const char*>(&count), sizeof(count));

        for (const orderData& order : orders)
        {
            file.write(reinterpret_cast<const char*>(&order.orderID), sizeof(order.orderID));
            file.write(reinterpret_cast<const char*>(&order.buyerID), sizeof(order.buyerID));
            file.write(reinterpret_cast<const char*>(&order.lotID), sizeof(order.lotID));
            file.write(reinterpret_cast<const char*>(&order.quantity), sizeof(order.quantity));
            writeString(file, order.orderStatus);
        }

        file.close();
    }

    bool loadBinary()
    {
        ifstream file("orders.dat", ios::binary);

        if (!file.is_open())
        {
            return false;
        }

        size_t count = 0;
        if (!file.read(reinterpret_cast<char*>(&count), sizeof(count)) || count > 100000)
        {
            file.close();
            return false;
        }

        vector<orderData> loaded;
        for (size_t i = 0; i < count; i++)
        {
            orderData order{};
            if (!file.read(reinterpret_cast<char*>(&order.orderID), sizeof(order.orderID))) return false;
            if (!file.read(reinterpret_cast<char*>(&order.buyerID), sizeof(order.buyerID))) return false;
            if (!file.read(reinterpret_cast<char*>(&order.lotID), sizeof(order.lotID))) return false;
            if (!file.read(reinterpret_cast<char*>(&order.quantity), sizeof(order.quantity))) return false;
            if (!readString(file, order.orderStatus)) return false;

            bool duplicate = false;
            for (const orderData& existing : loaded)
            {
                if (existing.orderID == order.orderID)
                {
                    duplicate = true;
                    break;
                }
            }
            if (!duplicate)
            {
                loaded.push_back(order);
            }
        }

        orders = loaded;
        file.close();
        cout << "Loaded " << orders.size() << " order record(s) from orders.dat\n";
        return true;
    }

    bool hasOrderID(int orderID) const
    {
        for (const orderData& order : orders)
        {
            if (order.orderID == orderID)
                return true;
        }

        return false;
    }

    void addOrder(InventoryManager& inventory, Buyer& buyers){
        orderData newOrder{};

        newOrder.orderID = readIntPrompt("Enter Order ID: ");

        if (newOrder.orderID <= 0 ||
            hasOrderID(newOrder.orderID))
        {
            cout << "Invalid or duplicate Order ID.\n";
            return;
        }

        newOrder.buyerID = readIntPrompt("Enter Buyer ID: ");

        if (!buyers.hasBuyerID(newOrder.buyerID))
        {
            cout << "Buyer ID does not exist.\n";
            return;
        }

        newOrder.lotID = readIntPrompt("Enter Lot ID: ");

        if (!inventory.hasLot(newOrder.lotID))
        {
            cout << "Lot ID does not exist.\n";
            return;
        }

        newOrder.quantity = readIntPrompt("Enter Quantity: ");

        if (newOrder.quantity <= 0)
        {
            cout << "Quantity must be greater than zero.\n";
            return;
        }

        bool lotFound = false;

        for (const Inventory& item : inventory.inventory)
        {
            if (item.lotID == newOrder.lotID)
            {
                lotFound = true;

                if (newOrder.quantity > item.availableQty)
                {
                    cout << "Insufficient available stock.\n";
                    return;
                }

                break;
            }
        }

        if (!lotFound)
        {
            cout << "Lot not found.\n";
            return;
        }

        newOrder.orderStatus = "Pending";

        orders.push_back(newOrder);
        saveToFile();
        saveBinary();

        cout << "Order placed successfully. Status: Pending\n";
    }

    void displayOrders() const{
        if (orders.empty())
        {
            cout << "No orders available.\n";
            return;
        }

        for (const orderData& order : orders)
        {
            cout << "\nOrder ID: " << order.orderID
                 << "\nBuyer ID: " << order.buyerID
                 << "\nLot ID: " << order.lotID
                 << "\nQuantity: " << order.quantity
                 << "\nStatus: " << order.orderStatus
                 << "\n-------------------------\n";
        }
    }

    void searchOrder() const{
        int searchID = readIntPrompt("Enter Order ID: ");

        for (const orderData& order : orders)
        {
            if (order.orderID == searchID)
            {
                cout << "\nOrder ID: " << order.orderID
                     << "\nBuyer ID: " << order.buyerID
                     << "\nLot ID: " << order.lotID
                     << "\nQuantity: " << order.quantity
                     << "\nStatus: " << order.orderStatus
                     << '\n';
                return;
            }
        }

        cout << "Order not found.\n";
    }

    void trackOrderStatus(InventoryManager& inventory){
        int orderID;
        int choice;

        orderID = readIntPrompt("Enter Order ID: ");

        for (orderData& order : orders)
        {
            if (order.orderID != orderID)
                continue;

            cout << "\nCurrent Status: "
                 << order.orderStatus << '\n';

            cout << "\n1. Confirm\n";
            cout << "2. Ship\n";
            cout << "3. Deliver\n";
            cout << "4. Cancel\n";
            choice = readIntPrompt("Enter choice: ");

            string newStatus;

            switch (choice)
            {
                case 1:
                    newStatus = "Confirmed";
                    break;

                case 2:
                    newStatus = "Shipped";
                    break;

                case 3:
                    newStatus = "Delivered";
                    break;

                case 4:
                    newStatus = "Cancelled";
                    break;

                default:
                    cout << "Invalid choice.\n";
                    return;
            }

            if (newStatus == "Confirmed")
            {
                if (order.orderStatus != "Pending")
                {
                    cout << "Only pending orders can be confirmed.\n";
                    return;
                }

                if (!inventory.reserveQuantity(
                        order.lotID, order.quantity))
                {
                    cout << "Unable to reserve stock.\n";
                    return;
                }
            }
            else if (newStatus == "Shipped")
            {
                if (order.orderStatus != "Confirmed")
                {
                    cout << "Only confirmed orders can be shipped.\n";
                    return;
                }

                if (!inventory.sellStock(
                        order.lotID, order.quantity))
                {
                    cout << "Unable to update sold stock.\n";
                    return;
                }
            }
            else if (newStatus == "Delivered")
            {
                if (order.orderStatus != "Shipped")
                {
                    cout << "Only shipped orders can be delivered.\n";
                    return;
                }
            }
            else if (newStatus == "Cancelled")
            {
                if (order.orderStatus == "Pending")
                {
                }
                else if (order.orderStatus == "Confirmed")
                {
                    if (!inventory.releaseStock(
                            order.lotID, order.quantity))
                    {
                        cout << "Unable to release reserved stock.\n";
                        return;
                    }
                }
                else
                {
                    cout << "This order cannot be cancelled.\n";
                    return;
                }
            }

            order.orderStatus = newStatus;
            saveToFile();
            saveBinary();

            cout << "Order status updated to "
                 << order.orderStatus << ".\n";

            return;
        }

        cout << "Order ID not found.\n";
    }

    const vector<orderData>& getOrders() const
    {
        return orders;
    }

    bool getOrder(int orderID, orderData& outOrder) const
    {
        for (const orderData& order : orders)
        {
            if (order.orderID == orderID)
            {
                outOrder = order;
                return true;
            }
        }
        return false;
    }
};

class InvoiceManager {
    vector<InvoiceData> invoice;

    public:
    void saveToFile(){
        ofstream file("invoices.txt");

        if (!file.is_open())
        {
            cout << "ERROR: Could not open invoices.txt\n";
            return;
        }

        for (const InvoiceData& inv : invoice)
        {
            file << inv.invoiceID << '\n'
                 << inv.orderID << '\n'
                 << inv.buyerID << '\n'
                 << inv.subtotal << '\n'
                 << inv.totalAmount << '\n'
                 << inv.invoiceDate << '\n'
                 << inv.invoiceStatus << '\n';
        }

        file.close();
    }

    void loadFromFile(){
        ifstream file("invoices.txt");

        if (!file.is_open())
        {
            cout << "No existing invoices.txt found.\n";
            return;
        }

        InvoiceData inv;

        while (file >> inv.invoiceID)
        {
            file.ignore(numeric_limits<streamsize>::max(), '\n');

            if (!(file >> inv.orderID))
                break;

            file.ignore(numeric_limits<streamsize>::max(), '\n');

            if (!(file >> inv.buyerID))
                break;

            file.ignore(numeric_limits<streamsize>::max(), '\n');

            if (!(file >> inv.subtotal))
                break;

            file.ignore(numeric_limits<streamsize>::max(), '\n');

            if (!(file >> inv.totalAmount))
                break;

            file.ignore(numeric_limits<streamsize>::max(), '\n');

            if (!getline(file, inv.invoiceDate))
                break;

            if (!getline(file, inv.invoiceStatus))
                break;

            if (!hasInvoiceID(inv.invoiceID))
            {
                invoice.push_back(inv);
            }
        }

        file.close();

        cout << "Loaded " << invoice.size()
             << " invoice record(s).\n";
    }

    void saveBinary()
    {
        ofstream file("invoices.dat", ios::binary);

        if (!file.is_open())
        {
            cout << "ERROR: Could not open invoices.dat\n";
            return;
        }

        size_t count = invoice.size();
        file.write(reinterpret_cast<const char*>(&count), sizeof(count));

        for (const InvoiceData& inv : invoice)
        {
            file.write(reinterpret_cast<const char*>(&inv.invoiceID), sizeof(inv.invoiceID));
            file.write(reinterpret_cast<const char*>(&inv.orderID), sizeof(inv.orderID));
            file.write(reinterpret_cast<const char*>(&inv.buyerID), sizeof(inv.buyerID));
            file.write(reinterpret_cast<const char*>(&inv.subtotal), sizeof(inv.subtotal));
            file.write(reinterpret_cast<const char*>(&inv.totalAmount), sizeof(inv.totalAmount));
            writeString(file, inv.invoiceDate);
            writeString(file, inv.invoiceStatus);
        }

        file.close();
    }

    bool loadBinary()
    {
        ifstream file("invoices.dat", ios::binary);

        if (!file.is_open())
        {
            return false;
        }

        size_t count = 0;
        if (!file.read(reinterpret_cast<char*>(&count), sizeof(count)) || count > 100000)
        {
            file.close();
            return false;
        }

        vector<InvoiceData> loaded;
        for (size_t i = 0; i < count; i++)
        {
            InvoiceData inv{};
            if (!file.read(reinterpret_cast<char*>(&inv.invoiceID), sizeof(inv.invoiceID))) return false;
            if (!file.read(reinterpret_cast<char*>(&inv.orderID), sizeof(inv.orderID))) return false;
            if (!file.read(reinterpret_cast<char*>(&inv.buyerID), sizeof(inv.buyerID))) return false;
            if (!file.read(reinterpret_cast<char*>(&inv.subtotal), sizeof(inv.subtotal))) return false;
            if (!file.read(reinterpret_cast<char*>(&inv.totalAmount), sizeof(inv.totalAmount))) return false;
            if (!readString(file, inv.invoiceDate)) return false;
            if (!readString(file, inv.invoiceStatus)) return false;

            bool duplicate = false;
            for (const InvoiceData& existing : loaded)
            {
                if (existing.invoiceID == inv.invoiceID)
                {
                    duplicate = true;
                    break;
                }
            }
            if (!duplicate)
            {
                loaded.push_back(inv);
            }
        }

        invoice = loaded;
        file.close();
        cout << "Loaded " << invoice.size() << " invoice record(s) from invoices.dat\n";
        return true;
    }

    bool hasInvoiceID(int invoiceID) const
    {
        for (const InvoiceData& inv : invoice)
        {
            if (inv.invoiceID == invoiceID)
                return true;
        }

        return false;
    }

    bool hasInvoiceForOrder(int orderID) const
    {
        for (const InvoiceData& inv : invoice)
        {
            if (inv.orderID == orderID)
                return true;
        }

        return false;
    }

    void generateInvoice(OrderManager& orders, InventoryManager& inventory, ProductManager& products){
        InvoiceData newInvoice{};

        newInvoice.invoiceID = readIntPrompt("Enter Invoice ID: ");

        if (newInvoice.invoiceID <= 0 || hasInvoiceID(newInvoice.invoiceID))
        {
            cout << "Invalid or duplicate Invoice ID.\n";
            return;
        }

        newInvoice.orderID = readIntPrompt("Enter Order ID: ");

        orderData ord{};
        if (!orders.getOrder(newInvoice.orderID, ord))
        {
            cout << "Order ID does not exist.\n";
            return;
        }

        if (hasInvoiceForOrder(newInvoice.orderID))
        {
            cout << "Invoice already exists for this order.\n";
            return;
        }

        if (ord.orderStatus == "Cancelled")
        {
            cout << "Cannot generate invoice for a cancelled order.\n";
            return;
        }

        int prodID = inventory.getProductID(ord.lotID);
        if (prodID == -1)
        {
            cout << "Product not found for order lot.\n";
            return;
        }

        double price = products.getProductPrice(prodID);
        if (price <= 0)
        {
            cout << "Invalid product price.\n";
            return;
        }

        newInvoice.buyerID = ord.buyerID;
        newInvoice.subtotal = ord.quantity * price;
        newInvoice.totalAmount = newInvoice.subtotal;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        do
        {
            cout << "Enter Invoice Date (YYYY-MM-DD): ";
            getline(cin, newInvoice.invoiceDate);
        } while (isBlank(newInvoice.invoiceDate) || !isValidDate(newInvoice.invoiceDate));

        newInvoice.invoiceStatus = "Unpaid";

        invoice.push_back(newInvoice);
        saveToFile();
        saveBinary();

        cout << "Invoice generated successfully! Total Amount: " << newInvoice.totalAmount << '\n';
    }

    void searchInvoice() const{
        int searchID = readIntPrompt("Enter Invoice ID: ");

        for (const InvoiceData& inv : invoice)
        {
            if (inv.invoiceID == searchID)
            {
                cout << "\nInvoice ID: " << inv.invoiceID
                     << "\nOrder ID: " << inv.orderID
                     << "\nBuyer ID: " << inv.buyerID
                     << "\nSubtotal: " << inv.subtotal
                     << "\nTotal Amount: " << inv.totalAmount
                     << "\nInvoice Date: " << inv.invoiceDate
                     << "\nStatus: " << inv.invoiceStatus
                     << '\n';
                return;
            }
        }

        cout << "Invoice not found.\n";
    }

    void displayInvoice() const{
        if (invoice.empty())
        {
            cout << "No invoices available.\n";
            return;
        }

        for (const InvoiceData& inv : invoice)
        {
            cout << "\nInvoice ID: " << inv.invoiceID
                 << "\nOrder ID: " << inv.orderID
                 << "\nBuyer ID: " << inv.buyerID
                 << "\nSubtotal: " << inv.subtotal
                 << "\nTotal Amount: " << inv.totalAmount
                 << "\nInvoice Date: " << inv.invoiceDate
                 << "\nStatus: " << inv.invoiceStatus
                 << "\n-------------------------\n";
        }
    }

    void calculateTotal() const{
        int searchID = readIntPrompt("Enter Invoice ID: ");

        for (const InvoiceData& inv : invoice)
        {
            if (inv.invoiceID == searchID)
            {
                cout << "\nInvoice ID: " << inv.invoiceID
                     << "\nSubtotal: " << inv.subtotal
                     << "\nTotal Amount: " << inv.totalAmount
                     << "\nStatus: " << inv.invoiceStatus
                     << '\n';
                return;
            }
        }

        cout << "Invoice not found.\n";
    }

    const vector<InvoiceData>& getInvoices() const
    {
        return invoice;
    }

    bool getInvoice(int invoiceID, InvoiceData& outInv) const
    {
        for (const InvoiceData& inv : invoice)
        {
            if (inv.invoiceID == invoiceID)
            {
                outInv = inv;
                return true;
            }
        }
        return false;
    }

    void updateInvoiceStatus(int invoiceID, const string& status)
    {
        for (InvoiceData& inv : invoice)
        {
            if (inv.invoiceID == invoiceID)
            {
                inv.invoiceStatus = status;
                saveToFile();
                saveBinary();
                return;
            }
        }
    }
};

class PaymentManager {
    vector<PaymentData> payments;

    public:
    void saveToFile(){
        ofstream file("payments.txt");

        if (!file.is_open())
        {
            cout << "ERROR: Could not open payments.txt\n";
            return;
        }

        for (const PaymentData& p : payments)
        {
            file << p.paymentID << '\n'
                 << p.invoiceID << '\n'
                 << p.amountPaid << '\n'
                 << p.paymentDate << '\n'
                 << p.paymentMethod << '\n';
        }

        file.close();
    }
    
    void loadFromFile(){
        ifstream file("payments.txt");

        if (!file.is_open())
        {
            cout << "No existing payments.txt found.\n";
            return;
        }

        PaymentData p;

        while (file >> p.paymentID)
        {
            file.ignore(numeric_limits<streamsize>::max(), '\n');

            if (!(file >> p.invoiceID))
                break;

            file.ignore(numeric_limits<streamsize>::max(), '\n');

            if (!(file >> p.amountPaid))
                break;

            file.ignore(numeric_limits<streamsize>::max(), '\n');

            if (!getline(file, p.paymentDate))
                break;

            if (!getline(file, p.paymentMethod))
                break;

            if (!hasPaymentID(p.paymentID))
            {
                payments.push_back(p);
            }
        }

        file.close();

        cout << "Loaded " << payments.size()
             << " payment record(s).\n";
    }

    void saveBinary()
    {
        ofstream file("payments.dat", ios::binary);

        if (!file.is_open())
        {
            cout << "ERROR: Could not open payments.dat\n";
            return;
        }

        size_t count = payments.size();
        file.write(reinterpret_cast<const char*>(&count), sizeof(count));

        for (const PaymentData& p : payments)
        {
            file.write(reinterpret_cast<const char*>(&p.paymentID), sizeof(p.paymentID));
            file.write(reinterpret_cast<const char*>(&p.invoiceID), sizeof(p.invoiceID));
            file.write(reinterpret_cast<const char*>(&p.amountPaid), sizeof(p.amountPaid));
            writeString(file, p.paymentDate);
            writeString(file, p.paymentMethod);
        }

        file.close();
    }

    bool loadBinary()
    {
        ifstream file("payments.dat", ios::binary);

        if (!file.is_open())
        {
            return false;
        }

        size_t count = 0;
        if (!file.read(reinterpret_cast<char*>(&count), sizeof(count)) || count > 100000)
        {
            file.close();
            return false;
        }

        vector<PaymentData> loaded;
        for (size_t i = 0; i < count; i++)
        {
            PaymentData p{};
            if (!file.read(reinterpret_cast<char*>(&p.paymentID), sizeof(p.paymentID))) return false;
            if (!file.read(reinterpret_cast<char*>(&p.invoiceID), sizeof(p.invoiceID))) return false;
            if (!file.read(reinterpret_cast<char*>(&p.amountPaid), sizeof(p.amountPaid))) return false;
            if (!readString(file, p.paymentDate)) return false;
            if (!readString(file, p.paymentMethod)) return false;

            bool duplicate = false;
            for (const PaymentData& existing : loaded)
            {
                if (existing.paymentID == p.paymentID)
                {
                    duplicate = true;
                    break;
                }
            }
            if (!duplicate)
            {
                loaded.push_back(p);
            }
        }

        payments = loaded;
        file.close();
        cout << "Loaded " << payments.size() << " payment record(s) from payments.dat\n";
        return true;
    }

    bool hasPaymentID(int paymentID) const
    {
        for (const PaymentData& p : payments)
        {
            if (p.paymentID == paymentID)
                return true;
        }

        return false;
    }

    double getTotalPaidForInvoice(int invoiceID) const
    {
        double total = 0.0;
        for (const PaymentData& p : payments)
        {
            if (p.invoiceID == invoiceID)
            {
                total += p.amountPaid;
            }
        }
        return total;
    }

    void recordPayment(InvoiceManager& billing){
        PaymentData p{};

        p.paymentID = readIntPrompt("Enter Payment ID: ");

        if (p.paymentID <= 0 || hasPaymentID(p.paymentID))
        {
            cout << "Invalid or duplicate Payment ID.\n";
            return;
        }

        p.invoiceID = readIntPrompt("Enter Invoice ID: ");

        InvoiceData inv{};
        if (!billing.getInvoice(p.invoiceID, inv))
        {
            cout << "Invoice ID does not exist.\n";
            return;
        }

        double alreadyPaid = getTotalPaidForInvoice(p.invoiceID);
        double remainingBalance = inv.totalAmount - alreadyPaid;

        if (remainingBalance <= 0)
        {
            cout << "Invoice is already fully paid.\n";
            return;
        }

        cout << "Remaining Balance: " << remainingBalance << '\n';
        p.amountPaid = readDoublePrompt("Enter Amount to Pay: ");

        if (p.amountPaid <= 0)
        {
            cout << "Payment amount must be greater than zero.\n";
            return;
        }

        if (p.amountPaid > remainingBalance)
        {
            cout << "Error: Payment amount exceeds remaining balance.\n";
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        do
        {
            cout << "Enter Payment Date (YYYY-MM-DD): ";
            getline(cin, p.paymentDate);
        } while (isBlank(p.paymentDate) || !isValidDate(p.paymentDate));

        int methodChoice = 0;
        cout << "Select Payment Method:\n";
        cout << "1. Cash\n";
        cout << "2. UPI\n";
        cout << "3. Bank Transfer\n";
        methodChoice = readIntPrompt("Enter choice: ");

        if (methodChoice == 1)
        {
            p.paymentMethod = "Cash";
        }
        else if (methodChoice == 2)
        {
            p.paymentMethod = "UPI";
        }
        else if (methodChoice == 3)
        {
            p.paymentMethod = "Bank Transfer";
        }
        else
        {
            cout << "Invalid payment method.\n";
            return;
        }

        payments.push_back(p);
        saveToFile();
        saveBinary();

        double newTotalPaid = alreadyPaid + p.amountPaid;
        if (newTotalPaid >= inv.totalAmount)
        {
            billing.updateInvoiceStatus(p.invoiceID, "Paid");
        }
        else
        {
            billing.updateInvoiceStatus(p.invoiceID, "Partially Paid");
        }

        cout << "Payment recorded successfully! Remaining Balance: " << (inv.totalAmount - newTotalPaid) << '\n';
    }

    void getBalance(InvoiceManager& billing){
        int invID = readIntPrompt("Enter Invoice ID: ");

        InvoiceData inv{};
        if (!billing.getInvoice(invID, inv))
        {
            cout << "Invoice ID does not exist.\n";
            return;
        }

        double paid = getTotalPaidForInvoice(invID);
        double balance = inv.totalAmount - paid;

        cout << "\nInvoice ID: " << inv.invoiceID
             << "\nTotal Amount: " << inv.totalAmount
             << "\nAmount Paid: " << paid
             << "\nRemaining Balance: " << balance
             << "\nStatus: " << inv.invoiceStatus
             << '\n';
    }

    void displayPayments() const{
        if (payments.empty())
        {
            cout << "No payments available.\n";
            return;
        }

        for (const PaymentData& p : payments)
        {
            cout << "\nPayment ID: " << p.paymentID
                 << "\nInvoice ID: " << p.invoiceID
                 << "\nAmount Paid: " << p.amountPaid
                 << "\nPayment Date: " << p.paymentDate
                 << "\nPayment Method: " << p.paymentMethod
                 << "\n-------------------------\n";
        }
    }

    void searchPayments() const{
        int searchID = readIntPrompt("Enter Payment ID: ");

        for (const PaymentData& p : payments)
        {
            if (p.paymentID == searchID)
            {
                cout << "\nPayment ID: " << p.paymentID
                     << "\nInvoice ID: " << p.invoiceID
                     << "\nAmount Paid: " << p.amountPaid
                     << "\nPayment Date: " << p.paymentDate
                     << "\nPayment Method: " << p.paymentMethod
                     << '\n';
                return;
            }
        }

        cout << "Payment not found.\n";
    }

    const vector<PaymentData>& getPayments() const
    {
        return payments;
    }
};

class ReportManager {
    public:    
    void stockReport(InventoryManager& inventory, ProductManager& products){
        cout << "----------------- Stock Report ------------------\n";
        if (inventory.inventory.empty())
        {
            cout << "No inventory records available.\n";
            return;
        }

        int totalHarvested = 0;
        int totalAvailable = 0;
        int totalReserved = 0;
        int totalSold = 0;

        for (const Inventory& item : inventory.inventory)
        {
            cout << "Lot ID: " << item.lotID << '\n'
                 << "Product ID: " << item.productID << '\n'
                 << "Harvested: " << item.harvestedQty << '\n'
                 << "Available: " << item.availableQty << '\n'
                 << "Reserved: " << item.reservedQty << '\n'
                 << "Sold: " << item.soldQty << '\n'
                 << "---------------------------------------------------------\n";

            totalHarvested += item.harvestedQty;
            totalAvailable += item.availableQty;
            totalReserved += item.reservedQty;
            totalSold += item.soldQty;
        }

        cout << "Total Harvested: " << totalHarvested << '\n'
             << "Total Available: " << totalAvailable << '\n'
             << "Total Reserved: " << totalReserved << '\n'
             << "Total Sold: " << totalSold << '\n';
    }

    void salesReport(OrderManager& orders, InventoryManager& inventory, ProductManager& products){
        cout << "----------------- Sales Report ------------------\n";
        const vector<orderData>& allOrders = orders.getOrders();
        if (allOrders.empty())
        {
            cout << "No orders available.\n";
            return;
        }

        int completedCount = 0;
        int totalQuantitySold = 0;
        double totalSalesRevenue = 0.0;

        for (const orderData& ord : allOrders)
        {
            if (ord.orderStatus == "Shipped" || ord.orderStatus == "Delivered")
            {
                int prodID = inventory.getProductID(ord.lotID);
                double price = products.getProductPrice(prodID);
                double orderTotal = ord.quantity * price;

                cout << "Order ID: " << ord.orderID << '\n'
                     << "Buyer ID: " << ord.buyerID << '\n'
                     << "Lot ID: " << ord.lotID << '\n'
                     << "Quantity: " << ord.quantity << '\n'
                     << "Status: " << ord.orderStatus << '\n'
                     << "Total: " << orderTotal << '\n'
                     << "---------------------------------------------------------\n";

                completedCount++;
                totalQuantitySold += ord.quantity;
                totalSalesRevenue += orderTotal;
            }
        }

        if (completedCount == 0)
        {
            cout << "No completed sales found.\n";
            return;
        }

        cout << "Total Completed Sales: " << completedCount << '\n'
             << "Total Quantity Sold: " << totalQuantitySold << '\n'
             << "Total Sales Revenue: " << totalSalesRevenue << '\n';
    }

    void buyerOrderReport(OrderManager& orders, Buyer& buyers){
        cout << "----------------- Buyer Order Report ------------------\n";
        const vector<orderData>& allOrders = orders.getOrders();
        if (allOrders.empty())
        {
            cout << "No orders available.\n";
            return;
        }

        int searchBuyerID = readIntPrompt("Enter Buyer ID (or 0 for all buyers): ");

        int matchCount = 0;
        int totalQty = 0;

        for (const orderData& ord : allOrders)
        {
            if (searchBuyerID == 0 || ord.buyerID == searchBuyerID)
            {
                cout << "Order ID: " << ord.orderID << '\n'
                     << "Buyer ID: " << ord.buyerID << '\n'
                     << "Lot ID: " << ord.lotID << '\n'
                     << "Quantity: " << ord.quantity << '\n'
                     << "Status: " << ord.orderStatus << '\n'
                     << "---------------------------------------------------------\n";

                matchCount++;
                totalQty += ord.quantity;
            }
        }

        if (matchCount == 0)
        {
            cout << "No matching orders found.\n";
            return;
        }

        cout << "Total Orders: " << matchCount << '\n'
             << "Total Quantity: " << totalQty << '\n';
    }

    void farmerSupplyReport(ProductManager& products, Farmer& farmers){
        cout << "----------------- Farmer Supply Report ------------------\n";
        const vector<productData>& allProducts = products.getProducts();
        if (allProducts.empty())
        {
            cout << "No products available.\n";
            return;
        }

        int searchFarmerID = readIntPrompt("Enter Farmer ID (or 0 for all farmers): ");

        int matchCount = 0;
        int totalQty = 0;

        for (const productData& prod : allProducts)
        {
            if (searchFarmerID == 0 || prod.farmerID == searchFarmerID)
            {
                cout << "Product ID: " << prod.productID << '\n'
                     << "Farmer ID: " << prod.farmerID << '\n'
                     << "Product Name: " << prod.productname << '\n'
                     << "Grade: " << prod.grade << '\n'
                     << "Price: " << prod.price << '\n'
                     << "Quantity: " << prod.quantity << '\n'
                     << "Harvest Date: " << prod.harvestdate << '\n'
                     << "---------------------------------------------------------\n";

                matchCount++;
                totalQty += prod.quantity;
            }
        }

        if (matchCount == 0)
        {
            cout << "No products found for this farmer.\n";
            return;
        }

        cout << "Total Products: " << matchCount << '\n'
             << "Total Supply Quantity: " << totalQty << '\n';
    }

    void revenueReport(InvoiceManager& billing, PaymentManager& payments){
        cout << "----------------- Revenue Report ------------------\n";
        const vector<InvoiceData>& allInvoices = billing.getInvoices();
        const vector<PaymentData>& allPayments = payments.getPayments();
        if (allInvoices.empty())
        {
            cout << "No invoices available.\n";
            return;
        }

        double totalBilled = 0.0;
        for (const InvoiceData& inv : allInvoices)
        {
            cout << "Invoice ID: " << inv.invoiceID << '\n'
                 << "Order ID: " << inv.orderID << '\n'
                 << "Buyer ID: " << inv.buyerID << '\n'
                 << "Total Amount: " << inv.totalAmount << '\n'
                 << "Status: " << inv.invoiceStatus << '\n'
                 << "---------------------------------------------------------\n";

            totalBilled += inv.totalAmount;
        }

        double totalReceived = 0.0;
        for (const PaymentData& p : allPayments)
        {
            totalReceived += p.amountPaid;
        }

        double outstandingBalance = totalBilled - totalReceived;

        cout << "Total Invoices: " << allInvoices.size() << '\n'
             << "Total Billed Amount: " << totalBilled << '\n'
             << "Total Money Received: " << totalReceived << '\n'
             << "Total Outstanding Balance: " << outstandingBalance << '\n';
    }

    void dateSummaryReport(InvoiceManager& billing){
        cout << "----------------- Date Summary Report ------------------\n";
        const vector<InvoiceData>& allInvoices = billing.getInvoices();
        if (allInvoices.empty())
        {
            cout << "No invoices available.\n";
            return;
        }

        string dateFilter;
        cout << "Enter Invoice Date (YYYY-MM-DD): ";
        cin >> dateFilter;
        if (!isValidDate(dateFilter))
        {
            return;
        }

        int matchCount = 0;
        double totalAmount = 0.0;
        for (const InvoiceData& inv : allInvoices)
        {
            if (inv.invoiceDate == dateFilter)
            {
                cout << "Invoice ID: " << inv.invoiceID << '\n'
                     << "Order ID: " << inv.orderID << '\n'
                     << "Buyer ID: " << inv.buyerID << '\n'
                     << "Total Amount: " << inv.totalAmount << '\n'
                     << "Status: " << inv.invoiceStatus << '\n'
                     << "---------------------------------------------------------\n";
                matchCount++;
                totalAmount += inv.totalAmount;
            }
        }

        if (matchCount == 0)
        {
            cout << "No invoices found for this date.\n";
            return;
        }

        cout << "Total Invoices: " << matchCount << '\n'
             << "Total Billed Amount: " << totalAmount << '\n';
    }

    void gradeSummaryReport(ProductManager& products){
        cout << "----------------- Grade Summary Report ------------------\n";
        const vector<productData>& allProducts = products.getProducts();
        if (allProducts.empty())
        {
            cout << "No products available.\n";
            return;
        }

        char gradeFilter;
        cout << "Enter Grade (A, B, or C): ";
        cin >> gradeFilter;
        if (!isValidGrade(gradeFilter))
        {
            return;
        }

        int matchCount = 0;
        int totalQty = 0;
        for (const productData& prod : allProducts)
        {
            if (prod.grade == gradeFilter)
            {
                cout << "Product ID: " << prod.productID << '\n'
                     << "Product Name: " << prod.productname << '\n'
                     << "Price: " << prod.price << '\n'
                     << "Quantity: " << prod.quantity << '\n'
                     << "Harvest Date: " << prod.harvestdate << '\n'
                     << "---------------------------------------------------------\n";
                matchCount++;
                totalQty += prod.quantity;
            }
        }

        if (matchCount == 0)
        {
            cout << "No products found for this grade.\n";
            return;
        }

        cout << "Total Products: " << matchCount << '\n'
             << "Total Quantity: " << totalQty << '\n';
    }

    void pendingAndUnpaidReport(OrderManager& orders, InvoiceManager& billing){
        cout << "----------------- Pending Orders & Unpaid Invoices ------------------\n";
        int pendingCount = 0;
        for (const orderData& ord : orders.getOrders())
        {
            if (ord.orderStatus == "Pending")
            {
                cout << "Pending Order ID: " << ord.orderID
                     << " | Buyer ID: " << ord.buyerID
                     << " | Lot ID: " << ord.lotID
                     << " | Quantity: " << ord.quantity << '\n';
                pendingCount++;
            }
        }
        if (pendingCount == 0)
        {
            cout << "No pending orders found.\n";
        }

        int unpaidCount = 0;
        for (const InvoiceData& inv : billing.getInvoices())
        {
            if (inv.invoiceStatus != "Paid")
            {
                cout << "Unpaid/Partial Invoice ID: " << inv.invoiceID
                     << " | Order ID: " << inv.orderID
                     << " | Amount: " << inv.totalAmount
                     << " | Date: " << inv.invoiceDate
                     << " | Status: " << inv.invoiceStatus << '\n';
                unpaidCount++;
            }
        }
        if (unpaidCount == 0)
        {
            cout << "No unpaid or partially paid invoices found.\n";
        }
    }

    void filterOrdersByStatus(OrderManager& orders){
        cout << "----------------- Filter Orders by Status ------------------\n";
        const vector<orderData>& allOrders = orders.getOrders();
        if (allOrders.empty())
        {
            cout << "No orders available.\n";
            return;
        }

        cout << "1. Pending\n2. Confirmed\n3. Shipped\n4. Delivered\n5. Cancelled\n";
        int statusChoice = readIntPrompt("Enter status choice: ");
        string targetStatus;
        switch (statusChoice)
        {
            case 1: targetStatus = "Pending"; break;
            case 2: targetStatus = "Confirmed"; break;
            case 3: targetStatus = "Shipped"; break;
            case 4: targetStatus = "Delivered"; break;
            case 5: targetStatus = "Cancelled"; break;
            default:
                cout << "Invalid status choice.\n";
                return;
        }

        int matchCount = 0;
        for (const orderData& ord : allOrders)
        {
            if (ord.orderStatus == targetStatus)
            {
                cout << "Order ID: " << ord.orderID << '\n'
                     << "Buyer ID: " << ord.buyerID << '\n'
                     << "Lot ID: " << ord.lotID << '\n'
                     << "Quantity: " << ord.quantity << '\n'
                     << "Status: " << ord.orderStatus << '\n'
                     << "---------------------------------------------------------\n";
                matchCount++;
            }
        }

        if (matchCount == 0)
        {
            cout << "No matching orders found.\n";
            return;
        }

        cout << "Total Matching Orders: " << matchCount << '\n';
    }

};

void farmerMenu(Farmer& f) {
    int option;

    do {
        cout << "\n========== Farmer Management ==========\n";
        cout << "1. Add a Farmer\n";
        cout << "2. Search a Farmer\n";
        cout << "3. Modify a Farmer\n";
        cout << "4. Display Farmers\n";
        cout << "5. check farmer details\n";
        cout << "6. Main Menu\n";
        cout << "Enter your option: ";

        try {
            option = readMenuOption();

            switch (option) {
                case 1:
                    f.addfarmer();
                    break;
                case 2:
                    f.searchFarmer();
                    break;
                case 3:
                    f.modifyFarmer();
                    break;
                case 4:
                    f.displayFarmer();
                    break;
                case 5:
                    f.checkFarmerDetails();
                    break;
                case 6:
                    return;
                default:
                    cout << "Invalid option!\n";
            }
        } catch (const exception& e) {
            cout << "Error: " << e.what() << '\n';
        }
    } while (true);
}

void buyerMenu(Buyer& b) {
    int option;

    do {
        cout << "\n========== Buyer Management ==========\n";
        cout << "1. Add a Buyer\n";
        cout << "2. Search a Buyer\n";
        cout << "3. Modify a Buyer\n";
        cout << "4. Display Buyers\n";
        cout << "5. check buyer details\n";
        cout << "6. Main Menu\n";
        cout << "Enter your option: ";

        try {
            option = readMenuOption();

            switch (option) {
                case 1:
                    b.addbuyer();
                    break;
                case 2:
                    b.searchbuyer();
                    break;
                case 3:
                    b.modifybuyer();
                    break;
                case 4:
                    b.displayBuyer();
                    break;
                case 5:
                    b.checkBuyerDetails();
                    break;
                case 6:
                    return;
                default:
                    cout << "Invalid option!\n";
            }
        } catch (const exception& e) {
            cout << "Error: " << e.what() << '\n';
        }
    } while (true);
}

void productMenu(ProductManager& p, Farmer& f) {
    int option;

    do {
        cout << "\n========== Product Management ==========\n";
        cout << "1. Add a Product\n";
        cout << "2. Display Products\n";
        cout << "3. Modify a Product\n";
        cout << "4. Sort Products\n";
        cout << "5. Search a Product\n";
        cout << "6. Main Menu\n";
        cout << "Enter your option: ";

        try {
            option = readMenuOption();

            switch (option) {
                case 1:
                    p.addproduct(f);
                    break;
                case 2:
                    p.displayproduct();
                    break;
                case 3:
                    p.modifyproduct();
                    break;
                case 4:
                    p.sortproduct();
                    break;
                case 5:
                    p.searchproduct();
                    break;
                case 6:
                    return;
                default:
                    cout << "Invalid option!\n";
            }
        } catch (const exception& e) {
            cout << "Error: " << e.what() << '\n';
        }
    } while (true);
}

void inventoryMenu(InventoryManager& inventory, ProductManager& products) {
    int option;
    do {
        cout << "\n========== Inventory Management ==========\n";
        cout << "1. Add lot\n";
        cout << "2. Search lot\n";
        cout << "3. Modify lot\n";
        cout << "4. Display inventory\n";
        cout << "5. Check availability\n";
        cout << "6. Reserve quantity\n";
        cout << "7. Release reserved stock\n";
        cout << "8. Sell reserved stock\n";
        cout << "9. Low-stock report\n";
        cout << "10. Main menu\n";
        cout << "Enter your option: ";

        try {
            option = readMenuOption();

            switch (option) {
                case 1:
                    inventory.addLot(products);
                    break;
                case 2:
                    inventory.search();
                    break;
                case 3:
                    inventory.modifyInventory();
                    break;
                case 4:
                    inventory.displayInventory();
                    break;
                case 5:
                    inventory.checkAvailability();
                    break;
                case 6:
                    inventory.reserveQuantity();
                    break;
                case 7:
                    inventory.releaseStock();
                    break;
                case 8:
                    inventory.sellStock();
                    break;
                case 9:
                    inventory.lowStockReport();
                    break;
                case 10:
                    return;
                default:
                    cout << "Invalid option!\n";
            }
        } catch (const exception& e) {
            cout << "Error: " << e.what() << '\n';
        }
    } while (true);
}

void orderMenu(OrderManager& order, InventoryManager& inventory, Buyer& buyers){
    int option;

    do {
        cout << "\n========== Order Management ==========\n";
        cout << "1. Add an Order\n";
        cout << "2. Search an Order\n";
        cout << "3. Display Orders\n";
        cout << "4. Track Order Status\n";
        cout << "5. Main Menu\n";
        cout << "Enter your option: ";

        try {
            option = readMenuOption();

            switch (option) {
                case 1:
                    order.addOrder(inventory, buyers);
                    break;
                case 2:
                    order.searchOrder();
                    break;
                case 3:
                    order.displayOrders();
                    break;
                case 4:
                    order.trackOrderStatus(inventory);
                    break;
                case 5:
                    return;
                default:
                    cout << "Invalid option!\n";
            }
        } catch (const exception& e) {
            cout << "Error: " << e.what() << '\n';
        }
    } while (true);
}

void invoiceMenu(InvoiceManager& billing, OrderManager& orders, InventoryManager& inventory, ProductManager& products) {
    int option;

    do {
        cout << "\n========== Billing Management ==========\n";
        cout << "1. Generate Invoice\n";
        cout << "2. Search Invoice\n";
        cout << "3. Display Invoices\n";
        cout << "4. Calculate Total\n";
        cout << "5. Main Menu\n";
        cout << "Enter your option: ";

        try {
            option = readMenuOption();

            switch (option) {
                case 1:
                    billing.generateInvoice(orders, inventory, products);
                    break;
                case 2:
                    billing.searchInvoice();
                    break;
                case 3:
                    billing.displayInvoice();
                    break;
                case 4:
                    billing.calculateTotal();
                    break;
                case 5:
                    return;
                default:
                    cout << "Invalid option!\n";
            }
        } catch (const exception& e) {
            cout << "Error: " << e.what() << '\n';
        }
    } while (true);
}

void paymentMenu(PaymentManager& payment, InvoiceManager& billing) {
    int option;

    do {
        cout << "\n========== Payment Management ==========\n";
        cout << "1. Record Payment\n";
        cout << "2. Get Balance\n";
        cout << "3. Search Payment\n";
        cout << "4. Display Payments\n";
        cout << "5. Main Menu\n";
        cout << "Enter your option: ";

        try {
            option = readMenuOption();

            switch (option) {
                case 1:
                    payment.recordPayment(billing);
                    break;
                case 2:
                    payment.getBalance(billing);
                    break;
                case 3:
                    payment.searchPayments();
                    break;
                case 4:
                    payment.displayPayments();
                    break;
                case 5:
                    return;
                default:
                    cout << "Invalid option!\n";
            }
        } catch (const exception& e) {
            cout << "Error: " << e.what() << '\n';
        }
    } while (true);
}

void reportMenu(ReportManager& report, InventoryManager& inventory, ProductManager& products, OrderManager& orders, Buyer& buyers, Farmer& farmers, InvoiceManager& billing, PaymentManager& payments) {
    int option;

    do {
        cout << "\n========== Report Management ==========\n";
        cout << "1. Stock Report\n";
        cout << "2. Sales Report\n";
        cout << "3. Buyer Order Report\n";
        cout << "4. Farmer Supply Report\n";
        cout << "5. Revenue Report\n";
        cout << "6. Date Summary Report\n";
        cout << "7. Grade Summary Report\n";
        cout << "8. Pending & Unpaid Exception Report\n";
        cout << "9. Filter Orders by Status\n";
        cout << "10. Main Menu\n";
        cout << "Enter your option: ";

        try {
            option = readMenuOption();

            switch (option) {
                case 1:
                    report.stockReport(inventory, products);
                    break;
                case 2:
                    report.salesReport(orders, inventory, products);
                    break;
                case 3:
                    report.buyerOrderReport(orders, buyers);
                    break;
                case 4:
                    report.farmerSupplyReport(products, farmers);
                    break;
                case 5:
                    report.revenueReport(billing, payments);
                    break;
                case 6:
                    report.dateSummaryReport(billing);
                    break;
                case 7:
                    report.gradeSummaryReport(products);
                    break;
                case 8:
                    report.pendingAndUnpaidReport(orders, billing);
                    break;
                case 9:
                    report.filterOrdersByStatus(orders);
                    break;
                case 10:
                    return;
                default:
                    cout << "Invalid option!\n";
            }
        } catch (const exception& e) {
            cout << "Error: " << e.what() << '\n';
        }
    } while (true);
}
 
int main() {
    Farmer f;
    Buyer b;
    ProductManager p;
    InventoryManager i;
    OrderManager o;
    InvoiceManager im;
    PaymentManager pm;
    ReportManager r;

    if (!f.loadBinary()) {
        f.loadFromFile();
        if (!f.getFarmers().empty()) {
            f.saveBinary();
        }
    }
    if (!b.loadBinary()) {
        b.loadFromFile();
        if (!b.getBuyers().empty()) {
            b.saveBinary();
        }
    }
    if (!p.loadBinary()) {
        p.loadFromFile();
        if (!p.getProducts().empty()) {
            p.saveBinary();
        }
    }
    if (!i.loadBinary()) {
        i.loadInventory();
        if (!i.inventory.empty()) {
            i.saveBinary();
        }
    }
    if (!o.loadBinary()) {
        o.loadFromFile();
        if (!o.getOrders().empty()) {
            o.saveBinary();
        }
    }
    if (!im.loadBinary()) {
        im.loadFromFile();
        if (!im.getInvoices().empty()) {
            im.saveBinary();
        }
    }
    if (!pm.loadBinary()) {
        pm.loadFromFile();
        if (!pm.getPayments().empty()) {
            pm.saveBinary();
        }
    }

    int choice = 0;

    do {
        cout << "\n======= Organic Farm Produce Trading Management System =======\n";
        cout << "1. Farmer Management\n";
        cout << "2. Buyer Management\n";
        cout << "3. Product Management\n";
        cout << "4. Inventory Management\n";
        cout << "5. Order Management\n";
        cout << "6. Billing Management\n";
        cout << "7. Payment Management\n";
        cout << "8. Report Management\n";
        cout << "9. exit\n";
        cout << "Enter your choice: ";

        try {
            choice = readMenuOption();

            switch (choice) {
                case 1:
                    farmerMenu(f);
                    break;
                case 2:
                    buyerMenu(b);
                    break;
                case 3:
                    productMenu(p, f);
                    break;
                case 4:
                    inventoryMenu(i, p);
                    break;
                case 5:
                    orderMenu(o, i, b);
                    break;
                case 6:
                    invoiceMenu(im, o, i, p);
                    break;
                case 7:
                    paymentMenu(pm, im);
                    break;
                case 8:
                    reportMenu(r, i, p, o, b, f, im, pm);
                    break;
                case 9:
                    cout << "Exiting program...\n";
                    return 0;
                default:
                    cout << "Invalid choice!\n";
            }
        } catch (const exception& e) {
            cout << "Error: " << e.what() << '\n';
        }
    } while (true);
}