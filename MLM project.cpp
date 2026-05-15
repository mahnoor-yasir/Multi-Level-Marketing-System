#include <iostream>
#include <string>
using namespace std;

// Product Class
class Product {
public:
    string productName;
    int price;
    int productNo;
    string category;

    Product() : productNo(0), price(0), productName(""), category("") {}

    void setProduct(int productNo, string productName, int price, string category) {
         system("color 20");

        this->productNo = productNo;
        this->productName = productName;
        this->price = price;
        this->category = category;
    }
};

// Transaction Class for Linked List
class Transaction {
public:
    string customerName;
    double amount;
    Transaction* next;

    Transaction(string name, double amt) : customerName(name), amount(amt), next(nullptr) {}
};

// Participant Transaction History Class
class ParticipantTransactionHistory {
public:
    Transaction* head;

    ParticipantTransactionHistory() : head(nullptr) {}

    void addTransaction(string customerName, double amount) {

         system("color 27");

        Transaction* newTransaction = new Transaction(customerName, amount);
        newTransaction->next = head;
        head = newTransaction;
    }

    void displayTransactions() {

         system("color 13");

        Transaction* current = head;
        cout << "Transaction History:\n";
        while (current) {
            cout << "Customer: " << current->customerName << ", Amount: Rs." << current->amount << "\n";
            current = current->next;
        }
    }

