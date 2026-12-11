// Lab 1-3 — Logical equivalences
// Rosen, Discrete Mathematics and Its Applications, 8th ed., Sections 1.1 and 1.3.
//
// Checks every law from Lab Activity 4 exhaustively over all assignments.
// Each law is printed as PASS when both sides agree on every row.
//
// Build: g++ -std=c++17 -Wall -Wextra lab1-3.cpp -o lab1-3

#include <functional>
#include <iomanip>
#include <initializer_list>
#include <iostream>
#include <string>

using namespace std;

using Pred = function<bool(bool, bool, bool)>;

bool verify(const string& name, const Pred& lhs, const Pred& rhs) {
    bool equivalent = true;
    for (bool p : {true, false})
        for (bool q : {true, false})
            for (bool r : {true, false})
                equivalent = equivalent && (lhs(p, q, r) == rhs(p, q, r));

    cout << left << setw(48) << name << (equivalent ? "PASS" : "FAIL") << '\n';
    return equivalent;
}

int main() {
    bool all = true;

    cout << "Identity\n";
    all &= verify("p AND T = p",
                  [](bool p, bool, bool) { return p && true; },
                  [](bool p, bool, bool) { return p; });
    all &= verify("p OR F = p",
                  [](bool p, bool, bool) { return p || false; },
                  [](bool p, bool, bool) { return p; });

    cout << "\nDomination\n";
    all &= verify("p OR T = T",
                  [](bool, bool, bool) { return true; },
                  [](bool, bool, bool) { return true; });
    all &= verify("p AND F = F",
                  [](bool, bool, bool) { return false; },
                  [](bool, bool, bool) { return false; });

    cout << "\nIdempotent\n";
    all &= verify("p AND p = p",
                  [](bool p, bool, bool) { return p && p; },
                  [](bool p, bool, bool) { return p; });
    all &= verify("p OR p = p",
                  [](bool p, bool, bool) { return p || p; },
                  [](bool p, bool, bool) { return p; });

    cout << "\nDouble negation\n";
    all &= verify("NOT NOT p = p",
                  [](bool p, bool, bool) { return !(!p); },
                  [](bool p, bool, bool) { return p; });

    cout << "\nCommutative\n";
    all &= verify("p AND q = q AND p",
                  [](bool p, bool q, bool) { return p && q; },
                  [](bool p, bool q, bool) { return q && p; });
    all &= verify("p OR q = q OR p",
                  [](bool p, bool q, bool) { return p || q; },
                  [](bool p, bool q, bool) { return q || p; });

    cout << "\nAssociative\n";
    all &= verify("p AND (q AND r) = (p AND q) AND r",
                  [](bool p, bool q, bool r) { return p && (q && r); },
                  [](bool p, bool q, bool r) { return (p && q) && r; });
    all &= verify("p OR (q OR r) = (p OR q) OR r",
                  [](bool p, bool q, bool r) { return p || (q || r); },
                  [](bool p, bool q, bool r) { return (p || q) || r; });

    cout << "\nDistributive\n";
    all &= verify("p AND (q OR r) = (p AND q) OR (p AND r)",
                  [](bool p, bool q, bool r) { return p && (q || r); },
                  [](bool p, bool q, bool r) { return (p && q) || (p && r); });
    all &= verify("p OR (q AND r) = (p OR q) AND (p OR r)",
                  [](bool p, bool q, bool r) { return p || (q && r); },
                  [](bool p, bool q, bool r) { return (p || q) && (p || r); });

    cout << "\nDe Morgan\n";
    all &= verify("NOT (p AND q) = NOT p OR NOT q",
                  [](bool p, bool q, bool) { return !(p && q); },
                  [](bool p, bool q, bool) { return !p || !q; });
    all &= verify("NOT (p OR q) = NOT p AND NOT q",
                  [](bool p, bool q, bool) { return !(p || q); },
                  [](bool p, bool q, bool) { return !p && !q; });

    cout << "\nAbsorption\n";
    all &= verify("p OR (p AND q) = p",
                  [](bool p, bool q, bool) { return p || (p && q); },
                  [](bool p, bool, bool) { return p; });
    all &= verify("p AND (p OR q) = p",
                  [](bool p, bool q, bool) { return p && (p || q); },
                  [](bool p, bool, bool) { return p; });

    cout << "\nNegation\n";
    all &= verify("p OR NOT p = T",
                  [](bool p, bool, bool) { return p || !p; },
                  [](bool, bool, bool) { return true; });
    all &= verify("p AND NOT p = F",
                  [](bool p, bool, bool) { return p && !p; },
                  [](bool, bool, bool) { return false; });

    cout << "\nImplication\n";
    all &= verify("p -> q = NOT p OR q",
                  [](bool p, bool q, bool) { return !p || q; },
                  [](bool p, bool q, bool) { return !p || q; });
    all &= verify("NOT (p -> q) = p AND NOT q",
                  [](bool p, bool q, bool) { return !(!p || q); },
                  [](bool p, bool q, bool) { return p && !q; });

    cout << "\nContraposition\n";
    all &= verify("p -> q = NOT q -> NOT p",
                  [](bool p, bool q, bool) { return !p || q; },
                  [](bool p, bool q, bool) { return q || !p; });

    cout << "\nBiconditional\n";
    all &= verify("p <-> q = (p -> q) AND (q -> p)",
                  [](bool p, bool q, bool) { return p == q; },
                  [](bool p, bool q, bool) {
                      return (!p || q) && (!q || p);
                  });
    all &= verify("p <-> q = (p AND q) OR (NOT p AND NOT q)",
                  [](bool p, bool q, bool) { return p == q; },
                  [](bool p, bool q, bool) {
                      return (p && q) || (!p && !q);
                  });

    cout << "\nXOR\n";
    all &= verify("p XOR q = (p OR q) AND NOT (p AND q)",
                  [](bool p, bool q, bool) { return p != q; },
                  [](bool p, bool q, bool) {
                      return (p || q) && !(p && q);
                  });
    all &= verify("p XOR q = NOT (p <-> q)",
                  [](bool p, bool q, bool) { return p != q; },
                  [](bool p, bool q, bool) { return !(p == q); });

    cout << "\nAll equivalences verified: " << boolalpha << all << '\n';
    return 0;
}
