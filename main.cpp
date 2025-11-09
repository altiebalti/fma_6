#include <clang-c/Index.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int unique_blocks_with_local_vars = 0;

int is_local_variable(CXCursor cursor) {
    CXCursorKind kind = clang_getCursorKind(cursor);
    
    if (kind != CXCursor_VarDecl) {
        return 0;
    }
    
    CXCursor parent = clang_getCursorSemanticParent(cursor);
    CXCursorKind parentKind = clang_getCursorKind(parent);
    
    return (parentKind == CXCursor_FunctionDecl ||
            parentKind == CXCursor_CXXMethod ||
            parentKind == CXCursor_Constructor ||
            parentKind == CXCursor_Destructor ||
            parentKind == CXCursor_CompoundStmt);
}

enum CXChildVisitResult visit_block_children(CXCursor cursor, CXCursor parent, CXClientData client_data) {
    int *has_local_vars = (int *)client_data;
    
    CXCursorKind kind = clang_getCursorKind(cursor);
    
    if (is_local_variable(cursor)) {
        *has_local_vars = 1;
        return CXChildVisit_Continue;
    }
    
    if (kind == CXCursor_CompoundStmt) {
        return CXChildVisit_Continue;
    }
    
    return CXChildVisit_Recurse;
}

enum CXChildVisitResult visitor(CXCursor cursor, CXCursor parent, CXClientData client_data) {
    CXCursorKind kind = clang_getCursorKind(cursor);
    
    if (kind == CXCursor_CompoundStmt) {
        int has_local_vars = 0;
        clang_visitChildren(cursor, visit_block_children, &has_local_vars);
        
        if (has_local_vars) {
            unique_blocks_with_local_vars++;
            
            CXSourceLocation location = clang_getCursorLocation(cursor);
            unsigned line, column;
            CXFile file;
            clang_getFileLocation(location, &file, &line, &column, NULL);
            
            printf("Found block with local variables on line %u\n", line+1);
        }
    }
    
    return CXChildVisit_Recurse;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <cpp-file>\n", argv[0]);
        return 1;
    }
    
    const char *filename = argv[1];
    
    CXIndex index = clang_createIndex(0, 0);
    
    const char *args[] = {"-std=c++17", "-xc++"};
    CXTranslationUnit unit = clang_parseTranslationUnit(
        index,
        filename,
        args, 2,
        NULL, 0,
        CXTranslationUnit_None
    );
    
    if (unit == NULL) {
        fprintf(stderr, "Error: failed to parse file %s\n", filename);
        clang_disposeIndex(index);
        return 1;
    }
    
    unsigned numDiagnostics = clang_getNumDiagnostics(unit);
    if (numDiagnostics > 0) {
        printf("\nFound error during parsing: \n");
        for (unsigned i = 0; i < numDiagnostics; i++) {
            CXDiagnostic diagnostic = clang_getDiagnostic(unit, i);
            CXString diagString = clang_formatDiagnostic(diagnostic, 
                clang_defaultDiagnosticDisplayOptions());
            printf("%s\n", clang_getCString(diagString));
            clang_disposeString(diagString);
            clang_disposeDiagnostic(diagnostic);
        }
        printf("\n");
    }


    CXCursor cursor = clang_getTranslationUnitCursor(unit);
    
    printf("Given file:: %s\n\n", filename);

    clang_visitChildren(cursor, visitor, NULL);
    
    printf("RESULT (blocks with local variables: %d)\n", unique_blocks_with_local_vars);

    clang_disposeTranslationUnit(unit);
    clang_disposeIndex(index);
    
    return 0;
}