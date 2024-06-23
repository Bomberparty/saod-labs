reserved_words = [
    "AND", "ARRAY", "BEGIN", "CASE", "CONST",
    "DIV", "DO", "DOWNTO", "ELSE", "END",
    "FILE", "FOR", "FUNCTION", "GOTO", "IF",
    "IN", "LABEL", "MOD", "NIL", "NOT",
    "OF", "OR", "PACKED", "PROCEDURE", "PROGRAM",
    "RECORD", "REPEAT", "SET", "THEN", "TO",
    "TYPE", "UNTIL", "VAR", "WHILE", "WITH",
    "TRUE", "FALSE"
]

def sum_str(s: str):
    return sum(ord(c) for c in s) % 10

kwc = 0
i = 0
while kwc < 10:
    rem = sum_str(reserved_words[i%len(reserved_words)])
    if rem == kwc:
        print(reserved_words[i%len(reserved_words)], str(rem))
        kwc+=1
        i+=1
    else:
        i+=1