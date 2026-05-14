#include <iostream>
#include <vector>
#include <queue>
#include <map>
#include <climits>

using namespace std;

class Metro {
private:
    map<string, vector<pair<string, int>>> adj;

public:

    void addConnection(string u, string v, int distance) {
        adj[u].push_back({v, distance});
        adj[v].push_back({u, distance});
    }

    void shortestPath(string source, string destination) {

        priority_queue<pair<int, string>,
                       vector<pair<int, string>>,
                       greater<pair<int, string>>> pq;

        map<string, int> dist;
        map<string, string> parent;

        for (auto station : adj) {
            dist[station.first] = INT_MAX;
        }

        dist[source] = 0;
        pq.push({0, source});

        while (!pq.empty()) {

            string current = pq.top().second;
            int currentDist = pq.top().first;
            pq.pop();

            for (auto neighbor : adj[current]) {

                string nextStation = neighbor.first;
                int weight = neighbor.second;

                if (currentDist + weight < dist[nextStation]) {

                    dist[nextStation] = currentDist + weight;

                    parent[nextStation] = current;

                    pq.push({dist[nextStation], nextStation});
                }
            }
        }

        if (dist[destination] == INT_MAX) {
            cout << "No path found!" << endl;
            return;
        }

        vector<string> path;

        string temp = destination;

        while (temp != source) {
            path.push_back(temp);
            temp = parent[temp];
        }

        path.push_back(source);

        cout << "\nShortest Route:\n";

        for (int i = path.size() - 1; i >= 0; i--) {
            cout << path[i];

            if (i != 0)
                cout << " -> ";
        }

        cout << "\n\nTotal Distance: " << dist[destination] << " km" << endl;

        int fare = dist[destination] * 5;

        cout << "Estimated Fare: Rs. " << fare << endl;
    }
};

int main() {

    Metro metro;

    metro.addConnection("A", "B", 4);
    metro.addConnection("A", "C", 2);
    metro.addConnection("B", "D", 5);
    metro.addConnection("C", "D", 8);
    metro.addConnection("C", "E", 10);
    metro.addConnection("D", "E", 2);
    metro.addConnection("D", "F", 6);
    metro.addConnection("E", "F", 3);

    string source, destination;

    cout << "Available Stations:\n";
    cout << "A B C D E F\n";

    cout << "\nEnter Source Station: ";
    cin >> source;

    cout << "Enter Destination Station: ";
    cin >> destination;

    metro.shortestPath(source, destination);

    return 0;
}