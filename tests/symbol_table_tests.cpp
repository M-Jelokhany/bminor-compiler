#include "bminor/SymbolTable.h"

#include <iostream>

using namespace bminor;

int main() {
    SymbolTable table;
    int failures = 0;
    auto check = [&](bool ok, const char* message) {
        if (!ok) {
            std::cerr << "FAIL: " << message << '\n';
            ++failures;
        }
    };

    const Scope& root = table.globalScope();
    check(&table.currentScope() == &root && table.scopeLevel() == 0, "global scope");
    check(!table.exitScope(), "cannot exit global scope");
    check(!table.enterScope(ScopeKind::Global), "cannot nest global scope");
    check(!table.lookup("missing"), "unknown name");
    check(!table.bind(Symbol{}), "empty name");

    Symbol x;
    x.name = "x";
    Symbol* outer = table.bind(x);
    check(outer && outer->scope == &root, "global binding");
    check(!table.bind(x) && table.lookupCurrent("x") == outer, "duplicate binding");

    check(table.enterScope(ScopeKind::Function, "f"), "enter function");
    const Scope& function = table.currentScope();
    check(function.parent == &root && table.scopeLevel() == 1, "parent and level");
    check(!table.lookupCurrent("x") && table.lookup("x") == outer, "parent lookup");

    x.kind = SymbolKind::Parameter;
    Symbol* inner = table.bind(x);
    check(inner && inner != outer && table.lookup("x") == inner, "shadowing");
    check(table.exitScope() && table.lookup("x") == outer, "restore outer binding");
    check(root.children.size() == 1 && root.children.front().get() == &function
          && inner && inner->scope == &function, "retain exited scope");

    if (failures) return 1;
    std::cout << "All symbol table tests passed!\n";
    return 0;
}
