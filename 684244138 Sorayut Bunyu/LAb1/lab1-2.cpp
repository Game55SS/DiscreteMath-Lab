// Lab 1-2 — Compound propositions with three variables
// Rosen, Discrete Mathematics and Its Applications, 8th ed., Sections 1.1 and 1.3.
//
// Generates all eight assignments and evaluates:
//   (p && q) || !r
//   !(p || q)
//   (p && q) -> r   (mathematical implication, using implies)
//
// The first and third expressions are contingencies.
//
// Build: g++ -std=c++17 -Wall -Wextra lab1-2.cpp -o lab1-2

#include <initializer_list>
#include <iostream>

using namespace std;

char tf(bool x) { return x ? 'T' : 'F'; }

bool implies(bool p, bool q) { return !p || q; }

const char* classify(bool anyTrue, bool anyFalse) {
    if (!anyFalse) return "tautology";
    if (!anyTrue) return "contradiction";
    return "contingency";
}

int main() {
    bool anyTrue1 = false, anyFalse1 = false;
    bool anyTrue2 = false, anyFalse2 = false;

    cout << "p q r | p AND q | NOT r | (p AND q) OR NOT r | (p AND q)->r\n";
    for (bool p : {true, false})
        for (bool q : {true, false})
            for (bool r : {true, false}) {
                bool first = (p && q) || !r;
                bool third = implies(p && q, r);
                anyTrue1 = anyTrue1 || first;
                anyFalse1 = anyFalse1 || !first;
                anyTrue2 = anyTrue2 || third;
                anyFalse2 = anyFalse2 || !third;
                cout << tf(p) << ' ' << tf(q) << ' ' << tf(r) << " | "
                     << tf(p && q) << "       | " << tf(!r) << "     | "
                     << tf(first) << "                  | "
                     << tf(third) << '\n';
            }

    cout << "\n(p AND q) OR NOT r is a "
         << classify(anyTrue1, anyFalse1) << ".\n";
    cout << "(p AND q)->r is a "
         << classify(anyTrue2, anyFalse2) << ".\n";
    return 0;
}
