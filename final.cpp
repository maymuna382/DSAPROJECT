#include <iostream>
using namespace std;

const int N = 7;
const int MAX = 10;

string names[N] = {
    "CityCafe", "ChurnStation",
    "Amara", "Alina", "Ramiz", "Hamza", "Maria"
};

class Graph {
private:
    int graph[N][N];

public:
    Graph() {
        int temp[N][N] = {
            {0, 4, 8, 0, 0, 0, 0},
            {4, 0, 3, 6, 0, 0, 0},
            {8, 3, 0, 0, 2, 0, 0},
            {0, 6, 0, 0, 0, 9, 11},
            {0, 0, 2, 0, 0, 0, 10},
            {0, 0, 0, 9, 0, 0, 5},
            {0, 0, 0, 11, 10, 5, 0}
        };

        for(int i = 0; i < N; i++)
            for(int j = 0; j < N; j++)
                graph[i][j] = temp[i][j];
    }

    int findMin(int dist[], bool used[]) {
        int minVal = 99999, idx = -1;
        for(int i = 0; i < N; i++) {
            if(!used[i] && dist[i] < minVal) {
                minVal = dist[i];
                idx = i;
            }
        }
        return idx;
    }

    int shortestPath(int start, int end) {
        int dist[N];
        bool used[N];

        for(int i = 0; i < N; i++) {
            dist[i] = 99999;
            used[i] = false;
        }

        dist[start] = 0;

        for(int i = 0; i < N; i++) {
            int u = findMin(dist, used);
            if(u == -1) break;
            used[u] = true;

            for(int v = 0; v < N; v++) {
                if(!used[v] && graph[u][v] != 0) {
                    int newDist = dist[u] + graph[u][v];
                    if(newDist < dist[v]) {
                        dist[v] = newDist;
                    } } }
        }

        return dist[end];
    }};

class DeliverySystem {
private:
    Graph graph;
    int customer[MAX], restaurant[MAX];
    bool isPremium[MAX];
    int totalOrders;

public:
    DeliverySystem() {
        totalOrders = 0;
    }

    void addOrder() {
        if(totalOrders >= MAX) {
            cout << "Maximum orders reached.\n";
            return;
        }

        int choice;
        while(true) {
            cout << "\nCustomers:\n";
            for(int i = 2; i <= 6; i++)
                cout << "House " << (i-1) << " - " << names[i] << "\n";

            cout << "Enter house number: ";
            cin >> choice;

            if(cin.fail() || choice < 1 || choice > 5) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Invalid input. Try again.\n";
            } else {
                cin.ignore(1000, '\n');
                break;
            }
        }
        int customerNode = choice + 1;

        int restChoice;
        while(true) {
            cout << "\nRestaurants:\n";
            cout << "1. CityCafe\n2. ChurnStation\n";
            cout << "Choose restaurant: ";
            cin >> restChoice;
            if(restChoice == 1 || restChoice == 2) break;
            cout << "Invalid choice.\n";
        }
        int restaurantNode = restChoice - 1;

        cin.ignore();
        string type;
        while(true) {
            cout << "Premium order? (y/n): ";
            getline(cin, type);
            if(type == "y" || type == "n") break;
            cout << "Enter y or n only.\n";
        }

        customer[totalOrders] = customerNode;
        restaurant[totalOrders] = restaurantNode;
        isPremium[totalOrders] = (type == "y");
        totalOrders++;

        cout << "Order saved successfully.\n";
    }

   void processOrders() {
    if(totalOrders == 0) {
        cout << "\nNo orders available.\n";
        return;
    }

    cout << "\nProcessing deliveries...\n";

    for(int r = 0; r <= 1; r++) {
    int currentLocation = r;   
    deliverMultiple(r, true, currentLocation);   
    deliverMultiple(r, false, currentLocation); 
}
    cout << "\nAll orders delivered.\n";
    totalOrders = 0;
    cout << "Order list cleared.\n";
}


void deliverMultiple(int restaurantNode, bool premiumType, int &currentLocation) {
    int orderList[MAX];
    int orderCount = 0;

    for(int i = 0; i < totalOrders; i++) {
        if(restaurant[i] == restaurantNode && isPremium[i] == premiumType)
            orderList[orderCount++] = i;
    }

    if(orderCount == 0) return;

    bool delivered[MAX] = {false};
    int deliveredCount = 0;

    while(deliveredCount < orderCount) {
        int nearest = -1, minDist = 99999;

        for(int i = 0; i < orderCount; i++) {
            if(delivered[i]) continue;

            int d = graph.shortestPath(currentLocation, customer[orderList[i]]);
            if(d < minDist) {
                minDist = d;
                nearest = i;
            }
        }

        if(nearest == -1) break;

        int orderIndex = orderList[nearest];
        deliverOrder(orderIndex, currentLocation);

        delivered[nearest] = true;
        currentLocation = customer[orderIndex];
        deliveredCount++;
    }
}

    void deliverOrder(int index, int startNode) {
        int distance = graph.shortestPath(startNode, customer[index]);
        if(isPremium[index] && distance > 1) distance -= 2;

        int time = distance * 2;

        cout << "\nCustomer: House " << (customer[index]-1)
             << " - " << names[customer[index]];
        cout << "\nRestaurant: " << names[restaurant[index]];
        cout << "\nOrder Type: " << (isPremium[index] ? "Premium" : "Normal");
        cout << "\nDistance: " << distance << " km";
        cout << "\nDelivery Time: " << time << " minutes\n";
    }

    void menu() {
        int option;
        do {
            cout << "\nFOOD DELIVERY ROUTE PLANNER\n";
            cout << "1. Add Order\n";
            cout << "2. Deliver Orders\n";
            cout << "3. Exit\n";
            cout << "Select option: ";
            cin >> option;

            switch(option) {
                case 1: addOrder(); break;
                case 2: processOrders(); break;
                case 3: cout << "Program closed.\n"; break;
                default: cout << "Invalid option.\n";
            }
        } while(option != 3);
    }
};

int main() {
    DeliverySystem system;
    system.menu();
    return 0;
}
