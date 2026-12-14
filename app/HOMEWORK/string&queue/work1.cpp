#include <iostream>
#include <queue>
#include <string>
using namespace std;

int main() {
    string vehicle;
    queue<string> bus;
    queue<string> truck;

    cin >> vehicle;

    int id = 1;
    for (char c : vehicle) {
        if (c == 'B') {
            bus.push("Bus" + to_string(id++));
        }
        else if (c == 'T') {
            truck.push("Truck" + to_string(id++));
        }
    }

    int ferry_count = 0;
    while (!bus.empty() || !truck.empty()) {
        int loaded = 0;
        ferry_count++;
        queue<string> curr;
        while (loaded < 10 && (!bus.empty() || !truck.empty())) {
            for (int i = 0; i < 4; i++) {
                if (!bus.empty() && loaded < 10) {
                    curr.push(bus.front());
                    bus.pop();
                    loaded++;
                }
                else if (!truck.empty() && loaded < 10) {
                    curr.push(truck.front());
                    truck.pop();
                    loaded++;
                }
                else
                    break;
            }

            if (!truck.empty() && loaded < 10) {
                curr.push(truck.front());
                truck.pop();
                loaded++;
            }
            else if (!bus.empty() && loaded < 10) {
                curr.push(bus.front());
                bus.pop();
                loaded++;
            }
            else
                break;
        }

        cout << "Ferry " << ferry_count << ": ";
        while (!curr.empty()) {
            cout << curr.front() << " ";
            curr.pop();
        }
        cout << endl;
    }
}