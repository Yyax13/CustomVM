# TO-DO List

- Create Assembler
- Create Loader
- Auto expandable heap and stack
- Create Compiler
- Implement errint system

---

# Sub TO-DO list

In task "Create Assembler"

- Create Tokenizer/Lexer

---

# Naming

- `.cx`: Custom eXperimental language - Source code to compiler
- `.cxa`: Custom eXperimental Assembly - Source code to assembler
- `.cxvm`: Custom eXperimental Virtual Machine bytecode - Compiled code
- `.cxp`: Custom eXperimental Package - A binary (like .jar)

---

# Magic header

```c
enum FileType {
    Source    = 0xff,
    Assembly  = 0x41,
    Bytecode  = 0x42,
    Package   = 0x50
};

struct Header {
    char      magic[6]; // CU5T0M
    FileType  type;
    uint8_t   version;
    uint8_t   sub_version;
    uint8_t   patch;
};

// Custom Language v2.11p2 Source-code
struct Header magic = {{'C','U','5','T','0','M'}, Source, 2, 11, 2};
char magicHeader[10] = {'C', 'U', '5', 'T', '0', 'M', 0xff, 0x02, 0x0b, 0x02};
```
