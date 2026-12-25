# Debugging

### Debugging Preprocessor Issues
Stop after preprocessing, do not compile, remove preprocessor line markers and blank lines, add project root to header search path
```
riscv64-unknown-elf-gcc -I. -E -P arch/riscv64/entry.S
```