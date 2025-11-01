// -- LRU cache : Least Recently Used cache
// ???

#include <iostream>
#include <unordered_map>
#include <list>

using std::cout;
using std::endl;
using std::unordered_map;
using std::list;
using std::pair;

/*
struct Node {
    int key, value;
    Node *prev, *next;
    Node(int k, int v) : key(k), value(v), prev(nullptr), next(nullptr) {}
};

class LRUCache {
private:
    int capacity;
    unordered_map<int, Node*> cache;
    Node *head, *tail;

    void remove(Node* node){
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }
    
    void insertToHead(Node* node) {
        node->next = head->next;
        node->prev = head;
        head->next->prev = node;
        head->next = node;
    }

public:
    LRUCache(int cap) {
        capacity = cap;
        head = new Node(0, 0);
        tail = new Node(0, 0);
        head->next = tail;
        tail->prev = head;
    }

    int get(int key) {
        if (cache.find(key) == cache.end()) return -1;
        Node* node = cache[key];
        remove(node);
        insertToHead(node);
        return node->value;
    }

    void put(int key, int value) {
        if (cache.find(key) != cache.end()) {
            Node* node = cache[key];
            node->value = value;
            remove(node);
            insertToHead(node);
        } 
        else {
            if (cache.size() == capacity) {
                Node* lru = tail->prev;
                remove(lru);
                cache.erase(lru->key);
                delete lru;
            }
            Node* newNode = new Node(key, value);
            cache[key] = newNode;
            insertToHead(newNode);
        }
    }

};
*/

class LRUCache {
private:
    int capacity;
    list<pair<int, int>> cache;  // {key, value}
    unordered_map<int, list<pair<int, int>>::iterator> map;
    
public:
    LRUCache(int capacity) {
        this->capacity = capacity;
    }
    
    int get(int key) {
        if (map.find(key) == map.end()) {
            return -1;  // 없음
        }
        
        // 사용했으므로 맨 앞으로 이동
        auto it = map[key];
        int value = it->second;
        cache.erase(it);
        cache.push_front({key, value});
        map[key] = cache.begin();
        
        return value;
    }
    
    void put(int key, int value) {
        // 이미 존재하면 제거
        if (map.find(key) != map.end()) {
            cache.erase(map[key]);
        }
        
        // 맨 앞에 추가 (최신)
        cache.push_front({key, value});
        map[key] = cache.begin();
        
        // 용량 초과 시 맨 뒤 제거 (가장 오래됨)
        if (cache.size() > capacity) {
            auto last = cache.back();
            map.erase(last.first);
            cache.pop_back();
        }
    }
};


// ---- //
int main() 
{
    LRUCache lRUCache(2);
    lRUCache.put(1, 1);
    lRUCache.put(2, 2);
    cout << lRUCache.get(1) << endl; // 1
    lRUCache.put(3, 3);
    cout << lRUCache.get(2) << endl; // -1
    lRUCache.put(4, 4);
    cout << lRUCache.get(1) << endl; // -1
    cout << lRUCache.get(3) << endl; // 3
    cout << lRUCache.get(4) << endl; // 4
    return 0;
}