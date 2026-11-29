#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <limits>
#include <filesystem>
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

bool isBlank(const string& str){
    if(str.empty()){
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
            do{
                if (!(file >> farmer.ID)) break;
            } while(! validateFarmerReference(farmer.ID)); 

            file.ignore(numeric_limits<streamsize>::max(), '\n');

            if (!getline(file, farmer.name)) break;
            if (!(file >> farmer.age)) break;

            file.ignore(numeric_limits<streamsize>::max(), '\n');

            if (!getline(file, farmer.addressof)) break;
            if (!getline(file, farmer.phone)) break;
            if (!getline(file, farmer.village)) break;

            farmers.push_back(farmer);
        }

        file.close();
        cout << "Loaded " << farmers.size() << " farmer record(s) from farmers.txt\n";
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
            cout << "Age: ";
            cin >> f.age;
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

        cout << "ID: ";
        cin >> f.ID;

        if (f.ID <= 0 || f.age <= 0) {
            cout << "Error: Invalid or empty fields.\n";
            return;
        }

        farmers.push_back(f);
        saveToFile();
        cout << "Farmer added successfully!\n";
    }

    void searchFarmer() {
        int id;
        cout << "Enter farmer ID: ";
        cin >> id;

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
        int searchID;
        cout << "Enter farmer ID to update: ";
        cin >> searchID;

        for (FarmerData& current : farmers) {
            if (current.ID == searchID) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                do {
                    cout << "New name: ";
                    getline(cin, current.name);
                } while (isBlank(current.name));

                do {
                    cout << "New age: ";
                    cin >> current.age;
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
        int checkID;

        cout << "Enter the farmer ID which should be checked: ";
        cin >> checkID;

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

            buyers.push_back(buyer);
        }

        file.close();
        cout << "Loaded " << buyers.size() << " buyer record(s) from buyers.txt\n";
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
            cout << "Age: ";
            cin >> b.age;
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

        cout << "ID: ";
        cin >> b.ID;

        if (b.ID <= 0 || b.age <= 0) {
            cout << "Error: Invalid or empty fields.\n";
            return;
        }

        buyers.push_back(b);
        saveToFile();
        cout << "Buyer added successfully!\n";
    }

    void searchbuyer() {
        int id;
        cout << "Enter buyer ID: ";
        cin >> id;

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
        int searchID;
        cout << "Enter buyer ID to update: ";
        cin >> searchID;

        for (BuyerData& current : buyers) {
            if (current.ID == searchID) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                do {
                    cout << "New name: ";
                    getline(cin, current.name);
                } while (isBlank(current.name));

                do {
                    cout << "New age: ";
                    cin >> current.age;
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
        int checkID;

        cout << "Enter the buyer ID which should be checked: ";
        cin >> checkID;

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

            products.push_back(product);            
        }

        file.close();
        cout << "Loaded " << products.size() << " product record(s) from products.txt\n";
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

        cout << "Product ID: ";
        cin >> p.productID;

        cout << "Farmer ID: ";
        cin >> p.farmerID;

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
            cout << "Price: ";
            cin >> p.price;
        } while(!isValidPrice(p.price));

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        do
        {
            cout << "Harvest Date: ";
            getline(cin, p.harvestdate);
        } while(isBlank(p.harvestdate) || !isValidDate(p.harvestdate));

        do
        {
            cout << "Quantity: ";
            cin >> p.quantity;
        } while(!validateQuantity(p.quantity));

        if(p.productID <= 0)
        {
            cout << "Error: Invalid product details.\n";
            return;
        }

        products.push_back(p);

        saveToFile();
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
        int modifyID;

        cout << "Enter the product ID which should be modified : ";
        cin >> modifyID;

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
                    cout << "Product Price : ";
                    cin >> products[i].price;
                } while(!isValidPrice(products[i].price));

                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                do
                {
                    cout << "Product Harvest Date : ";
                    getline(cin, products[i].harvestdate);
                } while(isBlank(products[i].harvestdate) || !isValidDate(products[i].harvestdate));

                do
                {
                    cout << "Product Quantity : ";
                    cin >> products[i].quantity;
                } while(!validateQuantity(products[i].quantity));

                saveToFile();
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
        cout << "Enter your choice: ";
        cin >> choice;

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
        cout << "Products sorted successfully!\n";
        displayproduct();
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
                inventory.push_back(temp);
            }

            fin.close();



        }
        
        void addLot(ProductManager& products)
        {
            Inventory inv{};
            cout << "Enter the lot ID: ";
            cin >> inv.lotID;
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

            cout << "Enter the product ID: ";
            cin >> inv.productID;
            if (!products.hasProductID(inv.productID)) {
                cout << "Error: Product ID does not exist. Lot rejected.\n";
                return;
            }

            cout << "Enter the harvested quantity: ";
            cin >> inv.harvestedQty;
            if (inv.harvestedQty <= 0) {
                cout << "Invalid harvested quantity!\n";
                return;
            }
            inv.availableQty = inv.harvestedQty;
            inv.reservedQty = 0;
            inv.soldQty = 0;
            inventory.push_back(inv);
            saveInventory();
            cout << "Lot added successfully!\n";
        }

        void search ()

        {
            int searchID ;
            cout<<"Enter the lot ID which should be searched :";
            cin>>searchID ;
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
            int searchID ;
            cout<<"Enter the lot ID which should be modified :";
            cin>>searchID ;
            for( size_t i=0 ; i<inventory.size() ; i++)
            {
                if( inventory[i].lotID == searchID )
                {
                    cout<<" Lot found !"<<endl ;
                    cout<<"Enter new harvested quantity :";
                    cin>>inventory[i].harvestedQty ;
                    if( inventory[i].harvestedQty <= 0 )
                    {
                        cout<<" Invalid harvested quantity !"<<endl ;
                        return ;
                    }
                    inventory[i].availableQty = inventory[i].harvestedQty - inventory[i].reservedQty - inventory[i].soldQty ;
                    saveInventory() ;
                    cout<<" Inventory updated successfully !"<<endl ;
                    return ;
                }
            }
            cout<<" Lot with ID "<<searchID<<" not found !"<<endl ;

        }

        void checkAvailability()
        {
            int searchID;
            int requiredQty;
            cout<<"Enter the lot ID :";
            cin>>searchID ;
            for( size_t i=0 ; i<inventory.size() ; i++)
            {
                if( inventory[i].lotID == searchID )
                {
                    cout<<" Lot found !"<<endl ;
                    cout<<"Enter the requried Quantity :";
                    cin>>requiredQty ;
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
            int searchID;
            int requiredQty;
            cout<<"Enter the lot ID :";
            cin>>searchID ;
            for( size_t i=0 ; i<inventory.size() ; i++)
            {
                if( inventory[i].lotID == searchID )
                {
                    cout<<" Lot found !"<<endl ;
                    cout<<"Enter the requried Quantity :";
                    cin>>requiredQty ;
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
            int searchID;
            int requiredQty;
            cout<<"Enter the lot ID :";
            cin>>searchID ;
            for( size_t i=0 ; i<inventory.size() ; i++ )
            {
                if( inventory[i].lotID == searchID )
                {
                    cout<<" lot Found ! "<<endl ;
                    cout<<" Enter the Quantity to be realeased :";
                    cin>>requiredQty ;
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
            int searchID;
            int requiredQty;
            cout<<"Enter the lot ID :";
            cin>>searchID ;
            for( size_t i=0 ; i<inventory.size() ; i++ )
            {
                if( inventory[i].lotID == searchID )
                {
                    cout<<" lot Found ! "<<endl ;
                    cout<<" Enter the Quantity to be sold :";
                    cin>>requiredQty ;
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
                }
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
                    return true;
                }
            }

            return false;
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

            orders.push_back(order);
        }

        file.close();

        cout << "Loaded " << orders.size()
             << " order record(s).\n";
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

        cout << "Enter Order ID: ";
        cin >> newOrder.orderID;

        if (newOrder.orderID <= 0 ||
            hasOrderID(newOrder.orderID))
        {
            cout << "Invalid or duplicate Order ID.\n";
            return;
        }

        cout << "Enter Buyer ID: ";
        cin >> newOrder.buyerID;

        if (!buyers.hasBuyerID(newOrder.buyerID))
        {
            cout << "Buyer ID does not exist.\n";
            return;
        }

        cout << "Enter Lot ID: ";
        cin >> newOrder.lotID;

        if (!inventory.hasLot(newOrder.lotID))
        {
            cout << "Lot ID does not exist.\n";
            return;
        }

        cout << "Enter Quantity: ";
        cin >> newOrder.quantity;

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
        int searchID;

        cout << "Enter Order ID: ";
        cin >> searchID;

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

        cout << "Enter Order ID: ";
        cin >> orderID;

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
            cout << "Enter choice: ";
            cin >> choice;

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

            cout << "Order status updated to "
                 << order.orderStatus << ".\n";

            return;
        }

        cout << "Order ID not found.\n";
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
        cin >> option;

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
        cin >> option;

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
        cout << "5. Main Menu\n";
        cout << "Enter your option: ";
        cin >> option;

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
                return;
            default:
                cout << "Invalid option!\n";
        }
    } while (true);
}

void inventoryMenu(InventoryManager& inventory, ProductManager& products)
{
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
        cin >> option;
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
    } while (true);
}

int main() {
    Farmer f;
    Buyer b;
    ProductManager p;
    InventoryManager inventory;

    f.loadFromFile();
    b.loadFromFile();
    p.loadFromFile();
    inventory.loadInventory();

    int choice = 0;

    do {
        cout << "\n======= Organic Farm Produce Trading Management System =======\n";
        cout << "1. Farmer Management\n";
        cout << "2. Buyer Management\n";
        cout << "3. Product Management\n";
        cout << "4. Inventory Management\n";
        cout << "5. exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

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
                inventoryMenu(inventory, p);
                break;
            case 5:
                cout << "Exiting program...\n";
                return 0;
            default:
                cout << "Invalid choice!\n";
        }
    } while (true);
}