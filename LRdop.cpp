#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <map>
#include <algorithm>
#include <iomanip>

using namespace std;

int main() {
    ifstream fin("input.txt");

    if (!fin.is_open()) {
        cout << "ERROR: input.txt not found\n";
        return 1;
    }

    int n;
    vector<string> names;

    string firstLine;
    getline(fin, firstLine);

    stringstream ss(firstLine);

    ss >> n;

    string temp;
    while (ss >> temp) {
        names.push_back(temp);
    }

    if (names.size() < n) {
        string secondLine;
        getline(fin, secondLine);
        stringstream ss2(secondLine);

        while (ss2 >> temp) {
            names.push_back(temp);
        }
    }

    map<string, double> spent;
    map<string, double> should_pay;

    for (string name : names) {
        spent[name] = 0.0;
        should_pay[name] = 0.0;
    }

    string line;

    while (getline(fin, line)) {
        if (line.find_first_not_of(' ') == string::npos) continue;

        string left, right;
        vector<string> excluded;

        int pos = line.find('/');
        if (pos != string::npos) {
            left = line.substr(0, pos);
            right = line.substr(pos + 1);

            stringstream ss(right);
            string name;
            while (getline(ss, name, ',')) {
                name.erase(remove(name.begin(), name.end(), ' '), name.end());
                excluded.push_back(name);
            }
        }
        else {
            left = line;
        }

        stringstream ss2(left);
        string payer;
        double amount;

        if (!(ss2 >> payer >> amount)) continue;

        spent[payer] += amount;

        vector<string> participants;
        for (string name : names) {
            if (find(excluded.begin(), excluded.end(), name) == excluded.end()) {
                participants.push_back(name);
            }
        }

        if (participants.empty()) continue;

        double share = amount / participants.size();

        for (string p : participants) {
            should_pay[p] += share;
        }
    }

    cout << fixed << setprecision(1);

    for (string name : names) {
        cout << name << " " << spent[name] << " " << should_pay[name] << endl;
    }

    vector<pair<string, double>> debtors;
    vector<pair<string, double>> creditors;

    for (string name : names) {
        double balance = spent[name] - should_pay[name];

        if (balance < -1e-6) debtors.push_back({ name, -balance });
        else if (balance > 1e-6) creditors.push_back({ name, balance });
    }

    int i = 0, j = 0;

    while (i < debtors.size() && j < creditors.size()) {
        double pay = min(debtors[i].second, creditors[j].second);

        cout << debtors[i].first << " " << pay << " " << creditors[j].first << endl;

        debtors[i].second -= pay;
        creditors[j].second -= pay;

        if (abs(debtors[i].second) < 1e-6) i++;
        if (abs(creditors[j].second) < 1e-6) j++;
    }
    return 0;
}