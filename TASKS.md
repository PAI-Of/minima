## Step 1 → 15 : Raw input handling

1. Read file as bytes.
2. Store in `char* src`.
3. Keep `int i = 0`.
4. Keep `int line = 1`.
5. Keep `int col = 1`.
6. Create `Token tokens[ ]`.
7. Create `int tok_i = 0`.
8. Define `peek()` → `src[i]`.
9. Define `next()` → `src[i++]`.
10. Define `is_end()` → `src[i] == '\0'`.
11. Define `is_space(c)`.
12. Define `is_alpha(c)`.
13. Define `is_digit(c)`.
14. Define `is_alnum(c)`.
15. Loop while not end.

---

## Step 16 → 30 : Skip junk

16. If space → skip.
17. If `\n` → line++, col=1.
18. If `\t` → skip.
19. If `//` → skip until newline.
20. If `/*` → skip until `*/`.
21. Ignore carriage returns.
22. Do not tokenize whitespace.
23. Do not tokenize comments.
24. Every real char starts a token.
25. Start token decision tree.
26. Look at current char.
27. Switch by char category.
28. Alpha → identifier/keyword.
29. Digit → number.
30. Symbol → operator or punctuation.

---

## Step 31 → 50 : Identifier / keyword

31. If `is_alpha(peek())`.
32. Start buffer.
33. While `is_alnum(peek())` → append.
34. Stop when not alnum.
35. Buffer now holds word.
36. Compare with keywords:
37. `const`
38. `mut`
39. `object`
40. `array`
41. `int`
42. `string`
43. `enum`
44. `write`
45. If matches → keyword token.
46. Else → IDENT token.
47. Store token.
48. Continue loop.
49. Reset buffer.
50. Done.

---

## Step 51 → 65 : Numbers

51. If `is_digit(peek())`.
52. Start buffer.
53. While digit → append.
54. Stop on non-digit.
55. Convert to int later (don’t now).
56. Token type = INT_LITERAL.
57. Store raw string.
58. Add token.
59. Continue.
60. No floats yet.
61. No hex yet.
62. No negatives yet (handled in parser).
63. Reset buffer.
64. Done.
65. Continue.

---

## Step 66 → 80 : Strings

66. If `peek() == '"'`.
67. Consume `"`.
68. Start buffer.
69. While peek != `"`.
70. Append chars.
71. Handle `\"`.
72. Stop at closing `"`.
73. Consume `"`.
74. Token type = STR_LITERAL.
75. Store buffer.
76. Add token.
77. Reset buffer.
78. Done.
79. Continue.
80. Important: allow spaces inside.

---

## Step 81 → 95 : Symbols & punctuation

These are single-char tokens.

81. `{`
82. `}`
83. `[`
84. `]`
85. `(`
86. `)`
87. `:`
88. `,`
89. `=`
90. `.`
91. Add token immediately.
92. Advance.
93. Continue.
94. No lookahead needed.
95. Done.

---

## Step 96 → 100 : Finalization

96. After loop ends → add EOF token.
97. Print tokens for debug.
98. Verify with sample code.
99. Fix edge cases.
100. Tokenizer complete.

---

## Your Token Structure

```c
typedef struct {
    TokenType type;
    char* lexeme;
    int line;
    int col;
} Token;
```

---

## Token Types (minimal)

```
IDENT
INT_LITERAL
STR_LITERAL

CONST
MUT
OBJECT
ARRAY
INT
STRING
ENUM
WRITE

LBRACE RBRACE
LBRACKET RBRACKET
LPAREN RPAREN
COLON COMMA DOT EQUAL

EOF