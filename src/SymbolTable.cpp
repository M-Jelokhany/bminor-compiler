#include "bminor/SymbolTable.h"

#include <unordered_set>
#include <utility>

namespace bminor {

    SymbolTable::SymbolTable() {
        global_.name = "global";
    }

    bool SymbolTable::enterScope(ScopeKind kind, std::string name, SourceLocation start) {
        if (kind == ScopeKind::Global) return false;

        auto child = std::make_unique<Scope>();
        child->kind = kind;
        child->name = std::move(name);
        child->level = current_->level + 1;
        child->parent = current_;
        child->startLocation = std::move(start);
        current_->children.push_back(std::move(child));
        current_ = current_->children.back().get();
        return true;
    }

    bool SymbolTable::exitScope(SourceLocation end) {
        if (!current_->parent) return false;

        current_->endLocation = std::move(end);
        current_ = current_->parent;
        return true;
    }

    Symbol* SymbolTable::bind(Symbol symbol) {
        if (symbol.name.empty() || lookupCurrent(symbol.name)) return nullptr;

        symbol.scope = current_;
        auto entry = std::make_unique<Symbol>(std::move(symbol));
        Symbol* result = entry.get();
        current_->symbols.emplace(result->name, std::move(entry));
        return result;
    }

    Symbol* SymbolTable::lookupCurrent(const std::string& name) const {
        const auto it = current_->symbols.find(name);
        return it == current_->symbols.end() ? nullptr : it->second.get();
    }

    Symbol* SymbolTable::lookup(const std::string& name) const {
        for (const Scope* scope = current_; scope; scope = scope->parent) {
            const auto it = scope->symbols.find(name);
            if (it != scope->symbols.end()) return it->second.get();
        }
        return nullptr;
    }

    const Scope* SymbolTable::findScopeAt(const SourceLocation& pos) const {
        const Scope* scope = &global_;
        while (true) {
            const Scope* next = nullptr;
            for (const auto& child : scope->children) {
                const auto& start = child->startLocation;
                const auto& end = child->endLocation;
                if (start.file == pos.file && end.file == pos.file
                    && start.offset <= pos.offset && pos.offset < end.offset) {
                    next = child.get();
                    break;
                }
            }
            if (!next) return scope;
            scope = next;
        }
    }

    static bool declaredAt(const Symbol& symbol, const SourceLocation& pos) {
        const auto& def = symbol.definitionLocation;
        return def.file == pos.file && def.offset <= pos.offset;
    }

    Symbol* SymbolTable::lookupAt(const std::string& name, const SourceLocation& pos) const {
        for (auto scope = findScopeAt(pos); scope; scope = scope->parent) {
            const auto it = scope->symbols.find(name);
            if (it != scope->symbols.end() && declaredAt(*it->second, pos)) {
                return it->second.get();
            }
        }
        return nullptr;
    }

    std::vector<Symbol*> SymbolTable::visibleSymbolsAt(const SourceLocation& pos) const {
        std::vector<Symbol*> result;
        std::unordered_set<std::string> seen;
        for (auto scope = findScopeAt(pos); scope; scope = scope->parent) {
            for (const auto& [name, symbol] : scope->symbols) {
                if (declaredAt(*symbol, pos) && seen.insert(name).second) {
                    result.push_back(symbol.get());
                }
            }
        }
        return result;
    }

}
