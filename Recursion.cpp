// Assignment 1 | C++17 | Kuttubayev Yerassyl
#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <string>
using namespace std;
using Int = long long;
Int calls = 0, fastCalls = 0, choices = 0, moves = 0, disk3 = 0, printed = 0;

Int digitSum(Int n, Int b) {
    ++calls;
    if (n < b) return n;
    return n % b + digitSum(n / b, b);
}

// Read the array in order. Each leaf consumes exactly one element.
Int maximum(Int size) {
    ++calls;
    if (size == 1) {
        Int value;
        if (!(cin >> value)) throw runtime_error("Missing or invalid array element.");
        return value;
    }
    Int left = maximum(size / 2);
    Int right = maximum(size - size / 2);
    return max(left, right);
}

Int slowPower(Int a, Int n, Int m) {
    ++calls;
    if (n == 0) return 1 % m;
    return a * slowPower(a, n - 1, m) % m;
}

Int fastPower(Int a, Int n, Int m) {
    ++fastCalls;
    if (n == 0) return 1 % m;
    Int half = fastPower(a, n / 2, m);
    Int square = half * half % m;
    return n % 2 == 0 ? square : square * a % m;
}

Int G(Int p, Int q, Int n) {
    ++calls;
    if (n == 0) return p;
    if (n == 1) return q;
    Int left = G(p, q, n - 1);
    Int right = G(p, q, n - 2);
    Int sum;
    if (__builtin_add_overflow(left, right, &sum))
        throw runtime_error("G exceeds signed 64-bit range.");
    return sum;
}

// Task 5 is traced by hand. The function is included for reference.
void mystery(Int n) {
    ++calls;
    if (n <= 0) return;
    cout << n << ' ';
    mystery(n - 2);
    cout << n << ' ';
}

void hanoi(Int n, char from, char via, char to) {
    ++calls;
    if (n == 0) return;
    hanoi(n - 1, from, to, via);
    cout << "disk " << n << ": " << from << " -> " << to << '\n';
    ++moves;
    if (n == 3) ++disk3;
    hanoi(n - 1, via, from, to);
}

void permute(string prefix, string remaining);
// Try every possible next character recursively, skipping duplicates.
void choose(const string& prefix, const string& remaining, size_t i) {
    ++choices;
    if (i == remaining.size()) return;
    char c = remaining[i];
    if (remaining.find(c) == i) {
        string rest = remaining.substr(0, i) + remaining.substr(i + 1);
        permute(prefix + c, rest);
    }
    choose(prefix, remaining, i + 1);
}

void permute(string prefix, string remaining) {
    ++calls;
    if (remaining.empty()) {
        cout << (prefix.empty() ? "\"\"" : prefix) << ' ';
        ++printed;
        return;
    }
    choose(prefix, remaining, 0);
}

int main() try {
    cout << "Task (1-7): ";
    int task;
    if (!(cin >> task)) throw runtime_error("Expected a task number.");
    Int n, b, a, m, p, q;
    switch (task) {
    case 1:
        cout << "n base: ";
        if (!(cin >> n >> b) || n < 0 || b < 2)
            throw runtime_error("Use n >= 0 and base >= 2.");
        cout << "Digit sum = " << digitSum(n, b) << '\n';
        break;
    case 2:
        cout << "Size, then elements: ";
        if (!(cin >> n) || n < 1) throw runtime_error("Use a nonempty array.");
        {
            Int result = maximum(n);
            cout << "Maximum = " << result << '\n';
        }
        break;
    case 3:
        cout << "a n m: ";
        if (!(cin >> a >> n >> m) || n < 0 || m < 1 || m > 2147483647)
            throw runtime_error("Use n >= 0 and 1 <= m <= 2147483647.");
        a = (a % m + m) % m; // Products of two residues fit in Int.
        if (n <= 10000) {
            Int result = slowPower(a, n, m);
            cout << "Linear = " << result << " | calls = " << calls << '\n';
        } else cout << "Linear skipped to protect the stack.\n";
        cout << "Fast = " << fastPower(a, n, m) << " | calls = " << fastCalls << '\n';
        return 0;
    case 4:
        cout << "p q n: ";
        if (!(cin >> p >> q >> n) || n < 0 || n > 40)
            throw runtime_error("Use integer seeds and 0 <= n <= 40 (time limit).");
        {
            Int result = G(p, q, n);
            cout << "G(" << n << ") = " << result << '\n';
        }
        break;
    case 5:
        cout << "Manual trace only: use x = 24, base 10 and mystery(7).\n";
        return 0;
    case 6:
        cout << "Disk count: ";
        if (!(cin >> n) || n < 0 || n > 20)
            throw runtime_error("Use 0 <= n <= 20 (output limit).");
        hanoi(n, 'A', 'B', 'C');
        cout << "Moves = " << moves << " | disk 3 moves = " << disk3 << '\n';
        break;
    case 7: {
        cout << "String on next line: " << endl;
        string line, s;
        getline(cin, line);
        if (!getline(cin, s) || s.size() > 10 || any_of(s.begin(), s.end(), [](unsigned char c) { return c > 127; }))
            throw runtime_error("Use up to 10 ASCII characters.");
        permute("", s);
        cout << "\nStrings = " << printed << " | permute = " << calls
             << " | choose = " << choices << " | total = " << calls + choices << '\n';
        return 0;
    }
    default: throw runtime_error("Choose task 1 through 7.");
    }
    cout << "Calls = " << calls << '\n';
} catch (const exception& e) {
    cerr << "Error: " << e.what() << '\n';
    return 1;
}
