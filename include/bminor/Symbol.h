#pragma once

#include <optional>
#include <string>
#include <vector>

#include "bminor/SourceLocation.h"

namespace bminor {

    struct Scope;

    enum class SymbolKind {
        Variable,
        Function,
        Parameter
    };

    struct DeclaredType {
        enum class Kind {
            Unknown,
            Basic,
            Array,
            Function
        };

        Kind kind = Kind::Unknown;
        // Basic type name, or the element type name for an array.
        std::string basicType;
        // Preserve the size lexeme; array parameters have no size.
        std::optional<std::string> arraySize;
    };

    struct FunctionSignature {
        DeclaredType returnType;
        std::vector<DeclaredType> parameterTypes;
    };

    struct Symbol {
        std::string name;
        SymbolKind kind = SymbolKind::Variable;
        DeclaredType type;
        Scope* scope = nullptr; // Non-owning.
        SourceLocation definitionLocation;
        std::vector<SourceLocation> references;
        // Present only for functions, including prototypes.
        std::optional<FunctionSignature> signature;
        bool isInitialized = false;
        bool isUsed = false;
    };

}
