#include <vector>
#include <list>
#include <forward_list>
#include <stack>
#include <queue>
#include <set>
#include <map>
#include <unordered_set>
#include <unordered_map>
#include <string>
#include <iostream>

using namespace std;

int main() {
    // Vector
    vector<int> v = {1,2,3};
    v.push_back(4);
    int a = v[0];

    // List
    list<int> l = {1,2,3};
    l.push_front(0);
    l.push_back(4);

    // Forward list
    forward_list<int> fl = {1,2,3};
    fl.push_front(0);

    // Stack
    stack<int> s;
    s.push(1);
    int top = s.top();
    s.pop();

    // Queue
    queue<int> q;
    q.push(1);
    int front = q.front();
    q.pop();

    // Priority queue (max-heap)
    priority_queue<int> pq;
    pq.push(5);
    int max = pq.top();

    // Set
    set<int> st = {3,1,2};
    st.insert(4);
    st.erase(1);

    // Map
    map<string,int> m;
    m["klucz"] = 100;
    if(m.count("klucz")) { /* istnieje */ }

    // Unordered set
    unordered_set<int> us;
    us.insert(5);

    // Unordered map
    unordered_map<string,int> um;
    um["test"] = 42;
}
