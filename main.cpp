#include <algorithm>
#include <iostream>
#include <list>
#include <queue>
#include <stack>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

using namespace std;

vector<int> twoSum(const vector<int>& nums, int target) {
    unordered_map<int, int> seen;

    for (int i = 0; i < static_cast<int>(nums.size()); i++) {
        int needed = target - nums[i];

        if (seen.count(needed)) {
            return {seen[needed], i};
        }

        seen[nums[i]] = i;
    }

    return {};
}

int binarySearch(const vector<int>& nums, int target) {
    int left = 0;
    int right = static_cast<int>(nums.size()) - 1;

    while (left <= right) {
        int middle = left + (right - left) / 2;

        if (nums[middle] == target) {
            return middle;
        }

        if (nums[middle] < target) {
            left = middle + 1;
        } else {
            right = middle - 1;
        }
    }

    return -1;
}

bool isBalancedParentheses(const string& text) {
    unordered_map<char, char> pairs = {
        {')', '('},
        {']', '['},
        {'}', '{'}
    };
    unordered_set<char> openings = {'(', '[', '{'};
    stack<char> st;

    for (char ch : text) {
        if (openings.count(ch)) {
            st.push(ch);
        } else if (pairs.count(ch)) {
            if (st.empty() || st.top() != pairs[ch]) {
                return false;
            }
            st.pop();
        }
    }

    return st.empty();
}

vector<string> bfsShortestPath(
    const unordered_map<string, vector<string>>& graph,
    const string& start,
    const string& end
) {
    if (start == end) {
        return {start};
    }

    queue<vector<string>> paths;
    unordered_set<string> visited;

    paths.push({start});
    visited.insert(start);

    while (!paths.empty()) {
        vector<string> path = paths.front();
        paths.pop();

        string node = path.back();
        auto iterator = graph.find(node);

        if (iterator == graph.end()) {
            continue;
        }

        for (const string& neighbor : iterator->second) {
            if (visited.count(neighbor)) {
                continue;
            }

            vector<string> nextPath = path;
            nextPath.push_back(neighbor);

            if (neighbor == end) {
                return nextPath;
            }

            visited.insert(neighbor);
            paths.push(nextPath);
        }
    }

    return {};
}

class LRUCache {
private:
    int capacity;
    list<pair<int, int>> items;
    unordered_map<int, list<pair<int, int>>::iterator> lookup;

public:
    explicit LRUCache(int cacheCapacity) {
        if (cacheCapacity < 1) {
            throw invalid_argument("Capacity must be positive.");
        }

        capacity = cacheCapacity;
    }

    int get(int key) {
        if (!lookup.count(key)) {
            return -1;
        }

        auto item = lookup[key];
        int value = item->second;
        items.erase(item);
        items.push_front({key, value});
        lookup[key] = items.begin();
        return value;
    }

    void put(int key, int value) {
        if (lookup.count(key)) {
            items.erase(lookup[key]);
        }

        items.push_front({key, value});
        lookup[key] = items.begin();

        if (static_cast<int>(items.size()) > capacity) {
            int lastKey = items.back().first;
            items.pop_back();
            lookup.erase(lastKey);
        }
    }

    void print() const {
        for (const auto& item : items) {
            cout << "(" << item.first << ": " << item.second << ") ";
        }
        cout << endl;
    }
};

void printVector(const vector<int>& values) {
    cout << "[";
    for (int i = 0; i < static_cast<int>(values.size()); i++) {
        cout << values[i];
        if (i + 1 < static_cast<int>(values.size())) {
            cout << ", ";
        }
    }
    cout << "]";
}

void printPath(const vector<string>& path) {
    if (path.empty()) {
        cout << "No path";
        return;
    }

    for (int i = 0; i < static_cast<int>(path.size()); i++) {
        cout << path[i];
        if (i + 1 < static_cast<int>(path.size())) {
            cout << " -> ";
        }
    }
}

int main() {
    cout << "DSA Coding Skills Project in C++" << endl;
    cout << "--------------------------------" << endl;

    vector<int> nums = {2, 7, 11, 15};
    cout << "Two Sum result: ";
    printVector(twoSum(nums, 9));
    cout << endl;

    vector<int> sortedNums = {1, 3, 5, 7, 9};
    cout << "Binary Search result: " << binarySearch(sortedNums, 7) << endl;

    cout << "Balanced Parentheses result: "
         << (isBalancedParentheses("{[()]}") ? "true" : "false") << endl;

    unordered_map<string, vector<string>> graph = {
        {"A", {"B", "C"}},
        {"B", {"D"}},
        {"C", {"E"}},
        {"D", {"F"}},
        {"E", {"F"}},
        {"F", {}}
    };

    cout << "BFS Shortest Path result: ";
    printPath(bfsShortestPath(graph, "A", "F"));
    cout << endl;

    LRUCache cache(2);
    cache.put(1, 100);
    cache.put(2, 200);
    cache.get(1);
    cache.put(3, 300);
    cout << "LRU Cache result: ";
    cache.print();

    return 0;
}
