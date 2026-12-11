// Lab 1-1 — Fundamental connectives
// Rosen, Discrete Mathematics and Its Applications, 8th ed., Sections 1.1 and 1.3.
//
// Connectives used in this program:
//   Negation        NOT p        -> !p
//   Conjunction     p AND q      -> p && q
//   Disjunction     p OR q       -> p || q
//   Exclusive OR    p XOR q      -> p != q
//   Conditional     p -> q       -> !p || q
//   Biconditional   p <-> q      -> p == q
//   NAND            NOT (p AND q) -> !(p && q)
//   NOR             NOT (p OR q)  -> !(p || q)
//
// Build: g++ -std=c++17 -Wall -Wextra lab1-1.cpp -o lab1-1

#include <initializer_list>
#include <iomanip>
#include <iostream>

using namespace std;

char tf(bool x) { return x ? 'T' : 'F'; }

bool implies(bool p, bool q) { return !p || q; }

int main() {
    for (const char* h : {"p", "q", "!p", "!q", "AND", "OR", "XOR", "p->q",
                          "p<->q", "NAND", "NOR"})
        cout << setw(8) << h;
    cout << '\n';

    for (bool p : {true, false}) {
        for (bool q : {true, false}) {
            for (bool v : {p, q, !p, !q, p && q, p || q, p != q,
                           implies(p, q), p == q, !(p && q), !(p || q)})
                cout << setw(8) << tf(v);
            cout << '\n';
        }
    }
    return 0;
}
