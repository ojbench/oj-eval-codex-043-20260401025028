#include <bits/stdc++.h>
using namespace std;

namespace LIST {

struct NODE {
    int val;
    NODE* prev;
    NODE* next;
};

NODE *head = nullptr, *tail = nullptr;
int len = 0;

void Pre() {
    head = nullptr;
    tail = nullptr;
    len = 0;
}

// Move to node at index i (0-based). Assumes 0 <= i < len.
static NODE* move(int i) {
    if (i < 0 || i >= len) return nullptr;
    // choose direction for efficiency
    NODE* cur;
    if (i <= len/2) {
        cur = head;
        while (i--) cur = cur->next;
    } else {
        cur = tail;
        int steps = len - 1 - i;
        while (steps--) cur = cur->prev;
    }
    return cur;
}

void insert(int i, int x) {
    // insert value x so that it becomes at position i
    // valid i: 0..len
    NODE* node = new NODE{ x, nullptr, nullptr };
    if (len == 0) {
        // empty list; i must be 0
        head = tail = node;
        len = 1;
        return;
    }
    if (i <= 0) {
        // insert at head
        node->next = head;
        head->prev = node;
        head = node;
    } else if (i >= len) {
        // insert at tail (after current tail)
        node->prev = tail;
        tail->next = node;
        tail = node;
    } else {
        // insert before node at index i
        NODE* pos = move(i);
        node->next = pos;
        node->prev = pos->prev;
        if (pos->prev) pos->prev->next = node;
        pos->prev = node;
        if (i == 0) head = node; // defensive; already handled by i<=0
    }
    ++len;
}

void remove(int i) {
    if (len == 0) return; // invalid per problem, but guard
    if (i < 0 || i >= len) return;
    NODE* target = move(i);
    NODE* p = target->prev;
    NODE* n = target->next;
    if (p) p->next = n; else head = n;
    if (n) n->prev = p; else tail = p;
    delete target;
    --len;
    if (len == 0) head = tail = nullptr;
}

int Get_length() { return len; }

int Query(int i) {
    if (i < 0 || i >= len) return -1;
    NODE* n = move(i);
    return n ? n->val : -1;
}

void Print() {
    if (len == 0) {
        cout << -1 << '\n';
        return;
    }
    NODE* cur = head;
    bool first = true;
    while (cur) {
        if (!first) cout << ' ';
        first = false;
        cout << cur->val;
        cur = cur->next;
    }
    cout << '\n';
}

void Clear() {
    NODE* cur = head;
    while (cur) {
        NODE* nxt = cur->next;
        delete cur;
        cur = nxt;
    }
    head = tail = nullptr;
    len = 0;
}

} // namespace LIST

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;
    int op, x, p, ans;
    LIST::Pre();
    for (int _ = 0; _ < n; ++_) {
        cin >> op;
        switch (op) {
            case 0:
                ans = LIST::Get_length();
                cout << ans << '\n';
                break;
            case 1:
                cin >> p >> x;
                LIST::insert(p, x);
                break;
            case 2:
                cin >> p;
                ans = LIST::Query(p);
                cout << ans << '\n';
                break;
            case 3:
                cin >> p;
                LIST::remove(p);
                break;
            case 4:
                LIST::Print();
                break;
        }
    }
    LIST::Clear();
    return 0;
}

