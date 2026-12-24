# The parser and compiler both generate definitions from Cp1/common.cp1
# and use the same C helpers. Give the parser its own symbols in both
# translation units, including its own map implementation using its qalloc.
function private_name(name) {
    print "#define " name " parser_" name
}

# CP1 emits globals before the first function declaration. The three short
# names are @real-name variables. The lexer owns the extern declarations.
/^int cp1_parse_file\(/ { declarations = 1 }
!declarations && $1 !~ /^(#|extern)/ && $NF ~ /^(_[a-zA-Z0-9_]*_G[a-zA-Z0-9_]+|input_path|output_data|output_len)(\[[^]]+\])*;$/ {
    sub(/[;\[].*/, "", $NF)
    globals[++count] = $NF
    private_name($NF)
}

# Non-inline definitions in the generated parser, num.c and hashtable.c.
/^(struct |union )?[a-zA-Z_][a-zA-Z0-9_]*\*? [a-zA-Z_][a-zA-Z0-9_]*\(.*\) \{$/ {
    sub(/\(.*/, "")
    if ($NF != "main" && $NF != "cp1_parse_file") private_name($NF)
}
END {
    if (!count || !declarations) exit 1
    print "#define CP1_PARSER_GLOBALS(X) \\"
    for (i = 1; i <= count; i++) print "   X(" globals[i] ") \\"
    print ""
}
