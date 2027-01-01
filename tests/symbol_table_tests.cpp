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

    SymbolTable positions;
    auto at = [](std::size_t offset) {
        return SourceLocation{"test.bm", 1, offset + 1, offset};
    };
    auto add = [&](const char* name, std::size_t offset) {
        Symbol symbol;
        symbol.name = name;
        symbol.definitionLocation = at(offset);
        return positions.bind(symbol);
    };

    Symbol* globalX = add("x", 2);
    positions.enterScope(ScopeKind::Function, "f", at(10));
    const Scope* body = &positions.currentScope();
    positions.enterScope(ScopeKind::Block, "", at(20));
    const Scope* block = &positions.currentScope();
    Symbol* localX = add("x", 25);
    Symbol* y = add("y", 30);
    positions.exitScope(at(40));
    positions.enterScope(ScopeKind::Block, "", at(40));
    const Scope* sibling = &positions.currentScope();
    positions.exitScope(at(50));
    positions.exitScope(at(60));

    check(positions.findScopeAt(at(20)) == block, "inclusive start");
    check(positions.findScopeAt(at(40)) == sibling, "adjacent sibling");
    check(positions.findScopeAt(at(50)) == body, "exclusive end");
    check(positions.findScopeAt(at(60)) == &positions.globalScope(), "global fallback");
    check(!positions.lookupAt("x", at(1)), "before global declaration");
    check(globalX && positions.lookupAt("x", at(24)) == globalX, "before shadowing");
    check(localX && positions.lookupAt("x", at(25)) == localX, "at declaration");
    check(!positions.lookupAt("y", at(29)), "forward reference");
    check(!positions.lookupAt("y", at(45)), "no sibling leakage");
    check(y && y->scope == block && block->parent == body, "retained links");
    auto visible = positions.visibleSymbolsAt(at(24));
    check(visible.size() == 1 && visible.front() == globalX, "outer visible");
    visible = positions.visibleSymbolsAt(at(26));
    check(visible.size() == 1 && visible.front() == localX, "shadowed name hidden");
    check(positions.visibleSymbolsAt(at(35)).size() == 2, "both locals visible");
    check(positions.visibleSymbolsAt({"other.bm", 1, 36, 35}).empty(), "different file");

    if (failures) return 1;
    std::cout << "All symbol table tests passed!\n";
    return 0;
}