    ~ParticipantTransactionHistory() {
        while (head) {
            Transaction* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

// Tree Node for BST
struct TreeNode {
    string name;
    double sales;
    TreeNode* left;
    TreeNode* right;

    TreeNode(string name, double sales) : name(name), sales(sales), left(nullptr), right(nullptr) {}
};

// Tree for Hierarchical Participant Relationships
class Participant {
public:
    string name;
    double sales;
    double commission;
    Participant* recruits[10]; // Fixed size for simplicity
    int recruitCount;
    ParticipantTransactionHistory transactionHistory;
    int pendingActions[10]; // Fixed size for simplicity
    int actionCount;

    Participant(string name) : name(name), sales(0), commission(0), recruitCount(0), actionCount(0) {

         system("color EC");

        for (int i = 0; i < 10; ++i) {
            recruits[i] = nullptr;
            pendingActions[i] = 0;
        }
    }

    void addRecruit(Participant* recruit) {
        if (recruitCount < 10) {
            recruits[recruitCount++] = recruit;
        } else {
            cout << "Max recruits reached for " << name << ".\n";
        }
    }

    void addSale(int productNo, int quantity, int price, double taxRate) {

         system("color FB");

        double totalCost = quantity * price * (1 + taxRate);
        sales += totalCost;
        commission += totalCost * 0.1; // 10% commission

        // Record transaction
        transactionHistory.addTransaction(name, totalCost);
        if (actionCount < 10) {
            pendingActions[actionCount++] = productNo; // Store for undo
        }

        cout << "Bill for " << name << ": Rs." << totalCost << " (including tax)\n";
    }

    void undoLastSale(double taxRate) {
        if (actionCount == 0) {

                 system("color AF");

            cout << "No actions to undo.\n";
            return;
        }
        int productNo = pendingActions[--actionCount];

        // Revert the sale
        double totalCost = 100 * productNo * (1 + taxRate); // Assuming price is productNo * 100 for simplicity
        sales -= totalCost;
        commission -= totalCost * 0.1; // 10% commission

         system("color C0");


        cout << "Undid last sale of product " << productNo << ".\n";
    }

    double getTotalCommission() {
        double total = commission;
        for (int i = 0; i < recruitCount; ++i) {
            total += recruits[i]->getTotalCommission();
        }
        return total;
    }

    void display(int level = 0) {

         system("color 3F");

        cout << string(level * 4, ' ') << name << " (Sales: Rs." << sales << ", Commission: Rs." << commission << ", Total Commission Under: Rs." << getTotalCommission() << ")\n";
        transactionHistory.displayTransactions();
        for (int i = 0; i < recruitCount; ++i) {
            recruits[i]->display(level + 1);
        }
    }
};

// Graph Class for Commission Relationships
class MLMGraph {
private:
    string participants[10]; // Fixed size for simplicity
    string recruits[10][10]; // Fixed size for simplicity
    double commissions[10][10]; // Commission percentages
    int participantCount;

public:
    MLMGraph() : participantCount(0) {}

    void addEdge(string participant, string recruit, double commission) {

         system("color CF");

        int index = -1;
        for (int i = 0; i < participantCount; ++i) {
            if (participants[i] == participant) {
                index = i;
                break;
            }
        }
        if (index == -1) {
            participants[participantCount++] = participant;
            index = participantCount - 1;
        }
        int recruitIndex = 0;
        while (recruits[index][recruitIndex] != "") {
            recruitIndex++;
        }
        recruits[index][recruitIndex] = recruit;
        commissions[index][recruitIndex] = commission;
    }

    void displayGraph() {

         system("color F2");

        cout << "Commission Relationships:\n";
        for (int i = 0; i < participantCount; ++i) {
            cout << participants[i] << " recruits:\n";
            for (int j = 0; recruits[i][j] != ""; ++j) {
                cout << "  " << recruits[i][j] << " with commission: " << commissions[i][j] * 100 << "%\n";
            }
        }
    }
};

// Shopping Mall Class
class ShoppingMall {
private:
    Product products[38]; // Fixed size for simplicity
    double taxRate = 0.18;

public:
    void addProduct(int productNo, string productName, int price, string category) {

         system("color 54");

        products[productNo - 1].setProduct(productNo, productName, price, category);
    }

    void initializeProducts() {
         system("color 40");
        addProduct(1, "Shirt", 500, "Clothing");
        addProduct(2, "Jeans", 1200, "Clothing");
        addProduct(3, "Scarf", 550, "Accessories");
        addProduct(4, "Abaya", 2500, "Clothing");
        addProduct(5, "Shoes", 1500, "Footwear");
        addProduct(6, "Purse", 1200, "Accessories");
        addProduct(7, "Jacket", 2500, "Clothing");
        addProduct(8, "Sweater", 2000, "Clothing");
        addProduct(9, "Socks", 150, "Footwear");
        addProduct(10, "Boots", 3500, "Footwear");
        addProduct(11, "Ring", 300, "Jewelry");
        addProduct(12, "Bangles", 800, "Jewelry");
        addProduct(13, "Kurta", 1500, "Clothing");
        addProduct(14, "Necklace", 900, "Jewelry");
        addProduct(15, "Earrings", 800, "Jewelry");
        addProduct(16, "Lipstick", 500, "Cosmetics");
        addProduct(17, "Makeup Kit", 2000, "Cosmetics");
        addProduct(18, "Coat", 5000, "Clothing");
        addProduct(19, "Cap", 500, "Accessories");
        addProduct(20, "Shawls", 1200, "Clothing");
        addProduct(21, "Sunglasses", 1000, "Accessories");
        addProduct(22, "Wallet", 800, "Accessories");
        addProduct(23, "Bag", 1500, "Accessories");
        addProduct(24, "Scarf (Winter)", 1000, "Accessories");
        addProduct(25, "Belt", 500, "Accessories");
        addProduct(26, "Hat", 800, "Accessories");
        addProduct(27, "T-shirt", 850, "Clothing");
        addProduct(28, "Long Shirt", 2000, "Clothing");
        addProduct(29, "Handbag", 2500, "Accessories");
        addProduct(30, "Neck Scarf", 600, "Accessories");
        addProduct(31, "Boots (Winter)", 4000, "Footwear");
        addProduct(32, "Ankle Boots", 2500, "Footwear");
        addProduct(33, "Long Coat", 6000, "Clothing");
        addProduct(34, "Tights", 700, "Clothing");
        addProduct(35, "Cardigan", 2000, "Clothing");
        addProduct(36, "Sports Shoes", 3000, "Footwear");
        addProduct(37, "Choker Necklace", 1500, "Jewelry");
        addProduct(38, "Bracelet", 950, "Jewelry");
    }

    void displayProducts() {
        cout << "Available Products:\n";
        for (int i = 0; i < 38; ++i) {
            if (products[i].productNo != 0) {
                cout << products[i].productNo << ". " << products[i].productName << ": Rs." << products[i].price << " (" << products[i].category << ")\n";
            }
        }
    }

    Product getProduct(int index) {
         system("color 67");

        return products[index - 1];
    }



    double getTaxRate() { return taxRate; }
};

// Function to find highest earner
Participant* findTopEarner(Participant* participants[], int count) {
    Participant* topEarner = nullptr;
    double maxEarnings = 0;
    for (int i = 0; i < count; ++i) {
        if (participants[i]->commission > maxEarnings) {
            maxEarnings = participants[i]->commission;
            topEarner = participants[i];
        }
    }
    return topEarner;
}

// Function to insert into BST
TreeNode* insertBST(TreeNode* root, string name, double sales) {
    if (root == nullptr) {
        return new TreeNode(name, sales);
    }
    if (name < root->name) {
        root->left = insertBST(root->left, name, sales);
    } else {
        root->right = insertBST(root->right, name, sales);
    }
    return root;
}

// Function to display BST in order
void displayBST(TreeNode* root) {
    if (root != nullptr) {
        displayBST(root->left);
        cout << root->name << " (Sales: Rs." << root->sales << ")\n";
        displayBST(root->right);
    }
}

int main() {
    ShoppingMall mall;
    mall.initializeProducts();

    system("color 1F");

    cout << ".......Welcome to the Ever Green Escape Mall!.......\n";
    cout<<endl;

    int participantCount;
    cout << "Enter number of participants: ";
    cin >> participantCount;

    Participant* participants[10]; // Fixed size for simplicity
    MLMGraph commissionGraph; // Graph for commission relationships

    for (int i = 0; i < participantCount; ++i) {
        string name;
        cout << "Enter participant name: ";
        cin >> name;
        participants[i] = new Participant(name);
    }

    for (size_t i = 1; i < participantCount; ++i) {
        string referrer;
        cout << "Who referred " << participants[i]->name << "? ";
        cin >> referrer;
        if (referrer != "") {
            participants[i - 1]->addRecruit(participants[i]);
            commissionGraph.addEdge(participants[i - 1]->name, participants[i]->name, 0.1); // Assuming 10% commission for simplicity
        }
    }

    system("color D0");

    int choice;
    do {
        cout << "\nMenu:\n";
        cout << "1. Display Products\n";
        cout << "2. Add Sale\n";
        cout << "3. Undo Last Sale\n";
        cout << "4. Display Participant Hierarchy\n";
        cout << "5. Display Commission Relationships\n";
        cout << "6. Find Top Earner\n";
        cout << "7. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                mall.displayProducts();
                break;
            case 2: {
                string participantName;
                int productNo, quantity;
                cout << "Enter participant name: ";
                cin >> participantName;
                cout << "Enter product number: ";
                cin >> productNo;
                cout << "Enter quantity: ";
                cin >> quantity;

                for (int i = 0; i < participantCount; ++i) {
                    if (participants[i]->name == participantName) {
                        Product product = mall.getProduct(productNo);
                        participants[i]->addSale(product.productNo, quantity, product.price, mall.getTaxRate());
                        break;
                    }
                }
                break;
            }
            case 3: {
                string participantName;
                cout << "Enter participant name: ";
                cin >> participantName;

                for (int i = 0; i < participantCount; ++i) {
                    if (participants[i]->name == participantName) {
                        participants[i]->undoLastSale(mall.getTaxRate());
                        break;
                    }
                }
                break;
            }
            case 4:
                for (int i = 0; i < participantCount; ++i) {
                    participants[i]->display();
                }
                break;
            case 5:
                commissionGraph.displayGraph();
                break;
            case 6: {
                Participant* topEarner = findTopEarner(participants, participantCount);
                if (topEarner) {
                    cout << "Top Earner: " << topEarner->name << " with commission: Rs." << topEarner->commission << "\n";
                } else {
                    cout << "No participants found.\n";
                }
                break;
            }
            case 7:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 7);


    system("color 5F");

    for (int i = 0; i < participantCount; ++i) {
        delete participants[i];
    }

    return 0;
}
