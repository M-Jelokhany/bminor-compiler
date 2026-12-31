#pragma once

#include <string>
#include <vector>
#include <unordered_set>

#include "bminor/AST.h"
#include "bminor/Token.h"

namespace bminor {

    using DiagnosticOffsets = std::unordered_set<std::size_t>;

    class SyntaxHighlighter {
    public:
        // Both functions keep all original spaces, tabs and newlines.
        static std::string toHtml(const std::string& source,
                                  const std::vector<Token>& tokens,
                                  const ASTNode* ast,
                                  const DiagnosticOffsets& errors = {});

        static std::string toAnsi(const std::string& source,
                                  const std::vector<Token>& tokens,
                                  const ASTNode* ast,
                                  const DiagnosticOffsets& errors = {});
    };

} // namespace bminor
