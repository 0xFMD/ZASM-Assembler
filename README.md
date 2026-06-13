# ZASM Assembler

Educational assembler for the Zero Assembly `.zasm`, and a virtual machine to run it.

```
example.zasm  ->  assembler  ->  example.zx  ->  vm  ->  output
```

## Build

```bash
gcc ./assembler/src/zasm.c ./assembler/src/parser.c ./assembler/src/helpers.c -o ./zasm
gcc ./VM/vm.c -o ./vm
```

## Usage

Run from the repository root:

```bash
./zasm input.zasm       # output: input.zx (bytecode)
./zasm -c input.zasm    # output: input.zx.html (highlighted source)
./vm input.zx                  # run it on vm
```
