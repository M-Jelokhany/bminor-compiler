#pragma once

#include <vector>

#include "bminor/Scope.h"

namespace bminor {

    class SymbolTable {
    public:
        SymbolTable();
        SymbolTable(const SymbolTable&) = delete;
        SymbolTable& operator=(const SymbolTable&) = delete;

        const Scope& globalScope() const { return global_; }
        const Scope& currentScope() const { return *current_; }
        std::size_t scopeLevel() const { return current_->level; }

        bool enterScope(ScopeKind kind, std::string name = {}, SourceLocation start = {});
        bool exitScope(SourceLocation end = {});

        // Returns nullptr for an empty name or a duplicate in this scope.
        Symbol* bind(Symbol symbol);
        Symbol* lookupCurrent(const std::string& name) const;
        Symbol* lookup(const std::string& name) const;

        // Query completed scopes by file and byte offset. Ranges are [start, end).
        const Scope* findScopeAt(const SourceLocation& pos) const;
        Symbol* lookupAt(const std::string& name, const SourceLocation& pos) const;
        std::vector<Symbol*> visibleSymbolsAt(const SourceLocation& pos) const;

    private:
        Scope global_;
        Scope* current_ = &global_;
    };

}
