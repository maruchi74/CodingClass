// -- Time-based Key-Value Store --

#include <iostream>
#include <unordered_map>
#include <vector>
#include <string>

using std::cout;
using std::endl;
using std::unordered_map;
using std::vector;
using std::string;
using std::pair;

class TimeMap
{
private:
    unordered_map<string, vector<pair<int, string>>> store;

public:
    TimeMap() {}

    void set(string key, string value, int timestamp)
    {
        store[key].push_back({timestamp, value});
    }

    string get(string key, int timestamp)
    {
        if (!store.count(key)) return "";
        // if (store.find(key) == store.end()) return "";

        const auto& vec = store[key]; // const, auto, &
        int left = 0, right = vec.size() - 1;
        string res = "";

        while (left <= right)
        {
            int mid = left + (right - left) / 2;
            if (vec[mid].first <= timestamp)
            {
                res = vec[mid].second;
                left = mid + 1;
            }
            else 
                right = mid - 1;
        }

        return res;
    }
};


int main() 
{
    TimeMap timeMap;

    timeMap.set("foo", "bar", 1);
    cout << timeMap.get("foo", 1) << endl; // bar
    cout << timeMap.get("foo", 3) << endl; // bar
    
    timeMap.set("foo", "bar2", 4);
    cout << timeMap.get("foo", 4) << endl; // bar2
    cout << timeMap.get("foo", 5) << endl; // bar2
    cout << timeMap.get("foo", 3) << endl; // bar
}