#pragma once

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

    private:
        Scope global_;
        Scope* current_ = &global_;
    };

}
