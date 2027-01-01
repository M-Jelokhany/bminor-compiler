#pragma once

#include <cstddef>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include "bminor/SourceLocation.h"
#include "bminor/Symbol.h"

namespace bminor {

    enum class ScopeKind {
        Global,
        Function,
        Block
    };

    struct Scope {
        ScopeKind kind = ScopeKind::Global;
        std::size_t level = 0;
        std::string name;
        Scope* parent = nullptr; // Non-owning.
        SourceLocation startLocation;
        SourceLocation endLocation;
        std::unordered_map<std::string, std::unique_ptr<Symbol>> symbols;
        std::vector<std::unique_ptr<Scope>> children;
    };

}
