#include <iostream>
#include <vector>
#include <map>
#include <set>
#include <queue>
#include <algorithm>
#include <string>

using namespace std;

struct StationInfo {
    int unload;
    int load;
};

struct State {
    int station;
    set<int> cargo;
};

string cargoSetToString(const set<int>& cargoSet) {
    if (cargoSet.empty()) return "";
    string result;
    bool first = true;
    for (int c : cargoSet) {
        if (!first) result += ",";
        result += to_string(c);
        first = false;
    }
    return result;
}

int main() {
    int S, T;
    cin >> S >> T;
    
    vector<int> stations;
    map<int, StationInfo> stationInfo;
    
    // Parse station information
    for (int i = 0; i < S; i++) {
        int s, c_unload, c_load;
        cin >> s >> c_unload >> c_load;
        stations.push_back(s);
        stationInfo[s] = {c_unload, c_load};
    }
    
    // Parse tracks (directed edges)
    map<int, vector<int>> graph;
    for (int i = 0; i < T; i++) {
        int s_from, s_to;
        cin >> s_from >> s_to;
        graph[s_from].push_back(s_to);
    }
    
    int s0;
    cin >> s0;
    
    // Track which cargo types can arrive at each station
    map<int, set<int>> possibleCargosOnArrival;
    for (int station : stations) {
        possibleCargosOnArrival[station] = set<int>();
    }
    
    // BFS with state tracking: (station, cargo_set)
    map<int, set<string>> visited;
    queue<State> q;
    
    // Start at s0 with empty cargo
    set<int> initialCargoSet;
    q.push({s0, initialCargoSet});
    visited[s0].insert(cargoSetToString(initialCargoSet));
    
    while (!q.empty()) {
        State current = q.front();
        q.pop();
        
        int station = current.station;
        set<int> cargo = current.cargo;
        
        // Record what cargo types are on the train when arriving at this station
        for (int cargoType : cargo) {
            possibleCargosOnArrival[station].insert(cargoType);
        }
        
        // Process this station: first unload, then load
        set<int> newCargo = cargo;
        StationInfo info = stationInfo[station];
        
        // Unload the cargo type this station consumes
        newCargo.erase(info.unload);
        
        // Load the cargo type this station provides
        newCargo.insert(info.load);
        
        // Explore all outgoing tracks from this station
        if (graph.find(station) != graph.end()) {
            for (int nextStation : graph[station]) {
                string cargoStr = cargoSetToString(newCargo);
                
                // Only visit if we haven't seen this (station, cargo_set) combination before
                if (visited[nextStation].find(cargoStr) == visited[nextStation].end()) {
                    visited[nextStation].insert(cargoStr);
                    q.push({nextStation, newCargo});
                }
            }
        }
    }
    
    // Output results
    sort(stations.begin(), stations.end());
    for (int stationId : stations) {
        cout << stationId << ":";
        vector<int> cargos(possibleCargosOnArrival[stationId].begin(), 
                          possibleCargosOnArrival[stationId].end());
        for (int cargo : cargos) {
            cout << " " << cargo;
        }
        cout << endl;
    }
    
    return 0;
}
