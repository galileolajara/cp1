# CP1 emits one uninitialized global per line between the type definitions
# and function declarations. Include @real-name globals as well as _G names.
/^int _Tcp1_Fmain_2\(/ { exit }
$NF ~ /^(_[a-zA-Z0-9_]*_G[a-zA-Z0-9_]+|output_data|output_len)(\[[^]]+\])*;$/ && $1 !~ /^#/ {
    sub(/[;\[].*/, "", $NF)
    print "CP1_GLOBAL(" $NF ")"
    count++
}
END { if (!count) exit 1 }
